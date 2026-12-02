# MQTT Secure Communication – ESP32

## Deskripsi Proyek
Proyek ini merupakan implementasi pengamanan komunikasi MQTT menggunakan ESP32 dan Mosquitto Broker. Pengamanan dilakukan dengan menerapkan autentikasi username dan password agar hanya client yang memiliki kredensial valid yang dapat terhubung ke broker.

## Tujuan
- Mengimplementasikan MQTT Broker privat menggunakan Mosquitto.
- Menerapkan autentikasi username dan password.
- Memisahkan kredensial dari kode utama.
- Menguji penolakan koneksi dari client tanpa autentikasi.

## Teknologi dan Perangkat
- ESP32 DevKit
- PlatformIO
- Arduino Framework
- Mosquitto MQTT Broker
- PubSubClient
- MQTT Protocol

## Struktur Proyek
```text
P10-IoT/
├── include/
│   ├── avr/
│   └── secrets.h
├── lib/
├── src/
│   ├── main.cpp
│   └── pemantau.html
├── test/
├── platformio.ini
├── secrets.example.h
├── .gitignore
└── README.md
```

**Catatan:** `secrets.h` hanya disimpan secara lokal dan tidak diunggah ke GitHub.

## Konfigurasi Kredensial
1. Salin file `secrets.example.h`.
2. Buat file `include/secrets.h`.
3. Isi username dan password MQTT sesuai konfigurasi Mosquitto.
4. Pastikan file `include/secrets.h` tetap tercantum dalam `.gitignore`.

## Konfigurasi MQTT Broker
Broker menggunakan Mosquitto dengan konfigurasi:
- Port MQTT: `1883`
- Port WebSocket: `9001`
- Anonymous access: disabled
- Authentication: username dan password

## Pengujian Keamanan
Pengujian dilakukan dengan dua kondisi:
1. Client tanpa username dan password harus ditolak oleh broker.
2. Client dengan kredensial yang benar dapat terhubung dan melakukan subscribe.

## Status Pengerjaan
Konfigurasi Mosquitto dan pengujian autentikasi menggunakan client MQTT telah dilakukan. Integrasi dan pengujian menggunakan perangkat ESP32 dilanjutkan setelah perangkat tersedia.