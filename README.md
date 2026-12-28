# so_long

42Tokyo の課題。MiniLibX を使った2Dゲーム。マップファイル（`.ber`）を読み込み、アイテムを全部集めてから出口に到達するとクリア。

## 構成

- `srcs/` — 本体。`main.c` のほか `game/`, `graphics/`, `map/`, `parse/`, `player/`, `utils/` に分割
- `includes/` — ヘッダ（`games.h`, `struct.h`, `utils.h` など）
- `maps/` — テスト用マップ（`.ber`、正常系・異常系）
- `assets/` — プレイヤー・壁・床・アイテム・ゴールの画像（png / xpm）
- `tests/` — テストコード
- `Makefile` — `so_long` をビルドする。MiniLibX はサブモジュール

## 使い方

```sh
make
./so_long maps/sample.ber
```

## 解説

起動時にマップの書式・外周の壁・到達可能性などを検証し、問題があればエラーで終了する。描画とキー入力は MiniLibX のフックで処理し、プレイヤーの移動・アイテム収集・ゴール判定を `srcs/` のモジュールごとに分けている。

## 解説資料

- [解説資料（docs/guide）](docs/guide/README.md)
