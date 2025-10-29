int led1 = 13;
int led2 = 12;
int botao1 = 2;
int botao2 = 4;
int botao3 = 7;
int estdLed1 = 1;
int estdLed2 = 1;
int estdBotao1 = 0;
int estdBotao2 = 0;
int estdBotao3 = 0;
int anterior1 = 0;
int anterior2 = 0;
int anterior3 = 0;

void setup() {
pinMode (led1, OUTPUT);
pinMode (led2, OUTPUT);
pinMode (botao1, INPUT);
pinMode (botao2, INPUT);
pinMode (botao3, INPUT);
}

void loop() {
estdBotao1 = digitalRead(botao1);
estdBotao2 = digitalRead(botao2);
estdBotao3 = digitalRead(botao3);
if(estdBotao1 == HIGH && anterior1 == LOW){
  estdLed1 =! estdLed1;
  
}
if(estdBotao2 == HIGH && anterior2 == LOW){
  estdLed2 =! estdLed2;
  
}
if(estdBotao3 == HIGH){
  estdLed1 = HIGH;
  estdLed2 = HIGH;
}
digitalWrite (led1, estdLed1);
anterior1 = estdBotao1;
digitalWrite (led2, estdLed2);
anterior2 = estdBotao2;
delay(50);
}
