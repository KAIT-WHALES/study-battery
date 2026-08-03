# study-battery

SPIKE-RT アプリ。ハブの LED にバッテリーの電圧 / 電流を表示します。

## 操作

| ボタン | 動作 |
|--------|------|
| 左 | 電圧表示モード（単位: 100mV。例: 78 = 7.8V）|
| 右 | 電流表示モード（単位: 10mA。例: 12 = 120mA）|
| 中央 | 終了 |

モード切替時はまず `V` / `A` を短く表示し、その後数値を更新し続けます。

## ビルド / 実行

etrobo 環境で:

```bash
cd ~/etrobo
make img=study-battery
make img=study-battery up
```

## 構成

- `app.c` / `app.h` / `app.cfg` / `app.cdl` — SPIKE-RT アプリケーション
- `Makefile.inc` — 追加リンク（`-lm`）
