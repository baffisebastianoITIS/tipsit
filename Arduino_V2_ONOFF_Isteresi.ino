// ============================================================
// ARDUINO - VERSIONE 2: Controllo ON/OFF CON ISTERESI
// Logica con isteresi:
//   - Riscaldamento ON  se temp scende SOTTO 25°C (soglia bassa)
//   - Riscaldamento OFF se temp sale  SOPRA 27°C  (soglia alta)
//   - Tra 25 e 27°C: mantiene lo stato precedente (zona morta)
// Questo evita rapidi cicli ON/OFF attorno alla soglia
// Invia a ESP32 via SoftwareSerial: temperatura + stato relè
// ============================================================

#include <OneWire.h>
#include <DallasTemperature.h>
#include <SoftwareSerial.h>

// --- Pin ---
#define ONE_WIRE_BUS 14       // Pin sensore DS18B20
#define RELAY_PIN    7        // Pin relè (resistenza riscaldante)

// --- Soglie isteresi ---
#define TEMP_LOW  25.0        // °C: sotto questa → accendi
#define TEMP_HIGH 27.0        // °C: sopra questa → spegni
// Zona morta: tra 25 e 27°C → mantieni stato corrente

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

// SoftwareSerial: RX=3, TX=2 → TX collegato a RX2 (pin 16) dell'ESP32
SoftwareSerial espSerial(3, 2);

bool riscaldamentoAttivo = false; // stato iniziale: spento

void setup() {
  Serial.begin(9600);
  espSerial.begin(9600);
  sensors.begin();

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW); // relè spento all'avvio

  Serial.println("=== V2: Controllo ON/OFF con Isteresi ===");
  Serial.print("Soglia bassa (ON): ");
  Serial.print(TEMP_LOW);
  Serial.print(" °C | Soglia alta (OFF): ");
  Serial.print(TEMP_HIGH);
  Serial.println(" °C");
}

void loop() {
  sensors.requestTemperatures();
  double tempC = sensors.getTempCByIndex(0);

  if (tempC != DEVICE_DISCONNECTED_C) {

    // --- Logica isteresi ---
    if (tempC < TEMP_LOW) {
      // Temperatura sotto la soglia minima → ACCENDI
      riscaldamentoAttivo = true;
    } else if (tempC > TEMP_HIGH) {
      // Temperatura sopra la soglia massima → SPEGNI
      riscaldamentoAttivo = false;
    }
    // Se temp è tra TEMP_LOW e TEMP_HIGH → nessuna modifica (zona morta)

    // --- Applica stato al relè ---
    digitalWrite(RELAY_PIN, riscaldamentoAttivo ? HIGH : LOW);

    // --- Debug seriale PC ---
    Serial.print("Temp: ");
    Serial.print(tempC);
    Serial.print(" °C");

    if (tempC < TEMP_LOW) {
      Serial.print(" [SOTTO soglia]");
    } else if (tempC > TEMP_HIGH) {
      Serial.print(" [SOPRA soglia]");
    } else {
      Serial.print(" [zona morta 25-27°C]");
    }

    Serial.print(" | Riscaldamento: ");
    Serial.println(riscaldamentoAttivo ? "ON" : "OFF");

    // --- Invio a ESP32: "temperatura,stato\n" ---
    espSerial.print(tempC);
    espSerial.print(",");
    espSerial.println(riscaldamentoAttivo ? 1 : 0);

  } else {
    Serial.println("ERRORE: Sensore non trovato!");
    espSerial.println("ERR,0");
    digitalWrite(RELAY_PIN, LOW); // sicurezza: spegni in caso di errore
  }

  delay(2000);
}
