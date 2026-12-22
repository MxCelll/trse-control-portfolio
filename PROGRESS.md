# Progress Log

## Pre-Flight (21–22 Des 2026)
- [x] Akun dibuat & terverifikasi: Cisco NetAcad, MathWorks, IBM SkillsBuild, Beamex, GitHub (`MxCelll`), Credly.
- [x] GitHub 2FA (Authenticator app) aktif; recovery codes tersimpan.
- [x] Tools terpasang & uji asap: OpenPLC, Node-RED, KiCad, LTspice, EMQX + MQTTX.
- [x] OpenPLC smoke test: `%IX0.0` → `%QX0.0` (ladder `NO` → `KOIL`) berhasil di simulator.
- [x] LTspice smoke test: RC low-pass 1kΩ + 1µF, step response `.tran 5ms` berhasil (0V → 1V).
- [x] Node-RED & KiCad aset lama tersedia:
  - Node-RED: canvas editor tersedia (101 node, MQTT/Telegram/Supabase/AES) — **belum disanitasi**, akan dibuat flow baru untuk P2.
  - KiCad: `AKTUATOR-IOT v3` tersedia; verifikasi CLI 9.0.5 → ERC 0, DRC 0 error, 0 unconnected, **14 warning `lib_footprint_mismatch`**.
- [x] Inisialisasi repo GitHub selesai & ter-push ke `MxCelll/trse-control-portfolio` (commit awal `e14a7ba7b56ed3682fda3aa56f75924ae3fec514`).
- [x] Koreksi pasca-review DeepSeek (22 Des):
  - [x] Uji ulang MQTT baru dari Wokwi ESP32 (`Wokwi-GUEST`) → `broker.emqx.io:1883` → topik `trse/preflight/device01/telemetry`, diterima di MQTTX (`Preflight-Public-EMQX`) pada `2026-12-22 19:43:03:483` (sequence 1–3, `preflight_ok`).
  - [x] `.gitignore` diperbarui dengan pola rahasia (`secrets.h`, `credentials.h`, `flows_cred.json`, `.node-red/`, dll.).
  - [x] `PROGRESS.md` dan `ringkasan_day1_day2.md` dikoreksi sesuai bukti aktual.
- [ ] Mulai Minggu 1 (23–27 Des): MathWorks Control Design Onramp, IBM PM Fundamentals, Beamex Pressure Calibration, fondasi P1.

## Hambatan / Catatan
- Flow Node-RED lama mengandung token Telegram hardcoded, AES-256-GCM, dan Supabase; wajib disanitasi/dibuat flow P2 baru sebelum masuk repo publik.
- Wokwi + MQTT memakai WiFi `Wokwi-GUEST` ke broker publik; broker lokal `localhost` tidak dapat dihubungi langsung dari Wokwi.
- Aset KiCad `AKTUATOR-IOT v3` dijadikan baseline P3 dan akan direvisi menjadi v4 terdokumentasi (pull-up DHT22, filter RC ADC, decoupling, driver buzzer, bereskan warning footprint).
- `terminal_day2_log.txt` di folder bukti ditandai sebagai transkrip yang disunting, bukan raw log independen.