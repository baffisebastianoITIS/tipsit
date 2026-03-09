// ============================================================
// ESP32 - VERSIONE 2: Controllo ON/OFF CON ISTERESI
// Riceve da Arduino: "temperatura,stato\n"
// Invia a Blynk:
//   V0 = temperatura (gauge/display)
//   V1 = stato relè 0/1 (LED)
//   V2 = testo stato descrittivo ("ON - Riscaldamento", ecc.)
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

// --- Soglie isteresi (solo per display/log, la logica è su Arduino) ---
#define TEMP_LOW  25.0
#define TEMP_HIGH 27.0

float temperature  = 0.0;
int   statoRele    = 0;

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  Serial.println("=== ESP32 V2: ON/OFF con Isteresi - in attesa dati Arduino ===");
}

void loop() {
  Blynk.run();

  if (Serial2.available()) {
    String data = Serial2.readStringUntil('\n');
    data.trim();

    // --- Gestione errore ---
    if (data.startsWith("ERR")) {
      Serial.println("Errore sensore ricevuto da Arduino");
      Blynk.virtualWrite(V0, -999);
      Blynk.virtualWrite(V1, 0);
      Blynk.virtualWrite(V2, "ERRORE SENSORE");
      return;
    }

    // --- Parsing "temperatura,stato" ---
    int commaIndex = data.indexOf(',');
    if (commaIndex > 0) {
      temperature = data.substring(0, commaIndex).toFloat();
      statoRele   = data.substring(commaIndex + 1).toInt();

      // --- Determina testo zona isteresi ---
      String descrizione;
      if (statoRele == 1) {
        descrizione = "ON - Riscaldamento";
      } else if (temperature > TEMP_HIGH) {
        descrizione = "OFF - Sopra soglia";
      } else {
        descrizione = "OFF - Zona morta";
      }

      Serial.print("Temp: ");
      Serial.print(temperature);
      Serial.print(" °C | Stato: ");
      Serial.println(descrizione);

      // --- Invio a Blynk ---
      Blynk.virtualWrite(V0, temperature);   // gauge temperatura
      Blynk.virtualWrite(V1, statoRele);     // LED ON/OFF
      Blynk.virtualWrite(V2, descrizione);   // label testuale
    }
  }
}
