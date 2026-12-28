# 02. 構成 — so_long

```mermaid
graph TD
    MAIN["srcs/main.c<br/>main"] --> PARSE["srcs/parse/<br/>parse_args / parse_map / read_map"]
    PARSE --> VALID["検証<br/>is_invalid_map / has_unreachable_tile"]
    VALID --> MAP["srcs/map/<br/>get_map / count_tile / find_tile"]
    MAP --> GAME["srcs/game/<br/>setup_game / set_hooks / run_game"]
    GAME --> GFX["srcs/graphics/<br/>open_window / load_images / draw_map"]
    GAME --> PLAYER["srcs/player/<br/>move_player"]
    PLAYER --> GFX
    GFX --> MLX["MiniLibX<br/>（サブモジュール）"]
    GAME --> EXIT["exit_game / free_game<br/>リソース解放"]
    UTIL["srcs/utils/<br/>ft_* 自前ユーティリティ"] -.-> PARSE
    UTIL -.-> GAME
```

## 構成要素とファイルの役割

| 領域 | ファイル | 役割 |
|---|---|---|
| 起動 | `srcs/main.c` | `parse_args` → `parse_map` → `get_map` → `open_window` → `setup_game` → `set_hooks` → `run_game` の順に呼ぶ制御点 |
| 引数・読込 | `srcs/parse/parse_args.c`, `read_map.c`, `parse_map.c`, `get_next_line.c` | 引数チェック、ファイルを行単位で読みマップ文字列配列化 |
| 検証 | `srcs/parse/is_invalid_map.c` | 個数・文字種・外周の壁を検証 |
| 検証 | `srcs/parse/has_unreachable_tile.c` | マップを複製し flood fill で到達可能性を検証 |
| マップ操作 | `srcs/map/get_map.c`, `count_tile.c`, `find_tile.c`, `free_map.c` | 文字列配列を `t_map` 化、タイル数え・位置検索・解放 |
| ゲーム進行 | `srcs/game/setup_game.c`, `run_game.c`, `set_hooks.c`, `exit_game.c`, `free_game.c` | 初期化、MiniLibX ループ開始、フック登録、終了と解放 |
| 描画 | `srcs/graphics/open_window.c`, `load_images.c`, `draw_map.c`, `draw_image.c`, `destroy_graphics.c` | ウィンドウ生成、XPM 読込、タイルごとの描画、破棄 |
| プレイヤー | `srcs/player/move_player.c` | `move_player(game, keycode)`。移動・収集・ゴール判定 |
| 共通部品 | `srcs/utils/ft_*.c`, `put_error.c` | 文字列・メモリ操作と `put_error` によるエラー出力 |
| 定義 | `includes/games.h`, `struct.h`, `utils.h` | `t_game` / `t_map` / `t_position` 等の型と定数。各モジュール内部用に `*_internal.h` も併置 |
