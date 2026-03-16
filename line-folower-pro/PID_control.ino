/*
long int sumap, suma, poslast, position;

//////////////// pid/////////////////////
float KP =3;           //constante proporcional 4-3.8-3.8
float KD = 1.85;           //constante derivativa 6-6.5-7
float KI = 0.01;           //constante integral 0.05-0.1
int vel = 100;          //VELOCIDAD MÁXIMA DEL ROBOT MÁXIMA 255
int veladelante = 100;  //VELOCIDAD DEL FRENO DIRECCIÓN ADELANTE
int velatras = 155;     //VELOCIDAD DEL FRENO DIRECCIÓN ATRÁS
int veltest = 1650;     //VELOCIDAD DE TEST DE LA TURBINA
////////////////////////////////////////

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
int setpoint = 10;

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
  int diferencial = (proporcional * KP) + (derivativo * KD) + (integral * KI);
  if (diferencial > vel) diferencial = vel;
  else if (diferencial < -vel) diferencial = -vel;
  (diferencial < 0) ? motores(vel + diferencial, vel) : motores(vel , vel- diferencial);
}
*/

