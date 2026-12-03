# MQTT Secure Communication – ESP32

## Deskripsi Proyek
Proyek ini merupakan implementasi pengamanan komunikasi MQTT menggunakan ESP32 dan Mosquitto Broker. Pengamanan dilakukan dengan menerapkan autentikasi username dan password agar hanya client dengan kredensial valid yang dapat terhubung ke broker.

## Tujuan
- Mengimplementasikan MQTT Broker privat menggunakan Mosquitto.
- Menerapkan autentikasi username dan password.
- Memisahkan kredensial dari kode utama.
- Menguji koneksi client dengan dan tanpa autentikasi.
- Mengintegrasikan ESP32 dengan MQTT Broker yang telah diamankan.

## Teknologi dan Perangkat
- ESP32 DevKit
- PlatformIO
- Arduino Framework
- Mosquitto MQTT Broker
- PubSubClient
- MQTT Protocol
- Visual Studio Code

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

**Catatan:** File `include/secrets.h` hanya disimpan secara lokal dan tidak diunggah ke GitHub untuk menjaga kerahasiaan kredensial.

## Konfigurasi Kredensial
1. Siapkan file `secrets.example.h` sebagai template.
2. Buat file `include/secrets.h`.
3. Isi username dan password MQTT sesuai konfigurasi Mosquitto.
4. Pastikan `include/secrets.h` tercantum dalam `.gitignore`.

## Konfigurasi MQTT Broker
Broker menggunakan Mosquitto dengan konfigurasi berikut:

| Pengaturan | Nilai |
|---|---|
| MQTT Port | 1883 |
| WebSocket Port | 9001 |
| Anonymous Access | Disabled |
| Authentication | Username dan Password |

Autentikasi diaktifkan menggunakan `allow_anonymous false` dan `password_file` pada konfigurasi Mosquitto.

## Integrasi ESP32
ESP32 dihubungkan ke jaringan Wi-Fi yang sama dengan komputer tempat Mosquitto Broker berjalan.

Koneksi MQTT menggunakan:
- Alamat IP komputer sebagai broker.
- Port MQTT 1883.
- Username dan password dari `secrets.h`.
- Library PubSubClient untuk komunikasi MQTT.

ESP32 melakukan subscribe pada topik:

`polibatam/if316/3312501031/led`

## Pengujian Keamanan

### 1. Pengujian Client Tanpa Autentikasi
Client mencoba melakukan koneksi tanpa username dan password.

Hasil:
```text
Connection Refused: not authorised
Error: The connection was refused
```

**Kesimpulan:** Broker menolak koneksi dari client tanpa autentikasi.

### 2. Pengujian Client dengan Autentikasi
Client melakukan koneksi menggunakan username dan password yang valid.

**Hasil:** Client berhasil terhubung dan melakukan subscribe pada topik MQTT.

### 3. Pengujian Komunikasi ESP32
ESP32 berhasil terhubung ke Wi-Fi dan Mosquitto Broker.

Hasil Serial Monitor:
```text
Wi-Fi tersambung!
IP ESP32: 10.127.245.88
Menghubungkan MQTT... berhasil!
Subscribe topik LED berhasil.
MQTT masuk [polibatam/if316/3312501031/led]: ON
Ikon aktif: PETIR
```

**Kesimpulan:** ESP32 berhasil menerima dan memproses pesan yang dikirim melalui MQTT Broker.

## Status Pengerjaan
- Konfigurasi Mosquitto Broker dengan autentikasi username dan password berhasil dilakukan.
- Pengujian koneksi tanpa autentikasi berhasil ditolak oleh broker.
- ESP32 berhasil terhubung ke broker menggunakan kredensial yang valid.
- Pengujian pengiriman dan penerimaan pesan MQTT berhasil dilakukan.

## Kesimpulan
Implementasi pengamanan komunikasi MQTT berhasil dilakukan menggunakan autentikasi username dan password pada Mosquitto Broker. Client tanpa kredensial yang valid ditolak, sedangkan ESP32 dengan autentikasi yang benar dapat terhubung dan bertukar pesan dengan broker.
