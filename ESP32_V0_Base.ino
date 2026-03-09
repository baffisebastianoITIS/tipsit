#define BLYNK_PRINT Serial

#define BLYNK_TEMPLATE_ID "TMPL47JXomlYd"
#define BLYNK_TEMPLATE_NAME "SMS"
#define BLYNK_AUTH_TOKEN "hEj1f9MQdjyKQ3l6Ps1HsCW-NdH_ME21"



#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>


// ==== WIFI ====
char ssid[] = "Simon";
char pass[] = "beta>>ktm";

// UART2
#define RXD2 16
#define TXD2 17

float temperature = 0;

void setup() {
  Serial.begin(115200);

  Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop() {
  Blynk.run();

  if (Serial2.available()) {
    String data = Serial2.readStringUntil('\n');
    temperature = data.toFloat();

    Serial.print("Temp ricevuta: ");
    Serial.println(temperature);

    // Invia a Blynk su Virtual Pin V0
    Blynk.virtualWrite(V0, temperature);
  }
}