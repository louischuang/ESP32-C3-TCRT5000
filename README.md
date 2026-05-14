# ESP32-C3 TCRT5000 MVP

這是一個最小可行的 Arduino 測試專案，用 ESP32-C3 讀取 TCRT5000 紅外線反射感測器模組，並透過 Serial Monitor / Serial Plotter 觀察讀值。

## 硬體接線

| TCRT5000 | ESP32-C3 |
| --- | --- |
| VCC | 3V3 |
| GND | GND |
| AO | GPIO4 |
| DO | GPIO3 |

> 不同 ESP32-C3 開發板的可用腳位可能不同。若你的板子 GPIO3/GPIO4 已被佔用，請修改 `ESP32-C3-TCRT5000.ino` 裡的 `ANALOG_PIN` 和 `DIGITAL_PIN`。

## 功能

- 讀取 TCRT5000 類比輸出 `AO`
- 讀取 TCRT5000 數位輸出 `DO`
- 每 200 ms 輸出一次 CSV 格式資料
- 可用 Serial Plotter 觀察 `raw` 和 `threshold`
- 若板子有 `LED_BUILTIN`，偵測到物體時會亮燈

Serial 輸出欄位：

```text
raw,threshold,digital,detected
```

## Arduino IDE 使用方式

1. 安裝 ESP32 board package。
2. 開啟 `ESP32_C3_TCRT5000/ESP32_C3_TCRT5000.ino`。
3. Board 選擇 ESP32-C3 對應板型，例如 `ESP32C3 Dev Module`。
4. 上傳後開啟 Serial Monitor，baud rate 設為 `115200`。
5. 也可以開啟 Serial Plotter，觀察 `raw` 與 `threshold` 的關係。

## Arduino CLI 編譯

```bash
arduino-cli compile --fqbn esp32:esp32:esp32c3 ESP32_C3_TCRT5000
```

## 調整門檻值

先把感測器對著「沒有物體」和「有物體」各測一次，記錄 Serial Plotter 上的 `raw` 大概範圍，再修改：

```cpp
constexpr int ANALOG_THRESHOLD = 1800;
constexpr bool DETECT_WHEN_ANALOG_BELOW_THRESHOLD = true;
```

如果偵測結果剛好相反，把 `DETECT_WHEN_ANALOG_BELOW_THRESHOLD` 改成 `false`。

若只接 `DO`，可以把：

```cpp
constexpr bool USE_ANALOG_INPUT = false;
```

## 目前假設

- TCRT5000 模組使用 3.3V 供電。
- `AO` 輸出接到 ESP32-C3 可讀 ADC 的腳位。
- `DO` 的電位方向依模組上的電位器與比較器而定，必要時可在程式中反轉邏輯。
