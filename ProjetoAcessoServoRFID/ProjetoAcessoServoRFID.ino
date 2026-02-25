#include <SPI.h>          // Biblioteca responsável pela comunicação SPI
#include <MFRC522.h>      // Biblioteca do módulo RFID RC522
#include <Servo.h>

// ----------------------
// Declaração dos pinos
// ----------------------

int ledVermelho = 2;      // LED vermelho ligado ao pino 2
int ledVerde = 3;         // LED verde ligado ao pino 3
int servo1 = 5;
int ssPin = 10;           // Pino SDA (SS) do RFID ligado ao pino 10
int rstPin = 9;           // Pino RST do RFID ligado ao pino 9

Servo servo;
// Cria o objeto RFID passando os pinos SS e RST
MFRC522 mfrc522(ssPin, rstPin);

void setup()
{
  Serial.begin(9600);     // Inicia comunicação serial a 9600 bps
  SPI.begin();            // Inicia o barramento SPI
  mfrc522.PCD_Init();     // Inicializa o módulo RFID

  pinMode(ledVermelho, OUTPUT);   // Define LED vermelho como saída
  pinMode(ledVerde, OUTPUT);      // Define LED verde como saída

  servo.attach(servo1);
  servo.write(0);

  digitalWrite(ledVermelho, LOW); // LED vermelho começa apagado
  digitalWrite(ledVerde, HIGH);   // LED verde começa aceso (estado inicial)

  Serial.println("=================================");
  Serial.println("Aproxime o seu cartao do leitor");
  Serial.println("=================================");
}

void loop()
{
  servo.write(0);
  // Verifica se existe um novo cartão presente
  if (!mfrc522.PICC_IsNewCardPresent())
  {
    return;   // Se não houver cartão, sai da função loop
  }

  // Tenta ler o cartão
  if (!mfrc522.PICC_ReadCardSerial())
  {
    return;   // Se falhar na leitura, sai do loop
  }

  Serial.print("UID da tag :");

  String conteudo = "";   // String para armazenar o UID lido

  // Percorre todos os bytes do UID
  for (byte i = 0; i < mfrc522.uid.size; i++)
  {
    // Imprime zero à esquerda se o valor for menor que 16 (0x10)
    Serial.print(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " ");

    // Mostra o byte em formato hexadecimal
    Serial.print(mfrc522.uid.uidByte[i], HEX);

    // Monta a string completa para comparação posterior
    conteudo.concat(String(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " "));
    conteudo.concat(String(mfrc522.uid.uidByte[i], HEX));
  }

  Serial.println();          // Pula linha
  conteudo.toUpperCase();    // Converte para maiúsculo (padronização)

  Serial.println("---------------------------------");

  // Verifica se o UID é igual ao primeiro cartão autorizado
  if (conteudo.substring(1) == "06 1E 49 54")
  {
    Serial.println("Ola TDS-12!");
    Serial.println("Acesso autorizado!");
    servo.write(180);
    digitalWrite(ledVermelho, HIGH);  // Liga LED vermelho
    digitalWrite(ledVerde, LOW);      // Apaga LED verde

    delay(3000);                     // Mantém estado por 3 segundos
    servo.write(0);
    digitalWrite(ledVermelho, LOW);  // Desliga LED vermelho
    digitalWrite(ledVerde, HIGH);    // Liga LED verde novamente
  }

  // Verifica se o UID é igual ao segundo cartão autorizado
  else if (conteudo.substring(1) == "09 34 3D E8")
  {
    Serial.println("Ola TDS-12!");
    Serial.println("Acesso autorizado!");
    servo.write(180);
    digitalWrite(ledVermelho, HIGH);
    digitalWrite(ledVerde, LOW);

    delay(3000);
    servo.write(0);
    digitalWrite(ledVermelho, LOW);
    digitalWrite(ledVerde, HIGH);
  }

  else if (conteudo.substring(1) == "3B 8B 47 D5")
  {
    Serial.println("Ola TDS-12!");
    Serial.println("Acesso autorizado!");
    servo.write(180);
    digitalWrite(ledVermelho, HIGH);
    digitalWrite(ledVerde, LOW);

    delay(3000);
    servo.write(0);
    digitalWrite(ledVermelho, LOW);
    digitalWrite(ledVerde, HIGH);
  }
  // Caso o cartão não esteja autorizado
  else
  {
    Serial.println("Sem acesso!");
  }

  Serial.println("---------------------------------");
}


