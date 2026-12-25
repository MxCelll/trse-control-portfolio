# P1 — Day 1 Notes (24 Des 2026)

## Scope Hari 1
- Fondasi P1: Wokwi ESP32 membaca DHT22 dan mengirim heartbeat JSON via MQTT.
- Belum FreeRTOS, belum PID, belum aktuator, belum TLS/kredensial privat.

## Wiring DHT22 (Wokwi)
- VCC -> 3V3
- GND -> GND
- SDA -> GPIO15 (catatan hardware: GPIO15 adalah strapping pin; perlu dicek dampaknya saat boot di board fisik, dan DHT22 butuh pull-up data yang layak)

## Library (`libraries.txt`)
- `PubSubClient`
- `DHT sensor library for ESPx` (menyediakan header `DHTesp.h`)

## MQTT
- Broker uji: `broker.emqx.io:1883` (publik, data dummy — bukan untuk setpoint/aktuator nyata)
- Topic publish: `trse/p1/device01/heartbeat`
- Subscribe MQTTX: `trse/p1/device01/#`
- QoS: 0, Retain: false
- Interval publish di firmware: 5 detik (5000 ms)
- Client ID unik: `ESP.getEfuseMac()` + `millis()`

## Struktur Payload (`p1.heartbeat.v1`)
```json
{
  "schema": "p1.heartbeat.v1",
  "device_id": "wokwi-esp32-01",
  "sequence": 1,
  "uptime_ms": 7070,
  "temperature_c": 24.0,
  "humidity_pct": 40.0,
  "status": "ok"
}
```

## Hasil Uji
- Serial Monitor Wokwi: WiFi connected (`10.10.0.2`), MQTT connected, publish sequence 1–3 dengan `uptime_ms` 7070 → 12070 → 17070 (selisih tepat 5 detik).
- MQTTX menerima 3 payload `p1.heartbeat.v1` pada 24 Des 2026 pukul 14:38:56 s.d. 14:39:17 WIB (`temperature_c: 24.0`, `humidity_pct: 40.0`, `status: ok`).
- Anomali yang perlu ditindaklanjuti: timestamp terima di MQTTX berjarak ≈11,2 detik dan 9,9 detik—bukan 5 detik seperti serial. Tiga pesan belum cukup untuk menyatakan koneksi stabil; perlu soak test 60–120 detik dan membandingkan `uptime_ms` serial dengan waktu terima MQTTX.

## Hambatan & Pelajaran
- `libraries.txt` harus memakai nama `DHT sensor library for ESPx`, bukan `DHTesp`.
- Sebelumnya muncul `rc=-2` (`MQTT_CONNECT_FAILED`). Gejala hilang setelah perubahan Client ID unik (`ESP.getEfuseMac()` + `millis()`), `WiFi.setSleep(false)`, `client.setSocketTimeout(10)`, dan reconnect MQTTX. Akar penyebab pasti belum terisolasi (beberapa variabel diubah bersamaan; reconnect MQTTX sendiri tidak memengaruhi koneksi ESP32 karena MQTTX hanya subscriber).

## Keamanan, Arsitektur & Rencana Lanjut
- Broker publik hanya untuk simulasi/data dummy. Produksi P1 wajib: EMQX privat + autentikasi/ACL + `WiFiClientSecure` + CA certificate + port 8883 + `secrets.h` lokal (di-ignore Git), dan rotasi kredensial lama.
- Firmware Hari 1 masih blocking: `reconnect()` memakai `while (!client.connected())` + `delay(3000)`, `setup_wifi()` belum menangani putusnya WiFi, dan `setSocketTimeout(10)` dapat menahan task hingga 10 detik. Hari 2: pisahkan task telemetri & kontrol, gunakan `vTaskDelayUntil`, reconnect periodik non-blocking dengan backoff, dan tetap tanpa PID penuh dulu.
- Catatan PID: derivative langsung pada error menimbulkan setpoint kick (gunakan derivative pada measurement/setpoint weighting); integral tidak otomatis menghilangkan steady-state error bila aktuator saturasi; DHT22 lambat dan berisik sehingga bukan plant ideal untuk tuning D—mulai dari model/simulasi orde pertama dulu.