#include <IRremote.h>
#include <EEPROM.h>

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


// Esto fue vibecodeado jaja lol

// Dirección de memoria inicial donde se guardará la estructura
const int EEPROM_ADDR = 0; 

// 1. Función para guardar los valores actuales
void guardarConfiguracion() {
  EEPROM.put(EEPROM_ADDR, config);
  Serial.println(">>> Configuración guardada en EEPROM.");
}

// 2. Función para cargar los valores al iniciar
void cargarConfiguracion() {
  Config temporal;
  EEPROM.get(EEPROM_ADDR, temporal);

  // Verificación básica: Si la EEPROM está vacía (nan), 
  // cargamos valores por defecto para evitar que el robot falle.
  if (isnan(temporal.kp) || temporal.kp <= 0) {
    Serial.println("EEPROM vacía. Usando valores iniciales...");
    // Los valores que ya definiste en setup se quedan igual
  } else {
    config = temporal;
    Serial.println("Configuración recuperada de EEPROM:");
    Serial.print("P: "); Serial.print(config.kp);
    Serial.print(" | D: "); Serial.println(config.kd);
    Serial.print(" | VEL: "); Serial.println(config.vel_base);
  }
}


void setup() {
  TCCR0B = (TCCR0B & 0b11111000) | 0x02;  // calibrar puertos 5 y 6 a 900 hz

  delay(4000);
  IrReceiver.begin(IR_PIN);
  Serial.begin(9600);
  sensorBegin();
  motorBegin();

  config.kp = 3.2;
  config.kd = 2;
  config.ki = 1;
  config.vel_base = 80;
  config.vel_max = 120;
  cargarConfiguracion();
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
    if (cmd == 9) {
      config.vel_base = config.vel_base + 5; 
      config.vel_max = config.vel_max + 5;}
    if (cmd == 7) {config.vel_base = config.vel_base - 5; config.vel_max = config.vel_max - 5;}
    if (cmd == 64) {guardarConfiguracion();} 

    config.vel_max = constrain(config.vel_max, 0, 255);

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
