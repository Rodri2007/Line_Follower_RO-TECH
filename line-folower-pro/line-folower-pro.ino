#include <Servo.h>
#include <IRremote.h>

#define ESC_PIN 12
#define IR_PIN A5

Servo esc;

uint8_t modo = 0;
uint8_t modoAnt = 0;

int pwmActual = 1000;
float err;
// 0 = apagado
// 1 = turbina armada
// 2 = seguidor de line

void setup() {
  TCCR0B = (TCCR0B & 0b11111000) | 0x02;  // calibrar puertos 5 y 6 a 900 hz

  esc.attach(ESC_PIN, 1000, 2000);
  esc.writeMicroseconds(1000);
  delay(4000);
  IrReceiver.begin(IR_PIN);
  Serial.begin(9600);
  sensorBegin();
  motorBegin();
  //motores(0,0);//1 receptor
  //delay(6000);
 //motorStopAlll();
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
    if (cmd == 24) modo = 3;
  }

  //  APAGADO FORZADO
  if (modo == 0) {
    esc.writeMicroseconds(1000);
    motorStopAlll();
    return;
  }

  // -------- MODOS --------
  if (modo == 1) {
    pwmActual = 1080;
    motores(5, 5);
  }
  if (modo == 2) pwmActual = 1400;
    if (modo == 3) pwmActual = 1000;
  if (modo == 2 || modo == 3) {

    sensorsRead();
    err = getErr();
    PID(err);
    // Serial.println(err);
  }

  esc.writeMicroseconds(pwmActual);
}
