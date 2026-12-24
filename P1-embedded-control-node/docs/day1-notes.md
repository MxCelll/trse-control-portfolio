# P1 — Day 1 Notes (24 Des 2026)

## Scope Hari Ini
- Fondasi P1: ESP32 di Wokwi membaca DHT22 dan mengirim heartbeat JSON via MQTT.
- Belum FreeRTOS, belum PID, belum aktuator.

## Wiring DHT22 di Wokwi
- VCC -> 3V3
- GND -> GND
- SDA -> GPIO15

## Library (`libraries.txt`)
- `PubSubClient`
- `DHT sensor library for ESPx` (menyediakan header `DHTesp.h`)

## MQTT
- Broker uji: `broker.emqx.io:1883` (publik, data dummy)
- Topic publish: `trse/p1/device01/heartbeat`
- Subscribe MQTTX: `trse/p1/device01/#`
- QoS: 0, Retain: false
- Interval publish: 5 detik (5000 ms)
- Client ID: dibuat unik dengan `ESP.getEfuseMac()` + `millis()`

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

Hasil Uji
- Serial Monitor: WiFi connected (10.10.0.2), MQTT connected, published sequence 1–3.
- MQTTX menerima 3 heartbeat berurutan pada 2026-12-24 14:38:56 s.d. 14:39:17 WIB.
- Nilai sensor: suhu 24.0 °C, kelembapan 40.0 % (simulasi Wokwi).
- Tidak ada reconnect loop; koneksi stabil setelah Client ID unik diterapkan.

Hambatan & Pelajaran
- Library DHTesp di libraries.txt harus ditulis sebagai DHT sensor library for ESPx, bukan DHTesp.
- Sebelumnya sempat rc=-2 (MQTT_CONNECT_FAILED); teratasi setelah reconnect MQTTX dan penggunaan Client ID unik + WiFi.setSleep(false).

Catatan Keamanan & Rencana Lanjut
- Broker publik hanya untuk simulasi/data dummy. Untuk firmware produksi P1: gunakan EMQX privat + TLS 8883 + secrets.h lokal (masuk .gitignore), rotasi kredensial lama.
- Berikutnya (Hari 2/Blok lanjutan): FreeRTOS task terpisah untuk sensor, kontrol PID lokal (tidak boleh terblokir reconnect MQTT), dan aktuator.

### D. Update `P1-embedded-control-node/README.md`
Ubah baris `Status: Belum mulai` menjadi:
```markdown
Status: Sedang berjalan (Day 1 selesai: Wokwi DHT22 heartbeat via MQTT)