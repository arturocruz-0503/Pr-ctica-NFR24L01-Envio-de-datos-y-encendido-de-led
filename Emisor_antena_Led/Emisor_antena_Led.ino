#include <SPI.h>
#include <RF24.h>

#define CE_PIN 4
#define CSN_PIN 5
#define BOTON 14

RF24 radio(CE_PIN, CSN_PIN);

const byte direccion[6] = "00001";

void setup() {

  Serial.begin(115200);
  delay(1000);

  Serial.println("Iniciando transmisor...");

  pinMode(BOTON, INPUT_PULLUP);

  SPI.begin(18,19,23,5);

  if (!radio.begin()) {
    Serial.println(" NRF24 NO detectado");
    while(1);
  }

  Serial.println(" Antena NRF24 conectada correctamente");

  radio.setChannel(67);
  radio.setPALevel(RF24_PA_LOW);
  radio.setDataRate(RF24_250KBPS);

  radio.openWritingPipe(direccion);
  radio.stopListening();

  Serial.println("Transmisor listo");
}

void loop() {

  int estadoBoton = digitalRead(BOTON);

  if (estadoBoton == LOW) {

    int mensaje = 1;

    Serial.println(" Enviando señal...");

    bool enviado = radio.write(&mensaje, sizeof(mensaje));

    if (enviado) {
      Serial.println(" Señal enviada correctamente");
    } else {
      Serial.println(" Error al enviar señal");
    }

    delay(500);
  }

}