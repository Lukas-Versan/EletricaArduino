int led1 = 7;
int led2 = 11;
int ldr = A0;
int ldrValor = 0;

void setup() {
Serial.begin(9600);
pinMode(7, OUTPUT);
pinMode(11, OUTPUT);

}

void loop() {
ldrValor = analogRead(ldr);
Serial.println(ldrValor);
if(ldrValor > 800){
  digitalWrite(led1, HIGH);
  digitalWrite(led2, LOW);
}
else if(ldrValor < 200){
  digitalWrite(led1, LOW);
  digitalWrite(led2, HIGH);
}
else{
  digitalWrite(led1, LOW);
  digitalWrite(led2, LOW);
}
delay(100);

}
