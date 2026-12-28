# 04. 技術一覧 — so_long

| 技術 | 使われ方 |
|---|---|
| MiniLibX | ウィンドウ生成（`open_window.c`）、XPM 画像読込（`load_images.c`）、キーフックとループ（`set_hooks.c`, `run_game.c`） |
| `.ber` マップ形式 | テキストマップ。1 文字 1 タイル（`1/0/P/E/C`）。`maps/` に正常系・異常系を用意 |
| マップ検証 | 個数・文字種・外周壁の静的チェック（`is_invalid_map.c`） |
| 到達可能性探索（flood fill） | マップ複製上で再帰的に塗りつぶし、未到達タイル検出（`has_unreachable_tile.c`） |
| イベント駆動プログラミング | `mlx_loop` とフック登録による入力処理。ポーリングではなくイベントで動く |
| XPM 画像形式 | `assets/` の各タイル画像。MiniLibX が直接読める形式として採用 |
| git サブモジュール | MiniLibX 本体をリポジトリに含めずサブモジュールで取得（`.gitmodules`） |
| 自前ユーティリティ | `srcs/utils/ft_*.c`（`ft_calloc`, `ft_strdup`, `ft_strjoin` 等）。Libft 相当を同梱 |
| Makefile | `so_long` のビルドとサブモジュール側ライブラリの連携 |
