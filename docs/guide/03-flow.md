# 03. 処理の流れ — so_long

```mermaid
flowchart TD
    A["起動 ./so_long map.ber"] --> B{"parse_args<br/>引数は .ber 1件か"}
    B -->|No| E1["エラー出力して終了"]
    B -->|Yes| C["parse_map / read_map<br/>ファイルを読み文字列配列へ"]
    C --> D{"is_invalid_map<br/>個数・文字・外周は正しいか"}
    D -->|No| E1
    D -->|Yes| F{"has_unreachable_tile<br/>flood fill で全 C と E に届くか"}
    F -->|届かないタイルあり| E1
    F -->|全部届く| G["get_map で t_map 化"]
    G --> H["open_window / load_images<br/>ウィンドウと画像を用意"]
    H -->|失敗| E1
    H --> I["setup_game / set_hooks / run_game<br/>mlx_loop 開始"]
    I --> J{"キー入力イベント"}
    J --> K["move_player: 移動先を見る"]
    K -->|壁 1| J
    K -->|C| L["アイテム収集して進む"]
    K -->|E かつ全収集済み| M["クリアして exit_game"]
    K -->|床 0 など| J
    L --> J
    J -->|ウィンドウを閉じる| M
    M --> N["free_game で画像・ウィンドウ・マップを解放"]
```

## 手順説明

1. **入力**: 引数の `.ber` を `get_next_line` ベースの読み込みで全行読み、行の配列にする。
2. **検証（描画前）**: 個数（P=1, E=1, C≥1）、許可文字だけか、外周が壁か、を `is_invalid_map` で確認。続いて `has_unreachable_tile` がマップの複製上で flood fill し、未到達の `0`/`E`/`C` が残れば不正とする。検証を通らないマップではウィンドウを開かない。
3. **初期化**: `open_window` でマップ寸法に合うウィンドウを作り、`load_images` で `assets/` の XPM を読み込む。起動失敗時はそのまま終了する（直近コミットでもこの経路が手入れされている）。
4. **実行**: `mlx_loop` のイベント駆動。キー入力のたびに `move_player` が移動可否・収集・ゴールを判定し、`draw_map` が再描画する。
5. **出力**: 画面描画そのものが主出力。エラー時は `put_error` で標準エラーへ出し、終了コードは失敗になる。
