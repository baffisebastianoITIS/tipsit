// ============================================================
// ARDUINO - VERSIONE 1: Controllo ON/OFF SEMPLICE
// Logica: resistenza ON se temp < 25°C, OFF se temp >= 25°C
// Invia a ESP32 via SoftwareSerial: temperatura + stato rele
// ============================================================

#include <OneWire.h>
#include <DallasTemperature.h>
#include <SoftwareSerial.h>

// --- Pin ---
#define ONE_WIRE_BUS 14       // Pin sensore DS18B20
#define RELAY_PIN    7        // Pin relè (resistenza riscaldante)

// --- Soglia ON/OFF ---
#define TEMP_SETPOINT 25.0    // °C: sotto questa temperatura si accende

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

// SoftwareSerial: RX=3, TX=2 → TX collegato a RX2 (pin 16) dell'ESP32
SoftwareSerial espSerial(3, 2);

bool riscaldamentoAttivo = false;

void setup() {
  Serial.begin(9600);
  espSerial.begin(9600);
  sensors.begin();

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW); // relè spento all'avvio

  Serial.println("=== V1: Controllo ON/OFF Semplice ===");
  Serial.print("Setpoint: ");
  Serial.print(TEMP_SETPOINT);
  Serial.println(" °C");
}

void loop() {
  sensors.requestTemperatures();
  double tempC = sensors.getTempCByIndex(0);

  if (tempC != DEVICE_DISCONNECTED_C) {

    // --- Logica ON/OFF semplice ---
    if (tempC < TEMP_SETPOINT) {
      riscaldamentoAttivo = true;
      digitalWrite(RELAY_PIN, HIGH); // relè ON
    } else {
      riscaldamentoAttivo = false;
      digitalWrite(RELAY_PIN, LOW);  // relè OFF
    }

    // --- Debug seriale PC ---
    Serial.print("Temp: ");
    Serial.print(tempC);
    Serial.print(" °C | Riscaldamento: ");
    Serial.println(riscaldamentoAttivo ? "ON" : "OFF");

    // --- Invio a ESP32: "temperatura,stato\n" ---
    // stato: 1=ON, 0=OFF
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
