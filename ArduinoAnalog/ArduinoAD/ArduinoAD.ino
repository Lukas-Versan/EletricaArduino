int ValPot = 0;
int led = 7;

void setup() {
Serial.begin(9600);
pinMode(led, OUTPUT);

}

void loop() {
ValPot = analogRead(A0);
Serial.println(ValPot);
digitalWrite(led, HIGH);
delay(ValPot);
digitalWrite(led, LOW);
delay(ValPot);

}
