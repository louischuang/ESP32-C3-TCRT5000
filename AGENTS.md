# AGENTS.md

這個檔案給 Codex 或其他 coding agent 讀取，協助維護本 Arduino 專案。

## 專案概要

- 目標：ESP32-C3 連接 TCRT5000 反射式紅外線感測器，建立最小可行測試程式。
- 主要檔案：`ESP32_C3_TCRT5000/ESP32_C3_TCRT5000.ino`
- 目標框架：Arduino
- 目標板型：ESP32-C3，Arduino FQBN 建議使用 `esp32:esp32:esp32c3`

## 維護原則

- 保持 MVP 簡單，優先讓使用者能接線、上傳、看 Serial Plotter。
- 預設以繁體中文撰寫使用者文件。
- 不要加入大型框架或不必要的外部 library。
- 修改腳位、threshold、感測邏輯時，同步更新 `README.md`。
- 若新增功能，先確認 `TODO.md` 是否已有項目，完成後更新勾選狀態或補充說明。

## 驗證方式

優先用 Arduino CLI 編譯：

```bash
arduino-cli compile --fqbn esp32:esp32:esp32c3 ESP32_C3_TCRT5000
```

在 Codex 環境中若可用 shared Arduino CLI container，建議使用：

```bash
/Users/louischuang/.codex/skills/arduino-cli-container/scripts/arduino-container compile --fqbn esp32:esp32:esp32c3 /workspace/ESP32_C3_TCRT5000
```

## 硬體注意事項

- TCRT5000 模組建議以 3.3V 供電，避免 `DO` 或 `AO` 對 ESP32-C3 輸入超過 3.3V。
- ESP32-C3 ADC 腳位依開發板 breakout 而異，若 GPIO4 不可用，改用板子文件標示可 ADC 的 GPIO。
- 部分 TCRT5000 模組的 `DO` 偵測邏輯可能是 LOW active，也可能因電位器調整而變化。

## Coding Style

- 使用 `constexpr` 定義硬體腳位與參數。
- 保持輸出格式穩定，方便 Serial Plotter 與後續資料收集。
- 避免 blocking delay；週期性工作使用 `millis()`。
- 註解要短，主要說明硬體假設或不直覺的設定。
