# P1 — Embedded Control Node

Status: Sedang berjalan — Day 1 selesai (Wokwi ESP32 + DHT22 heartbeat via MQTT, 24 Des 2026)  
Target: ESP32/STM32 + FreeRTOS + MQTT + kontrol PID.  
Artefak: kode firmware, diagram task, log MQTT, laporan tuning PID, README teknis.

## Progres
- Day 1: heartbeat JSON `p1.heartbeat.v1` dari Wokwi ESP32 + DHT22 ke `trse/p1/device01/heartbeat` (broker publik `broker.emqx.io:1883`, data dummy). Bukti di `evidence/`, firmware di `firmware/day1_heartbeat/`, catatan di `docs/day1-notes.md`.
- Berikutnya: pemisahan task FreeRTOS (telemetri vs kontrol/tick periodik), reconnect MQTT non-blocking, lalu kerangka PID lokal.