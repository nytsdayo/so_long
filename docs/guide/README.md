# so_long 解説資料

42Tokyo の課題 **so_long** の解説資料。MiniLibX を使った 2D ゲームで、マップファイル（`.ber`）を読み込み、アイテムを全部集めてから出口に到達するとクリアになる。

## 目次

| ページ | 内容 |
|---|---|
| [01-overview.md](01-overview.md) | 目的・要件・提出物・使い方 |
| [02-architecture.md](02-architecture.md) | 全体構成（Mermaid 図）とファイルの役割 |
| [03-flow.md](03-flow.md) | 起動からクリアまでの処理の流れ |
| [04-technologies.md](04-technologies.md) | 扱う技術の一覧 |
| [05-technology-guide.md](05-technology-guide.md) | 各技術の仕組み・使う理由・つまずきどころ |

## 課題概要

- 言語: C（MiniLibX は git サブモジュール）
- 入力: コマンドライン引数で渡す `.ber` マップファイル 1 件
- マップ文字: `1`=壁、`0`=床、`P`=プレイヤー、`E`=出口、`C`=収集アイテム
- 起動時に書式・外周の壁・到達可能性を検証し、不正なら描画前にエラー終了する
