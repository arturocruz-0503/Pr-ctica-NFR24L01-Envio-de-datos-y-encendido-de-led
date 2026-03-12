#include <SPI.h>
#include <RF24.h>

#define CE_PIN 4
#define CSN_PIN 5
#define LED 2

RF24 radio(CE_PIN, CSN_PIN);

const byte direccion[6] = "00001";

void setup() {

  Serial.begin(115200);
  delay(1000);

  Serial.println("Iniciando receptor...");

  pinMode(LED, OUTPUT);

  SPI.begin(18,19,23,5);

  if (!radio.begin()) {
    Serial.println(" NRF24 NO detectado");
    while(1);
  }

  Serial.println(" Antena NRF24 conectada correctamente");

  radio.setChannel(67);
  radio.setPALevel(RF24_PA_LOW);
  radio.setDataRate(RF24_250KBPS);

  radio.openReadingPipe(0, direccion);
  radio.startListening();

  Serial.println(" Receptor listo y esperando señal...");
}

void loop() {

  if (radio.available()) {

    int mensaje;

    radio.read(&mensaje, sizeof(mensaje));

    Serial.println(" Señal recibida");

    if (mensaje == 1) {

      Serial.println(" Encendiendo LED");

      digitalWrite(LED, HIGH);

      delay(1000);

      digitalWrite(LED, LOW);
    }
  }

}