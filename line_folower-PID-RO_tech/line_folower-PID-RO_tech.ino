#include <IRremote.h>

#define IR_PIN A5

uint8_t estado = 0;


float err;
// 0 = apagado
// 1 = turbina armada
// 2 = seguidor de line

struct Config {
 
  float kp;         //constante proporcional
  float kd;         //constante derivativa
  float ki;        //constante integral

  int vel_base;
  int vel_max;

};

Config config;


void setup() {
  TCCR0B = (TCCR0B & 0b11111000) | 0x02;  // calibrar puertos 5 y 6 a 900 hz

  delay(4000);
  IrReceiver.begin(IR_PIN);
  Serial.begin(9600);
  sensorBegin();
  motorBegin();

  config.kp = 3.2;
  config.kd = 2;
  config.ki = 0;
  config.vel_base = 80;
  config.vel_max = 120;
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

    if (cmd == 69) estado = 0;
    if (cmd == 22) estado = 1;
    if (cmd == 12) estado = 2;
    if (cmd == 8) {config.kp = config.kp + .1;}
    if (cmd == 66) {config.kp = config.kp - .1;}
    if (cmd == 28) {config.kd = config.kd + .1;}
    if (cmd == 82) {config.kd = config.kd - .1;}

  }

  //  APAGADO FORZADO
  if (estado == 0) {
    motorStopAlll();
    return;
  }

  // -------- MODOS --------
  if (estado == 1) {
   
    motores(5, 5);
  }
  if (estado == 2) {
    sensorsRead();
    err = getErr();
    PID(err, config);
  }
}
