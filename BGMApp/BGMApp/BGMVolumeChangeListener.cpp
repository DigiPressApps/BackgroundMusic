// This file is part of Background Music.
//
// Background Music is free software: you can redistribute it and/or
// modify it under the terms of the GNU General Public License as
// published by the Free Software Foundation, either version 2 of the
// License, or (at your option) any later version.
//
// Background Music is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with Background Music. If not, see <http://www.gnu.org/licenses/>.

//
//  BGMVolumeChangeListener.cpp
//  BGMApp
//
//  Copyright © 2019, 2026 Kyle Neideck
//

// Self Include
#include "BGMVolumeChangeListener.h"

// Local Includes
#import "BGM_Utils.h"
#import "BGMAudioDevice.h"

// PublicUtility Includes
#import "CADebugMacros.h"
#import "CAException.h"
#import "CAPropertyAddress.h"

// System Includes
#include <os/log.h>

// STL Includes
#include <atomic>


#pragma clang assume_nonnull begin

// Only volume and mute. ControlList / DeviceHasChanged used to be included, but on recent macOS
// they can fire in storms and drive redundant AppKit/SwiftUI status-item work. Volume sync on
// device changes still notifies via VolumeScalar / Mute.
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wexit-time-destructors"
const static std::vector<CAPropertyAddress> kVolumeChangeProperties = {
        CAPropertyAddress(kAudioDevicePropertyVolumeScalar, kAudioObjectPropertyScopeOutput),
        CAPropertyAddress(kAudioDevicePropertyMute, kAudioObjectPropertyScopeOutput),
};
#pragma clang diagnostic pop

namespace {

std::atomic<uint64_t> gVolumeNotifications{0};
std::atomic<uint64_t> gMuteNotifications{0};
std::atomic<uint64_t> gOtherNotifications{0};
std::atomic<uint64_t> gHandlerInvocations{0};

void LogStatsIfNeeded(void)
{
    uint64_t handlers = gHandlerInvocations.load();
    // Log every 500 handler invocations so Release overnight runs leave a trail in unified log.
    if ((handlers % 500) != 0) {
        return;
    }

    os_log(OS_LOG_DEFAULT,
           "BGMVolumeChangeListener stats: volume=%{public}llu mute=%{public}llu "
           "other=%{public}llu handler=%{public}llu",
           (unsigned long long)gVolumeNotifications.load(),
           (unsigned long long)gMuteNotifications.load(),
           (unsigned long long)gOtherNotifications.load(),
           (unsigned long long)handlers);
}

}  // namespace

BGMVolumeChangeListener::BGMVolumeChangeListener(BGMAudioDevice device,
                                                 std::function<void(void)> handler)
:
    mDevice(device)
{
    // Register a listener that will update the slider when the user changes the volume or
    // mutes/unmutes their audio.
    mListenerBlock =
            Block_copy(^(UInt32 inNumberAddresses, const AudioObjectPropertyAddress* inAddresses) {
                for (UInt32 i = 0; i < inNumberAddresses; i++) {
                    AudioObjectPropertySelector selector = inAddresses[i].mSelector;
                    if (selector == kAudioDevicePropertyVolumeScalar) {
                        gVolumeNotifications.fetch_add(1);
                    } else if (selector == kAudioDevicePropertyMute) {
                        gMuteNotifications.fetch_add(1);
                    } else {
                        gOtherNotifications.fetch_add(1);
                    }
                }
                gHandlerInvocations.fetch_add(1);
                LogStatsIfNeeded();

                // Call the callback.
                handler();
            });

    for(CAPropertyAddress property : kVolumeChangeProperties)
    {
        // Instead of swallowing exceptions here, we could try again later, but I doubt it would be
        // worth the effort. And the documentation doesn't actually explain what could cause this
        // call to fail.
        BGM_Utils::LogAndSwallowExceptions(BGMDbgArgs, [&] {
            mDevice.AddPropertyListenerBlock(property, dispatch_get_main_queue(), mListenerBlock);
        });
    }
}

BGMVolumeChangeListener::~BGMVolumeChangeListener()
{
    // Deregister and release the listener block.
    for(CAPropertyAddress property : kVolumeChangeProperties)
    {
        BGM_Utils::LogAndSwallowExceptions(BGMDbgArgs, [&] {
            mDevice.RemovePropertyListenerBlock(property,
                                                dispatch_get_main_queue(),
                                                mListenerBlock);
        });
    }

    Block_release(mListenerBlock);
}

#pragma clang assume_nonnull end
