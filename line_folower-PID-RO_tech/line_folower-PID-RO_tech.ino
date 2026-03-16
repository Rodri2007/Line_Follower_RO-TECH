#include <IRremote.h>

#define IR_PIN A5



uint8_t modo = 0;

float err;
// 0 = apagado
// 1 = turbina armada
// 2 = seguidor de line

void setup() {
  TCCR0B = (TCCR0B & 0b11111000) | 0x02;  // calibrar puertos 5 y 6 a 900 hz

  delay(4000);
  IrReceiver.begin(IR_PIN);
  Serial.begin(9600);
  sensorBegin();
  motorBegin();
}
void loop() {

  // -------- IR --------
  if (IrReceiver.decode()) {
    if (IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT) {
      IrReceiver.resume();
      return;
    }

    uint8_t cmd = IrReceiver.decodedIRData.command;
    IrReceiver.resume();

    if (cmd == 69) modo = 0;
    if (cmd == 22) modo = 1;
    if (cmd == 12) modo = 2;
  }

  //  APAGADO FORZADO
  if (modo == 0) {
    motorStopAlll();
    return;
  }

  // -------- MODOS --------
  if (modo == 1) {
   
    motores(5, 5);
  }
  if (modo == 2) {
    sensorsRead();
    err = getErr();
    PID(err);
  }
}