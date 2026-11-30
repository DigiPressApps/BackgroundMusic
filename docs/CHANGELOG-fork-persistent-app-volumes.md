# Fork 変更ログ: アプリ別音量の永続化（0.5.0-dp.1 ベース）

このドキュメントは、[kyleneideck/BackgroundMusic](https://github.com/kyleneideck/BackgroundMusic) **v0.5.0** をベースにした **DPA 版 Fork**（[DigiPressApps/BackgroundMusic](https://github.com/DigiPressApps/BackgroundMusic)）の、**アプリ別音量永続化**まわりの変更を記録します。

移行の経緯は [MIGRATION-to-0.5.0.md](MIGRATION-to-0.5.0.md) を参照。

---

## 0.5.0-dp.1 での位置づけ

| 項目 | 内容 |
|------|------|
| ベース | Upstream `v0.5.0` |
| DPA 追加 | UserDefaults 永続化 + IO/audible 再適用 + ドライバ past client map |
| DPA 修正 | 本家 0.5.0 の **致命的なメニューバーメモリリーク**（数 GB 級）を修正 |
| 本家に合流済みで再移植不要 | Safari / Chrome / Whale 等の helper ルーティング |
| 最低 OS | macOS **12.0+**（Xcode 27 の制約に合わせて deployment target を更新） |

---

## 本家 0.5.0 からの致命的修正: メニューバーメモリリーク

本家 **0.5.0** を最近の macOS（特に **macOS 26**）で長時間稼働すると、BGMApp の物理メモリが **数 GB** まで肥大し、メニューバーアプリが壊れる／強制終了される。通常の常駐フットプリントではなく、メニュー閉鎖中も UI 経路がヒープを汚し続ける破壊的リーク。

### 原因（本家）

1. ステータスバー音量アイコンの **SF Symbol**（`imageWithSystemSymbolName:`）→ IconServices / SwiftUI / AttributeGraph が常駐し、`setImage:` 連打で蓄積
2. メニュー閉鎖中も出力音量 **`NSSlider` を更新**（macOS 26 では SwiftUI `DesignLibrary`）→ AttributeGraph 成長
3. Core Audio の **広すぎるプロパティリスナー** → 上記 UI 更新を過剰に発火
4. アプリ別ミュートボタンの **SF Symbol** → 同様の IconServices／SwiftUI 経路

### DPA の修正（commit `6c748cd`）

| 箇所 | 修正 |
|------|------|
| `BGMStatusBarItem.mm` | Volume0–3 を **ビットマップ**化。見た目が変わらないときは `setImage:` しない |
| `BGMOutputVolumeMenuItem.mm` | スライダー同期を **メニュー表示中（または初回）のみ**。同一値／有効状態はスキップ |
| `BGMVolumeChangeListener.cpp` | リスナーを **音量 + ミュート** に限定 |
| `BGMAppVolumes.m` | ミュート UI から SF Symbol を外し、テキストのみ |

検証: macOS 26 で約 20 時間放置後、物理メモリは **約 180–190 MB** で安定（本家経路では数 GB）。

リリースノート: [RELEASE-v0.5.0-dp.1.md](RELEASE-v0.5.0-dp.1.md)

---

## 機能概要

1. **永続化（BGMApp）** — bundle ID キーで `rvol` / `ppos` を UserDefaults に保存
2. **再適用** — 他アプリ IO 開始 / audible エッジでドライバへ再送（リトライ付き）
3. **past client map（BGMDriver）** — HAL クライアント未登録時の音量を保持し、`AddClient` 時に適用
4. **メモリリーク修正（上記）** — 本家 0.5.0 の数 GB 級肥大を抑止

詳細な設計経緯（0.4.4-dp.1 時代）は Git 履歴の `a55e508` および旧 CHANGELOG を参照。v0.5.0 では PlayThrough リスナー配置が変わっているため、起動猶予 API（`suppressStopIfIdle…`）は一旦未接続。

---

## 変更ファイル（永続化）

```
BGMApp/BGMApp/BGMAppDelegate.mm
BGMApp/BGMApp/BGMAppVolumesController.h
BGMApp/BGMApp/BGMAppVolumesController.mm
BGMApp/BGMApp/BGMUserDefaults.h
BGMApp/BGMApp/BGMUserDefaults.m
BGMDriver/BGMDriver/DeviceClients/BGM_ClientMap.cpp
BGMDriver/BGMDriver/DeviceClients/BGM_ClientMap.h
BGMDriver/BGMDriver/DeviceClients/BGM_Clients.cpp
```

## 変更ファイル（メモリリーク修正）

```
BGMApp/BGMApp/BGMStatusBarItem.mm
BGMApp/BGMApp/BGMOutputVolumeMenuItem.mm
BGMApp/BGMApp/BGMVolumeChangeListener.cpp
BGMApp/BGMApp/BGMAppVolumes.m
```

---

## 動作確認チェックリスト

- [ ] Mac 再起動後、保存したアプリ音量がスライダーと実音量の両方に反映される
- [ ] Finder Quick Look / Chrome（**BGM 起動後に Chrome を起動または再起動**）でスライダーが効く
- [x] 長時間稼働で BGMApp メモリが GB 級に増加しない（本家 0.5.0 の破壊的リークを 0.5.0-dp.1 で修正）
