
#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <LedControl.h>
#include "secrets.h"

// ================= WIFI =================
const char* WIFI_SSID = "Polibatam TA L10";
const char* WIFI_PASS = "";

// ================= MQTT =================
const char* MQTT_SERVER = "192.168.18.20";
const int MQTT_PORT = 1883;

const char* TOPIC_SUARA =
  "polibatam/if316/3312501040/suara";

const char* TOPIC_LED =
  "polibatam/if316/3312501031/led";

const char* TOPIC_PIR =
  "polibatam/if316/3312501040/pir";

// ================= PIN ==================
#define PIN_SUARA 21
#define PIN_PIR   27

#define DIN_PIN 23
#define CLK_PIN 18
#define CS_PIN  5

// MAX7219: DIN, CLK, CS, jumlah modul
LedControl matrix(DIN_PIN, CLK_PIN, CS_PIN, 1);

WiFiClient espClient;
PubSubClient mqtt(espClient);

// KY-037 umumnya aktif LOW ketika mendeteksi suara.
// Jika sensor kamu aktif HIGH, ganti LOW menjadi HIGH.
const int SUARA_AKTIF = LOW;

// ================= VARIABEL ==============
int suaraSebelumnya;
int pirSebelumnya;
int jumlahSuara = 0;

unsigned long waktuSuara = 0;
const unsigned long JEDA_SUARA = 300;

String ikonAktif = "PETIR";

// ================= POLA IKON 8x8 =========

// PETIR versi 180 derajat
byte ikonPetir_180[8] = {
  B00000110,
  B00001100,
  B00011000,
  B00011100,
  B00111110,
  B00110000,
  B00110000,
  B00100000
};

// KUNCI versi 180 derajat
byte ikonKunci_180[8] = {
  B00111100,
  B01000010,
  B00111100,
  B00011000,
  B00011000,
  B00011000,
  B00011000,
  B00011000
};

// GHOST versi 180 derajat
byte ikonGhost_180[8] = {
  B00111100,
  B01111110,
  B11011011,
  B11011011,
  B11111111,
  B10111101,
  B10100101,
  B10010101
};

// LED MATI
byte ikonKosong[8] = {
  B00000000,
  B00000000,
  B00000000,
  B00000000,
  B00000000,
  B00000000,
  B00000000,
  B00000000
};

// ================= TAMPILKAN IKON ========
void tampilkanIkon(byte ikon[8]) {
  for (int baris = 0; baris < 8; baris++) {
    matrix.setRow(0, baris, ikon[baris]);
  }
}

// ================= PILIH IKON ============
void pilihIkon(String nama) {
  nama.trim();
  nama.toUpperCase();

  if (nama == "PETIR" || nama == "STAR") {
    ikonAktif = "PETIR";
    tampilkanIkon(ikonPetir_180);
  }
  else if (nama == "KUNCI" || nama == "KEY") {
    ikonAktif = "KUNCI";
    tampilkanIkon(ikonKunci_180);
  }
  else if (nama == "GHOST") {
    ikonAktif = "GHOST";
    tampilkanIkon(ikonGhost_180);
  }
  else if (nama == "OFF") {
    ikonAktif = "OFF";
    tampilkanIkon(ikonKosong);
  }

  Serial.print("Ikon aktif: ");
  Serial.println(ikonAktif);
}

// ================= WIFI ==================
void sambungWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  Serial.print("Menghubungkan Wi-Fi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWi-Fi tersambung!");
  Serial.print("IP ESP32: ");
  Serial.println(WiFi.localIP());
}

// ================= MQTT CALLBACK =========
void callback(char* topic, byte* payload,
              unsigned int length) {
  String pesan = "";

  for (unsigned int i = 0; i < length; i++) {
    pesan += (char)payload[i];
  }

  Serial.print("MQTT masuk [");
  Serial.print(topic);
  Serial.print("]: ");
  Serial.println(pesan);

  if (String(topic) == TOPIC_LED) {
    pilihIkon(pesan);
  }
}

// ================= MQTT CONNECT ==========
void sambungMQTT() {
  while (!mqtt.connected()) {
    String clientId =
      "ESP32-Kiosk-" +
      String((uint32_t)ESP.getEfuseMac(), HEX);

    Serial.print("Menghubungkan MQTT...");

  if (mqtt.connect(clientId.c_str(), MQTT_USER, MQTT_PASSWORD)) {
      Serial.println(" berhasil!");

      mqtt.subscribe(TOPIC_LED);

      mqtt.publish(
        TOPIC_SUARA,
        "{\"suara\":false,\"jumlah\":0}"
      );

      mqtt.publish(
        TOPIC_PIR,
        "{\"gerakan\":false}"
      );

      Serial.println("Subscribe topik LED berhasil.");
    }
    else {
      Serial.print(" gagal, kode: ");
      Serial.println(mqtt.state());
      delay(2000);
    }
  }
}

// ================= SETUP =================
void setup() {
  Serial.begin(115200);

  pinMode(PIN_SUARA, INPUT);
  pinMode(PIN_PIR, INPUT);

  matrix.shutdown(0, false);
  matrix.setIntensity(0, 5);
  matrix.clearDisplay(0);

  suaraSebelumnya = digitalRead(PIN_SUARA);
  pirSebelumnya = digitalRead(PIN_PIR);

  pilihIkon("PETIR");

  sambungWiFi();

  mqtt.setServer(MQTT_SERVER, MQTT_PORT);
  mqtt.setCallback(callback);
  mqtt.setBufferSize(256);
}

// ================= LOOP ==================
void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    sambungWiFi();
  }

  if (!mqtt.connected()) {
    sambungMQTT();
  }

  mqtt.loop();

  unsigned long sekarang = millis();

  // ---------- KY-037 SENSOR SUARA ----------
  int suaraSekarang = digitalRead(PIN_SUARA);

  bool suaraAktif =
    (suaraSekarang == SUARA_AKTIF);

  bool suaraSebelumnyaAktif =
    (suaraSebelumnya == SUARA_AKTIF);

  if (suaraAktif &&
      !suaraSebelumnyaAktif &&
      sekarang - waktuSuara >= JEDA_SUARA) {

    jumlahSuara++;
    waktuSuara = sekarang;

    // Suara terdeteksi: tampilkan petir
    pilihIkon("PETIR");

    String data =
      "{\"suara\":true,\"jumlah\":" +
      String(jumlahSuara) + "}";

    mqtt.publish(TOPIC_SUARA, data.c_str());

    Serial.print("Data suara dikirim: ");
    Serial.println(data);
  }

  suaraSebelumnya = suaraSekarang;

  // ---------- PIR SENSOR GERAK ------------
  int pirSekarang = digitalRead(PIN_PIR);

  if (pirSekarang != pirSebelumnya) {
    pirSebelumnya = pirSekarang;

    bool gerakan = (pirSekarang == HIGH);

    String data =
      String("{\"gerakan\":") +
      (gerakan ? "true" : "false") + "}";

    mqtt.publish(TOPIC_PIR, data.c_str());

    Serial.print("Data PIR dikirim: ");
    Serial.println(data);
  }

  delay(10);
}
