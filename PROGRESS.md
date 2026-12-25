# Progress Log

## Pre-Flight (21–24 Des 2026)
- [x] Akun dibuat & terverifikasi: Cisco NetAcad, MathWorks, IBM SkillsBuild, Beamex, GitHub (`MxCelll`), Credly.
- [x] GitHub 2FA (Authenticator app) aktif; recovery codes tersimpan.
- [x] Tools terpasang & uji asap: OpenPLC, Node-RED, KiCad, LTspice, EMQX + MQTTX.
- [x] OpenPLC smoke test: `%IX0.0` → `%QX0.0` (ladder `NO` → `KOIL`) berhasil di simulator.
- [x] LTspice smoke test: RC low-pass 1kΩ + 1µF, step response `.tran 5ms` berhasil (0V → 1V).
- [x] Node-RED & KiCad aset lama tersedia:
  - Node-RED: canvas editor tersedia (101 node, MQTT/Telegram/Supabase/AES) — belum disanitasi, akan dibuat flow baru untuk P2.
  - KiCad: `AKTUATOR-IOT v3` tersedia; verifikasi CLI 9.0.5 → ERC 0, DRC 0 error, 0 unconnected, 14 warning `lib_footprint_mismatch`.
- [x] Repo GitHub ter-push ke `MxCelll/trse-control-portfolio` (commit awal `e14a7ba`, koreksi pre-flight `65931e8`).
- [x] Koreksi pasca-review DeepSeek:
  - [x] Uji ulang MQTT baru dari Wokwi ESP32 (`Wokwi-GUEST`) → `broker.emqx.io:1883` → topik `trse/preflight/device01/telemetry`, diterima di MQTTX (`Preflight-Public-EMQX`) pada `2026-12-22 19:43:03:483` (sequence 1–3, `preflight_ok`).
  - [x] `.gitignore` diperbarui dengan pola rahasia (`secrets.h`, `credentials.h`, `SECRETS_H.txt`, `flows_cred.json`, `.node-red/`, `.config.*.json*`, dll.).
  - [x] `PROGRESS.md`, `ringkasan_day1_day2.md`, dan `terminal_day2_log.txt` dikoreksi sesuai bukti aktual.
  - [x] Pre-Flight dinyatakan **LULUS PENUH** oleh evaluasi.

## Minggu 1 — Hari 1 (24 Des 2026)
- [x] Blok 1 — **MathWorks Control Design Onramp with Simulink**: selesai 100% pukul 11:03 WIB; sertifikat PDF tersimpan di `credentials/evidence/mathworks-control-design-onramp_2026-12-24.pdf` (commit `e7492f9`). Catatan koreksi konsep PID (Plant vs Controller, Setpoint vs Control Signal, loop feedback, P/I/D, metrik respons) tersimpan di `Minggu1/Day1-notes.md`.
- [x] Blok 2 — **P1 fondasi (Wokwi ESP32 + DHT22 → MQTT)**:
- Saat Blok 2 sempat muncul `rc=-2` (MQTT_CONNECT_FAILED); gejala hilang setelah perubahan Client ID unik (`ESP.getEfuseMac()` + `millis()`), `WiFi.setSleep(false)`, `setSocketTimeout(10)`, dan reconnect MQTTX. Akar penyebab pasti belum terisolasi.
  - Wiring: VCC→3V3, GND→GND, SDA→GPIO15.
  - Library: `PubSubClient`, `DHT sensor library for ESPx` (`DHTesp.h`).
  - Broker uji: `broker.emqx.io:1883` (publik, data dummy).
  - Topic publish: `trse/p1/device01/heartbeat`; MQTTX subscribe: `trse/p1/device01/#`.
  - Payload: `schema: p1.heartbeat.v1`, interval 5 detik, QoS 0, retain false.
  - Hasil: MQTTX menerima sequence 1–3 berurutan pada 24 Des 2026 pukul 14:38:56–14:39:17 WIB (`temperature_c: 24.0`, `humidity_pct: 40.0`, `status: ok`).
  - Evidence: `P1-embedded-control-node/evidence/day1_wokwi_serial.png`, `day1_mqttx_heartbeat.png`.
  - Firmware & konfigurasi: `P1-embedded-control-node/firmware/day1_heartbeat/` (`sketch.ino`, `diagram.json`, `libraries.txt`).
  - Catatan teknis: `P1-embedded-control-node/docs/day1-notes.md`.
- [x] Blok 3 — **IBM SkillsBuild Project Management Fundamentals**: orientasi struktur 2 modul wajib & istilah kunci pukul 14:48 WIB (asesmen/badge Credly belum dikerjakan); catatan di `P4-npi-maintenance-dossier/docs/day1-ibm-pm-orientation.md`.
- [x] Keamanan: tidak ada kredensial privat/secret yang di-commit; `.gitignore` sudah mengabaikan `secrets.h`, `credentials.h`, `SECRETS_H.txt`, `flows_cred.json`, dan `.node-red/`.

## Hambatan / Catatan
- Flow Node-RED lama mengandung token Telegram hardcoded, AES-256-GCM, dan Supabase; wajib dibuat flow P2 baru yang bersih sebelum masuk repo publik.
- Wokwi + MQTT memakai WiFi `Wokwi-GUEST` ke broker publik; broker lokal `localhost` tidak dapat dihubungi langsung dari Wokwi.
- Aset KiCad `AKTUATOR-IOT v3` dijadikan baseline P3 dan akan direvisi menjadi v4 terdokumentasi (pull-up DHT22, filter RC ADC, decoupling, driver buzzer, bereskan warning footprint).
- Saat Blok 2 sempat muncul `rc=-2` (MQTT_CONNECT_FAILED); teratasi setelah koneksi MQTTX di-refresh dan penggunaan Client ID unik (`ESP.getEfuseMac()` + `millis()`) serta `WiFi.setSleep(false)`.
- `terminal_day2_log.txt` di folder bukti ditandai sebagai transkrip yang disunting, bukan raw log independen.

## Fokus Hari 2 (25 Des 2026)
- [ ] Lanjutkan blok Minggu 1: IBM PM Fundamentals (modul/asesmen) dan/atau awal Beamex Pressure Calibration (akhir pekan).
- [ ] Lanjutkan P1: pisahkan pembacaan sensor ke task FreeRTOS dan siapkan kerangka PID lokal (tidak boleh terblokir reconnect MQTT).
- [ ] Jangan menyentuh flow Node-RED lama atau KiCad v3/v4 sebelum waktunya (Minggu 3–4).