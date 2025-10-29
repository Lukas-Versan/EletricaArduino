int led = 13;
int botao = 2;
int estadoLed = 0;
int estadoBotao = 0;
int anterior = 0;
void setup() {
pinMode (led, OUTPUT);
pinMode (botao, INPUT);
}

void loop() {
estadoBotao = digitalRead(botao);
if(estadoBotao == HIGH && anterior == LOW){
  estadoLed =! estadoLed;
  
}
digitalWrite (led, estadoLed);
anterior = estadoBotao;
delay(50);
}
