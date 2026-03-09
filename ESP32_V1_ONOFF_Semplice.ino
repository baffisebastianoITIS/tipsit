// ============================================================
// ESP32 - VERSIONE 1: Controllo ON/OFF SEMPLICE
// Riceve da Arduino: "temperatura,stato\n"
// Invia a Blynk: V0=temperatura, V1=stato relè (0 o 1)
// ============================================================

#define BLYNK_PRINT Serial
#define BLYNK_TEMPLATE_ID   "TMPL47JXomlYd"
#define BLYNK_TEMPLATE_NAME "SMS"
#define BLYNK_AUTH_TOKEN    "hEj1f9MQdjyKQ3l6Ps1HsCW-NdH_ME21"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

// --- WiFi ---
char ssid[] = "Simon";
char pass[] = "beta>>ktm";

// --- UART2: RXD2=16 collegato a TX (pin 2) Arduino ---
#define RXD2 16
#define TXD2 17

float temperature  = 0.0;
int   statoRele    = 0;    // 0=OFF, 1=ON

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  Serial.println("=== ESP32 V1: ON/OFF Semplice - in attesa dati Arduino ===");
}

void loop() {
  Blynk.run();

  if (Serial2.available()) {
    String data = Serial2.readStringUntil('\n');
    data.trim();

    // --- Gestione errore ---
    if (data.startsWith("ERR")) {
      Serial.println("Errore sensore ricevuto da Arduino");
      Blynk.virtualWrite(V0, -999);  // valore sentinella errore
      Blynk.virtualWrite(V1, 0);
      return;
    }

    // --- Parsing "temperatura,stato" ---
    int commaIndex = data.indexOf(',');
    if (commaIndex > 0) {
      temperature = data.substring(0, commaIndex).toFloat();
      statoRele   = data.substring(commaIndex + 1).toInt();

      Serial.print("Temp: ");
      Serial.print(temperature);
      Serial.print(" °C | Rele: ");
      Serial.println(statoRele ? "ON" : "OFF");

      // --- Invio a Blynk ---
      Blynk.virtualWrite(V0, temperature);  // gauge temperatura
      Blynk.virtualWrite(V1, statoRele);    // LED stato riscaldamento
    }
  }
}
