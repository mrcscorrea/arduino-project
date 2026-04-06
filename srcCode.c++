#include <Servo.h>
#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 5, 7, 8, 2);

Servo cancela;

int trig = 9;
int echo = 10;
int ledVerde = 3;
int ledVermelho = 4;
int servoPin = 6;

long duracao;
float distancia;

bool processoAtivo = false;

void setup() {
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);

  pinMode(ledVerde, OUTPUT);
  pinMode(ledVermelho, OUTPUT);

  cancela.attach(servoPin);
  cancela.write(0);

  lcd.begin(16, 2);
  lcd.print("Estacionamento");

  Serial.begin(9600);

  delay(2000);
  lcd.clear();

  digitalWrite(ledVermelho, HIGH);
  digitalWrite(ledVerde, LOW);
}

void loop() {

  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  duracao = pulseIn(echo, HIGH);
  distancia = duracao * 0.034 / 2;

  Serial.println(distancia);

  if (distancia < 20 && processoAtivo == false) {

    processoAtivo = true;

    digitalWrite(ledVerde, HIGH);
    digitalWrite(ledVermelho, LOW);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Bem-vindo(a)!");
    lcd.setCursor(0, 1);
    lcd.print("Ao shopping");

    for (int i = 0; i <= 90; i++) {
      cancela.write(i);
      delay(10);
    }

    delay(8000);
    
    for (int i = 90; i >= 0; i--) {
      cancela.write(i);
      delay(10);
    }

    digitalWrite(ledVerde, LOW);
    digitalWrite(ledVermelho, HIGH);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("VAGA LIVRE");
    lcd.setCursor(0, 1);
    lcd.print("P/ PAGAMENTO");
  }

  if (distancia > 30 && processoAtivo == true) {
    processoAtivo = false;
  }

  delay(200);
}