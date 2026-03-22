#include <Arduino.h>
#include <SPI.h>
#include <LoRa.h>

#define SBUS_CH 16
#define SBUS_LEN 25

HardwareSerial SBUS(USART1);

uint16_t sbusCh[SBUS_CH];
uint8_t sbusFrame[SBUS_LEN];

struct RC_Packet {
  uint16_t ch1;
  uint16_t ch3;
};

uint16_t pwmToSbus(uint16_t pwm) {
  return map(pwm, 1000, 2000, 172, 1811);
}

void buildSBUS() {
  sbusFrame[0] = 0x0F;
  uint16_t c[SBUS_CH];

  for (int i = 0; i < SBUS_CH; i++) {
    c[i] = sbusCh[i] & 0x07FF;
  }

  sbusFrame[1]  = c[0];
  sbusFrame[2]  = (c[0] >> 8) | (c[1] << 3);
  sbusFrame[3]  = (c[1] >> 5) | (c[2] << 6);
  sbusFrame[4]  = (c[2] >> 2);
  sbusFrame[5]  = (c[2] >> 10) | (c[3] << 1);
  sbusFrame[6]  = (c[3] >> 7) | (c[4] << 4);
  sbusFrame[7]  = (c[4] >> 4) | (c[5] << 7);
  sbusFrame[8]  = (c[5] >> 1);
  sbusFrame[9]  = (c[5] >> 9) | (c[6] << 2);
  sbusFrame[10] = (c[6] >> 6) | (c[7] << 5);
  sbusFrame[11] = (c[7] >> 3);
  sbusFrame[12] = c[8];
  sbusFrame[13] = (c[8] >> 8) | (c[9] << 3);
  sbusFrame[14] = (c[9] >> 5) | (c[10] << 6);
  sbusFrame[15] = (c[10] >> 2);
  sbusFrame[16] = (c[10] >> 10) | (c[11] << 1);
  sbusFrame[17] = (c[11] >> 7) | (c[12] << 4);
  sbusFrame[18] = (c[12] >> 4) | (c[13] << 7);
  sbusFrame[19] = (c[13] >> 1);
  sbusFrame[20] = (c[13] >> 9) | (c[14] << 2);
  sbusFrame[21] = (c[14] >> 6) | (c[15] << 5);
  sbusFrame[22] = (c[15] >> 3);
  sbusFrame[23] = 0x00;
  sbusFrame[24] = 0x00;
}

void setup() {
  for (int i = 0; i < SBUS_CH; i++) {
    sbusCh[i] = pwmToSbus(1500);
  }

  SBUS.begin(100000, SERIAL_8E2);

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
  int packetSize = LoRa.parsePacket();

  if (packetSize == sizeof(RC_Packet)) {
    RC_Packet pkt;
    LoRa.readBytes((uint8_t*)&pkt, sizeof(pkt));

    sbusCh[0] = pwmToSbus(pkt.ch1); // CH1
    sbusCh[2] = pwmToSbus(pkt.ch3); // CH3
  }

  buildSBUS();
  SBUS.write(sbusFrame, SBUS_LEN);
  delayMicroseconds(9000);
}