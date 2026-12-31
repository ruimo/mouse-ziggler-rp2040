# マウスジグラー（RP2040-USB 4MB版用）

[![Build UF2](https://github.com/ruimo/mouse-ziggler-rp2040/actions/workflows/build.yml/badge.svg)](https://github.com/ruimo/mouse-ziggler-rp2040/actions/workflows/build.yml)
[![Latest release](https://img.shields.io/github/v/release/ruimo/mouse-ziggler-rp2040)](https://github.com/ruimo/mouse-ziggler-rp2040/releases/latest)
[![Downloads](https://img.shields.io/github/downloads/ruimo/mouse-ziggler-rp2040/total)](https://github.com/ruimo/mouse-ziggler-rp2040/releases)

[English](README.en.md)

AliExpressで買った[RP2040-USBミニ開発ボード（4MB版）](https://ja.aliexpress.com/item/1005013005192659.html)向けの、自作マウスジグラーのファームウェアです。

![RP2040-USBミニ開発ボード](board.jpg)

## 動作

- USB HIDマウスとしてだけ振る舞います。キーボード・シリアルポート・ストレージにはなりません。
- 挿してから5秒後に1回、その後は25〜45秒ごとのランダムな間隔で、カーソルを右へ1ピクセル動かし、150ms後に左へ1ピクセル戻します。差し引きゼロで、クリックやホイールは一切送りません。
- BOOTボタンを押すと一時停止／再開を切り替えられます。抜かずに止められます。
- オンボードLEDがGP25に配線されているボードでは、動作中は点灯、一時停止中は消灯します（配線が違うボードでは光らないだけです）。
- デバイス名は「Mouse Jiggler (self-built)」、メーカー名は「ruimo」として見えます。市販品のふりはしません。

ソースは `main.c` と `usb_descriptors.c` の2ファイルだけです。上記以外の入出力・通信は一切ありません。

## 書き込み方

1. BOOTボタンを押しながらPCに挿すと、`RPI-RP2` というドライブが出ます。
2. `mouse_jiggler.uf2` をそのドライブにコピーします。
3. 自動で再起動してマウスとして認識されます。5秒後にカーソルが1ピクセル往復すれば成功です。

※ RP2350版のボードには使えません（これはRP2040版用です）。2026-12-31に実機（RP2040-USB 4MB版）で書き込みと、xevでのMotionNotify（約150ms間隔の往復）を確認済みです。

## ビルド（GitHub Actions）

`main` へのpush、pull request、手動実行（workflow_dispatch）でGitHub ActionsがDockerでビルドし、`mouse_jiggler-uf2` というArtifactに `mouse_jiggler.uf2` が入ります。Actionsタブの実行結果からダウンロードしてください（Artifactには保存期限があります）。

### Releaseへの公開

`v0.1.0` のような `v*` タグを打つと、同じワークフローがビルドして、そのタグのGitHub Releaseに `mouse_jiggler.uf2` を添付します。Releaseがなければ自動で作られます。

```sh
git tag v0.2.0
git push origin v0.2.0
```

公開済みのUF2は [Releases](https://github.com/ruimo/mouse-ziggler-rp2040/releases) からダウンロードできます。

## 自分でビルドする場合（Docker）

ホストにコンパイラ等は入れず、Dockerの中で完結します。

```sh
sh build.sh
```

初回はイメージ作成（Pico SDK 2.1.1 + TinyUSB + Armツールチェーン + picotoolの取得）で数分かかります。
終わると `out/mouse_jiggler.uf2` ができます。2回目以降はキャッシュが効いて速いです。

手動でやる場合:

```sh
docker build -t mouse-jiggler-build .
mkdir -p out
docker run --rm --user "$(id -u):$(id -g)" -v "$PWD:/src:ro" -v "$PWD/out:/out" mouse-jiggler-build
```

クローン基板のフラッシュチップがWinbond以外でも起動するよう、boot stage 2は汎用の `boot2_generic_03h` を使っています（Dockerfileで設定済み）。

配布した `mouse_jiggler.uf2` のSHA-256:
`f4ecb17d42bfd66dc1d1385920b022c4231a886077b0ae186b83baf474838a94`

## ケース

[RP2040 USB shell](https://www.printables.com/model/1179418-rp2040-usb-shell) by [grohn3d](https://www.printables.com/@grohn3d) を使用しています（2つに分かれたケースの両側のファイルがあります）。手元の基板は幅18mmで元の設計（17mm）より少し広いため、幅方向に1mm広げて印刷しました。

ライセンス: [CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/)（表示・非営利・継承）
