
long int sumap, suma, poslast, position;
// ---- control de velocidad por error ----
int vel_base = 130;
int vel_max = 170;

float acelera = 5;
int desacelera = 20;

int error_recta = 55;
int error_curva = 65;
//////////////// pid/////////////////////
float KP = 3.2;         //constante proporcional
float KD = 2;         //constante derivativa
float KI = 0;        //constante integral
int vel;                //VELOCIDAD MÁXIMA DEL ROBOT MÁXIMA 255
int veladelante = 100;  //VELOCIDAD DEL FRENO DIRECCIÓN ADELANTE
int velatras = 200;     //VELOCIDAD DEL FRENO DIRECCIÓN ATRÁS
int veltest = 1650;     //VELOCIDAD DE TEST DE LA TURBINA
////////////////////////////////////////
//giro contrario
int error_giro_extremo = 275;  // ajústalo según tu pista
int vel_giro = 245;             // velocidad baja para girar
/// datos para la integral
int error1 = 0;
int error2 = 0;
int error3 = 0;
int error4 = 0;
int error5 = 0;
int error6 = 0;
/////////////////////////

///////////variable PID///////////////
int proporcional = 0;
int integral = 0;
int derivativo = 0;
int diferencial = 0;
int last_prop;
int setpoint = 0;


void PID(int pos) {

  proporcional = pos - setpoint;
  derivativo = proporcional - last_prop;

  integral = error1 + error2 + error3 + error4 + error5 + error6;
  last_prop = proporcional;

  error6 = error5;
  error5 = error4;
  error4 = error3;
  error3 = error2;
  error2 = error1;
  error1 = proporcional;

  int errorAbs = abs(proporcional);

  // ---------- GIRO EXTREMO ----------
  if (errorAbs > error_giro_extremo) {

    // reset integral para evitar latigazo
    error1 = error2 = error3 = error4 = error5 = error6 = 0;

    if (proporcional > 0)
      motores(vel_giro, -vel_giro);  // derecha
    else
      motores(-vel_giro, vel_giro);  // izquierda

    return;  // salir COMPLETAMENTE del PID
  }

  // ---------- VELOCIDAD DINÁMICA ----------
  if (errorAbs < error_recta) {
    vel += acelera;  // acelera rectas
  } else if (errorAbs > error_curva) {
    vel -= desacelera;  // desacelera curvas
  }

  vel = constrain(vel, vel_base, vel_max);

  // ---------- PID NORMAL ----------
  diferencial = (proporcional * KP) + (derivativo * KD) + (integral * KI);

  diferencial = constrain(diferencial, -vel, vel);

  if (diferencial < 0)
    motores(vel + diferencial, vel);
  else
    motores(vel, vel - diferencial);
}
