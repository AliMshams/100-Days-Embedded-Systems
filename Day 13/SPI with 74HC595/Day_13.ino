#include <SPI.h>

const int DATA_PIN = 11, CLOCK_PIN = 13, LATCH_PIN = 10;

void setup() {
  Serial.begin(9600);
  pinMode(DATA_PIN, OUTPUT);
  pinMode(CLOCK_PIN, OUTPUT);
  pinMode(LATCH_PIN, OUTPUT);

  // shiftOut has to be timed first, before SPI takes over pins 11 and 13
  unsigned long shiftStart = micros();
  digitalWrite(LATCH_PIN, LOW);
  shiftOut(DATA_PIN, CLOCK_PIN, MSBFIRST, 255);
  digitalWrite(LATCH_PIN, HIGH);
  unsigned long shiftEnd = micros();
  unsigned long shiftElapsed = shiftEnd - shiftStart;

  // same byte again, this time with hardware SPI
  SPI.begin();
  unsigned long SPI_Start = micros();
  digitalWrite(LATCH_PIN, LOW);
  SPI.transfer(255);
  digitalWrite(LATCH_PIN, HIGH);
  unsigned long SPI_End = micros();
  unsigned long SPI_Elapsed = SPI_End - SPI_Start;

  Serial.print("Shift out time (us): ");
  Serial.println(shiftElapsed);
  Serial.print("SPI time (us): ");
  Serial.println(SPI_Elapsed);
}

void loop() {
  for(int i = 0; i < 8; i++) {
    writeByte(1 << i);
    delay(100);
  }

  // skip 7 and 0 on the way back so the end LEDs don't pause twice
  for(int j = 6; j > 0;j--) {
    writeByte(1 << j);
    delay(100);
  }
}

void writeByte(byte value) {
  digitalWrite(LATCH_PIN, LOW);
  SPI.transfer(value);
  digitalWrite(LATCH_PIN, HIGH);
}