
#include <SPI.h>
#include <LoRa.h>

#define JOY_X PA0
#define JOY_Y PA1

struct RC_Packet {
  uint16_t ch1;
  uint16_t ch3;
};

static uint16_t readMappedChannel(uint8_t pin) {
  uint32_t raw = analogRead(pin);
  return map(raw, 0, 4095, 1000, 2000);
}

void setup() {
  pinMode(JOY_X, INPUT_ANALOG);
  pinMode(JOY_Y, INPUT_ANALOG);

  LoRa.setPins(PA4, PB1, PB0); // NSS, RESET, DIO0

  if (!LoRa.begin(433E6)) {
    while (1) {
    }
  }

  LoRa.setSpreadingFactor(7);
  LoRa.setSignalBandwidth(125E3);
  LoRa.setCodingRate4(5);
  LoRa.setTxPower(17);
}

void loop() {
  RC_Packet pkt;
  pkt.ch1 = readMappedChannel(JOY_X);
  pkt.ch3 = readMappedChannel(JOY_Y);

  LoRa.beginPacket();
  LoRa.write((uint8_t*)&pkt, sizeof(pkt));
  LoRa.endPacket();

  delay(20); // about 50 Hz update rate
}