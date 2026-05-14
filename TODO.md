# TODO

## MVP 後續

- [ ] 實測不同材質、距離、角度下的 `raw` 範圍。
- [ ] 根據實測結果調整 `ANALOG_THRESHOLD`。
- [ ] 確認目前使用的 ESP32-C3 開發板 GPIO3/GPIO4 是否適合長期接線。
- [ ] 加入啟動時自動校準 baseline 的流程。
- [ ] 加入 moving average 或 median filter，降低讀值抖動。
- [ ] 若用於循跡，增加黑線/白底模式切換。
- [ ] 若用於計數，加入 debounce 與 edge detection。
- [ ] 補上實際接線照片或 wiring diagram。
- [ ] 記錄已驗證的板型、Arduino core 版本、上傳設定。

## 可選功能

- [ ] 將參數整理到 `config.h`。
- [ ] 用按鍵或 Serial command 重新校準。
- [ ] 用 LED 或蜂鳴器顯示偵測狀態。
- [ ] 加入簡單單元測試，把 threshold 判斷邏輯抽出來驗證。
