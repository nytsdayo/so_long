# 01. 概要 — so_long

## 目的

MiniLibX（42 のグラフィックライブラリ）でウィンドウを開き、タイルマップ上の 2D ゲームを実装する課題。ファイル読み込み、データ検証、イベント駆動の描画・入力処理を 1 つのプログラムにまとめる。

## 要件（この実装が満たすもの）

- 引数は `.ber` ファイル 1 件のみ（`srcs/parse/parse_args.c` の `parse_args`）
- マップは長方形で、外周がすべて壁 `1` で囲まれていること
- プレイヤー `P` はちょうど 1 つ、出口 `E` はちょうど 1 つ、収集アイテム `C` は 1 つ以上（`srcs/parse/is_invalid_map.c` の `has_invalid_count`）
- 使用できる文字は `0 1 P E C` のみ。不正文字・開いた外周はエラー
- プレイヤーから全アイテムと出口に到達できること（到達可能性検証）
- アイテムを全部集めた後に出口へ入るとクリア。壁には進めない

## 提出物

- `Makefile` — 実行ファイル `so_long` をビルド（MiniLibX はサブモジュールとして取得）
- `srcs/` — 本体コード、`includes/` — ヘッダ（`games.h`, `struct.h`, `utils.h`）
- `assets/` — 壁・床・プレイヤー・アイテム・ゴールの画像（`.xpm` / `.png`）
- `maps/` — 正常系・異常系のテストマップ（`sample.ber`, `big.ber`, `empty.ber`, `invalid_symbol.ber`, `not_square.ber`, `outwall_error.ber`, `separate_map.ber`）

## 使い方

```sh
make
./so_long maps/sample.ber
```

キー入力でプレイヤーを移動し、`C` を全部集めてから `E` に入る。ウィンドウを閉じる／終了操作で `exit_game` を通って終了する。
