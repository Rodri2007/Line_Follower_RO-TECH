int pwmA = 5, pwmB = 6;
int inA1 = 3, inA2 = 2;
int inB1 = 4, inB2 = 7;

int motorBegin() {
  for (int i = 3; i <= 11; i++) {
    pinMode(i, OUTPUT);
  }
}
void motores(int izq, int der){//0 hasta 255    0 hasta -255
  ////////////////motor LEFT "IZQUIERDO" ////////////////////////
  if(izq>=0){
    digitalWrite(inA1,HIGH);
    digitalWrite(inA2,LOW);
  }
  else{
    digitalWrite(inA1,LOW);
    digitalWrite(inA2,HIGH);
    izq=izq*(-1);
  }
  analogWrite(pwmA,izq);
  
  ////////////////motor RIGHT "DERECHO" ////////////////////////
  if(der>=0){
    digitalWrite(inB1,HIGH);
    digitalWrite(inB2,LOW);
  }
  else{
    digitalWrite(inB1,LOW);
    digitalWrite(inB2,HIGH);
    der=der*(-1);
  }
  analogWrite(pwmB,der);

}


int motorStopAlll(){
    analogWrite(pwmA,0);
  digitalWrite(inA1, 0);
    digitalWrite(inA2, 0);

  analogWrite(pwmB,0);
    digitalWrite(inB1, 0);
    digitalWrite(inB2, 0);
}
