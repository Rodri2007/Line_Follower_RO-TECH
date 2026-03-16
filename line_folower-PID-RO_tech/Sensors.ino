/*int Sens[8];
int A[8] = { A0, A1, A2, A3, A4, A5, A6, A7 };


int sensorBegin() {
  for (int i = 0; i < 8; i++) {
    pinMode(A[i], INPUT);
  }
}

float sensRead(int i) {
  Sens[i] = analogRead(A[i]);
  return Sens[i];
}



int printSensors() {
  for (int i = 0; i < 8; i++) {
    Sens[i] = analogRead(A[i]);
    Serial.print(Sens[i]);
    if (i < 7) Serial.print(" -- ");
  }
  Serial.println(" ");
}



float err_val() {
  long numerador = 0;
  long denominador = 0;

  int peso[8] = {-350, -250, -150, -50, 50, 150, 250, 350};

  for (int i = 0; i < 8; i++) {
    int v = analogRead(A[i]);

    // línea negra
    int intensidad = 1023 - v;
    if (intensidad < 0) intensidad = 0;

    numerador   += (long)intensidad * peso[i];
    denominador += intensidad;
  }

  if (denominador == 0) return 0;

  return (float)numerador / denominador;
}
*/
//int sl0 = 3, sl1 = 4, sl2 = 2, sl3 = 5;
// Pines del multiplexor
#define SL0 A1
#define SL1 A2
#define SL2 A3
#define SL3 A4
#define IN_PIN A0

#define IN_PIN A0


int sensorVal[16];    // Lectura analógica actual
int umbral[16];       // Umbral por sensor
int linea = 1;        // 1 = blanca, 0 = negra
int last = 750;    // Última posición válida
void sensorBegin() {
  pinMode(SL0, OUTPUT);
  pinMode(SL1, OUTPUT);
  pinMode(SL2, OUTPUT);
  pinMode(SL3, OUTPUT);

  digitalWrite(SL0, LOW);
  digitalWrite(SL1, LOW);
  digitalWrite(SL2, LOW);
  digitalWrite(SL3, LOW);
}
void sensorsRead() {
  for (int i = 0; i < 16; i++) {
    digitalWrite(SL0, i & 0x01);
    digitalWrite(SL1, i & 0x02);
    digitalWrite(SL2, i & 0x04);
    digitalWrite(SL3, i & 0x08);

    sensorVal[i] = analogRead(IN_PIN);
  }
}
void printSensors() {
  for (int i = 0; i < 16; i++) {
    Serial.print(sensorVal[i]);
    Serial.print('\t');
  }
  Serial.println();
}
int getErr() {
  long numerador = 0;
  long denominador = 0;

  for (int i = 0; i < 16; i++) {

    int v = sensorVal[i];

    int intensidad;
    if (linea == 1) {          // línea blanca
      intensidad = v - umbral[i];
    } else {                   // línea negra
      intensidad = umbral[i] - v;
    }

    if (intensidad < 0) intensidad = 0;

    int peso = i * 100;        // 0 → 1500

    numerador   += (long)intensidad * peso;
    denominador += intensidad;
  }

  if (denominador == 0) {
    return last - 750;      // línea perdida
  }

  int pos = numerador / denominador;
  last = pos;

  return pos - 750;            // error PID
}
