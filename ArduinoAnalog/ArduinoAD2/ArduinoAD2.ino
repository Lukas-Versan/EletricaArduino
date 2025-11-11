int ValPot = 0;
float tensao = 0;

void setup() {
Serial.begin(9600);


}

void loop() {
ValPot = analogRead(A0);
tensao = ValPot * 0.00488758553;

Serial.println(tensao, 3);
delay(100);

}
