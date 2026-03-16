/*

int sl0 = 3, sl1 = 4, sl2 = 2, sl3 = 5;
int low = 6;

int inPin = A0;


void sensorBegin() {
  // put your setup code here, to run once:
  for (int i = 2; i <= 6; i++) {
    pinMode(i, OUTPUT);
  }
  
  pinMode(inPin, INPUT);
  digitalWrite(low, 1);
}

int print_sensors() {
  // put your main code here, to run repeatedly:
  int val[15];
  digitalWrite(sl0, 0);digitalWrite(sl1, 0);digitalWrite(sl2, 0);digitalWrite(sl3, 0); val[0] = analogRead(inPin);Serial.print(val[0]);Serial.print("  ");//sensor 0
  digitalWrite(sl0, 1);digitalWrite(sl1, 0);digitalWrite(sl2, 0);digitalWrite(sl3, 0); val[1] = analogRead(inPin);Serial.print(val[1]);Serial.print("  ");//sensor 1
  digitalWrite(sl0, 0);digitalWrite(sl1, 1);digitalWrite(sl2, 0);digitalWrite(sl3, 0); val[2] = analogRead(inPin);Serial.print(val[2]);Serial.print("  ");//sensor 2
  digitalWrite(sl0, 1);digitalWrite(sl1, 1);digitalWrite(sl2, 0);digitalWrite(sl3, 0); val[3] = analogRead(inPin);Serial.print(val[3]);Serial.print("  ");//sensor 3
  digitalWrite(sl0, 0);digitalWrite(sl1, 0);digitalWrite(sl2, 1);digitalWrite(sl3, 0); val[4] = analogRead(inPin);Serial.print(val[4]);Serial.print("  ");//sensor 4
  digitalWrite(sl0, 1);digitalWrite(sl1, 0);digitalWrite(sl2, 1);digitalWrite(sl3, 0); val[5] = analogRead(inPin);Serial.print(val[5]);Serial.print("  ");//sensor 5
  digitalWrite(sl0, 0);digitalWrite(sl1, 1);digitalWrite(sl2, 1);digitalWrite(sl3, 0); val[6] = analogRead(inPin);Serial.print(val[6]);Serial.print("  ");//sensor 6
  digitalWrite(sl0, 1);digitalWrite(sl1, 1);digitalWrite(sl2, 1);digitalWrite(sl3, 0); val[7] = analogRead(inPin);Serial.print(val[7]);Serial.print("  ");//sensor 7
  digitalWrite(sl0, 0);digitalWrite(sl1, 0);digitalWrite(sl2, 0);digitalWrite(sl3, 1); val[8] = analogRead(inPin);Serial.print(val[8]);Serial.print("  ");//sensor 8
  digitalWrite(sl0, 1);digitalWrite(sl1, 0);digitalWrite(sl2, 0);digitalWrite(sl3, 1); val[9] = analogRead(inPin);Serial.print(val[9]);Serial.print("  ");//sensor 9
  digitalWrite(sl0, 0);digitalWrite(sl1, 1);digitalWrite(sl2, 0);digitalWrite(sl3, 1); val[10] = analogRead(inPin);Serial.print(val[10]);Serial.print("  ");//sensor 10
  digitalWrite(sl0, 1);digitalWrite(sl1, 1);digitalWrite(sl2, 0);digitalWrite(sl3, 1); val[11] = analogRead(inPin);Serial.print(val[11]);Serial.print("  ");//sensor 11
  digitalWrite(sl0, 0);digitalWrite(sl1, 0);digitalWrite(sl2,1);digitalWrite(sl3, 1);  val[12] = analogRead(inPin);Serial.print(val[12]);Serial.print("  ");//sensor 12
  digitalWrite(sl0, 1);digitalWrite(sl1, 0);digitalWrite(sl2, 1);digitalWrite(sl3, 1); val[13] = analogRead(inPin);Serial.print(val[13]);Serial.print("  ");//sensor 13
  digitalWrite(sl0, 0);digitalWrite(sl1, 1);digitalWrite(sl2, 1);digitalWrite(sl3, 1); val[14] = analogRead(inPin);Serial.print(val[14]);Serial.print("  ");//sensor 14
  digitalWrite(sl0, 1);digitalWrite(sl1, 1);digitalWrite(sl2, 1);digitalWrite(sl3, 1); val[15] = analogRead(inPin);Serial.println(val[15]);//sensor 15
  
}

float getSensor(int sensor){
 int val[15];
switch(sensor){
  case 0: digitalWrite(sl0, 0);digitalWrite(sl1, 0);digitalWrite(sl2, 0);digitalWrite(sl3, 0); val[0] = analogRead(inPin); return val[0];break;
  case 1: digitalWrite(sl0, 1);digitalWrite(sl1, 0);digitalWrite(sl2, 0);digitalWrite(sl3, 0); val[1] = analogRead(inPin); return val[1];break;
  case 2: digitalWrite(sl0, 0);digitalWrite(sl1, 1);digitalWrite(sl2, 0);digitalWrite(sl3, 0); val[2] = analogRead(inPin); return val[2];break;
  case 3: digitalWrite(sl0, 1);digitalWrite(sl1, 1);digitalWrite(sl2, 0);digitalWrite(sl3, 0); val[3] = analogRead(inPin); return val[3];break;
  case 4: digitalWrite(sl0, 0);digitalWrite(sl1, 0);digitalWrite(sl2, 1);digitalWrite(sl3, 0); val[4] = analogRead(inPin); return val[4];break;
  case 5: digitalWrite(sl0, 1);digitalWrite(sl1, 0);digitalW   rite(sl2, 1);digitalWrite(sl3, 0); val[5] = analogRead(inPin); return val[5];break;
  case 6: digitalWrite(sl0, 0);digitalWrite(sl1, 1);digitalWrite(sl2, 1);digitalWrite(sl3, 0); val[6] = analogRead(inPin); return val[6];break;
  case 7: digitalWrite(sl0, 1);digitalWrite(sl1, 1);digitalWrite(sl2, 1);digitalWrite(sl3, 0); val[7] = analogRead(inPin); return val[7];break;
  case 8: digitalWrite(sl0, 0);digitalWrite(sl1, 0);digitalWrite(sl2, 0);digitalWrite(sl3, 1); val[8] = analogRead(inPin); return val[8];break;
  case 9: digitalWrite(sl0, 1);digitalWrite(sl1, 0);digitalWrite(sl2, 0);digitalWrite(sl3, 1); val[9] = analogRead(inPin); return val[9];break;
  case 10: digitalWrite(sl0, 0);digitalWrite(sl1, 1);digitalWrite(sl2, 0);digitalWrite(sl3, 1); val[10] = analogRead(inPin);return val[10];break;
  case 11: digitalWrite(sl0, 1);digitalWrite(sl1, 1);digitalWrite(sl2, 0);digitalWrite(sl3, 1); val[11] = analogRead(inPin);return val[11];break;
  case 12: digitalWrite(sl0, 0);digitalWrite(sl1, 0);digitalWrite(sl2,1);digitalWrite(sl3, 1);  val[12] = analogRead(inPin);return val[12];break;
  case 13: digitalWrite(sl0, 1);digitalWrite(sl1, 0);digitalWrite(sl2, 1);digitalWrite(sl3, 1); val[13] = analogRead(inPin);return val[13];break;
  case 14: digitalWrite(sl0, 0);digitalWrite(sl1, 1);digitalWrite(sl2, 1);digitalWrite(sl3, 1); val[14] = analogRead(inPin);return val[14];break;
  case 15: digitalWrite(sl0, 1);digitalWrite(sl1, 1);digitalWrite(sl2, 1);digitalWrite(sl3, 1); val[15] = analogRead(inPin);return val[15];break;
}
 }

float getErr(){
 float err;
err=getSensor(0)*-8+getSensor(1)*-7+getSensor(2)*-6+getSensor(3)*-5+getSensor(4)*-4+getSensor(5)*-3+getSensor(6)*-2+getSensor(7)*-1+getSensor(8)*1+getSensor(9)*2+getSensor(10)*3+getSensor(11)*4+getSensor(12)*5+getSensor(13)*6+getSensor(14)*7+getSensor(15)*8;
return err;
}
*/

