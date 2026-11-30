# GitHub Release notes: v0.5.0-dp.1

Copy into the DigiPressApps/BackgroundMusic release editor when publishing.

Suggested **Release title:** `Background Music 0.5.0-dp.1 (DPA Fork)`

---

## Download / ダウンロード

**English:** Requires **macOS 12.0** or later. Download **BackgroundMusic-0.5.0-dp.1.unsigned.pkg**, then install (see Gatekeeper note below). **DPA** = [DigiPressApps](https://github.com/DigiPressApps).

**日本語:** **macOS 12.0** 以降。**BackgroundMusic-0.5.0-dp.1.unsigned.pkg** をダウンロードしてインストール（Gatekeeper の注意は下記）。**DPA** は DigiPressApps の略称です。

> **Unsigned build / 未署名ビルド:** Notarization is not applied yet. On first open, use **右クリック → 開く** if macOS blocks the installer.  
> 公証前のパッケージです。ブロックされた場合は **右クリック → 開く** で起動してください。

---

## Highlights / 主な機能

**English**
- Based on upstream **Background Music 0.5.0** (idle IO stop, mute button, browser helper volumes, crash fixes)
- Persist per-app volume and pan across restarts (DPA)
- Restore saved levels when playback starts (e.g. Finder Quick Look)
- Mitigate long-running menu-bar memory growth on recent macOS (bitmap status icons, skip redundant UI updates)

**日本語**
- 本家 **Background Music 0.5.0** ベース（無音時 IO 停止、ミュート、ブラウザ helper 音量、クラッシュ修正など）
- アプリ別音量・パンの永続化（DPA）
- 再生開始時の自動音量復元
- 長時間稼働時のメニューバーメモリ肥大を抑制（SF Symbol 回避、不要な UI 更新の抑制）

**Details:** [MIGRATION](https://github.com/DigiPressApps/BackgroundMusic/blob/fork/update-to-0.5.0/docs/MIGRATION-to-0.5.0.md) · [CHANGELOG](https://github.com/DigiPressApps/BackgroundMusic/blob/fork/update-to-0.5.0/docs/CHANGELOG-fork-persistent-app-volumes.md) · [README](https://github.com/DigiPressApps/BackgroundMusic/blob/fork/update-to-0.5.0/README.md)

---

## Notes / 注意

- Upgrading from **0.4.4-dp.1** or upstream **0.5.0**: uninstall first, then install this package (driver + app must match).
- Chrome may need a restart after Background Music launches so it uses the Background Music output device.
- If you still see multi‑GB memory growth after long idle runs, please [open an issue](https://github.com/DigiPressApps/BackgroundMusic/issues).
