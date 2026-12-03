// ============================================================
//  ROBÔ SEGUIDOR DE LINHA 2WD + LCD + INOVAÇÕES
//  Base: exemplo "Arduino Uno 2WD seguidor de linha em um mundo 3D" (Velxio)
//
//  LIGAÇÕES (as do exemplo foram mantidas)
//  L293D motor ESQUERDO : EN1 D5 (PWM) | IN1 D4 | IN2 D7
//  L293D motor DIREITO  : EN2 D6 (PWM) | IN3 D8 | IN4 D12
//  Sensores de linha    : ESQ D9 | MEIO D10 | DIR D11  (LOW = na fita preta)
//
//  COMPONENTES NOVOS (adicionar no circuito)
//  LCD 16x2 I2C         : SDA A4 | SCL A5 | VCC 5V | GND
//  LED vermelho         : A0 (+ resistor 220 ohm até o GND)
//  Buzzer               : A1 (outro pino no GND)
//  HC-SR04 (opcional)   : TRIG D2 | ECHO D13 | VCC 5V | GND
//
//  Biblioteca: LiquidCrystal I2C (Frank de Brabander)
// ============================================================

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const int EN_L = 5, IN1 = 4, IN2 = 7;
const int EN_R = 6, IN3 = 8, IN4 = 12;
const int LINE_L = 9, LINE_C = 10, LINE_R = 11;
const int LED = A0, BUZZER = A1;
const int TRIG = 2, ECHO = 13;

const int CRUISE = 60;              // velocidade de cruzeiro (0-255)
const int EASE = 15, TURN = 20;     // quanto a roda de dentro reduz
const int SEARCH = 30;              // velocidade na busca da linha
const int DIST_PARAR = 15;          // cm: para se tiver obstáculo mais perto

LiquidCrystal_I2C lcd(0x27, 16, 2);

int lastTurn = -1;                  // -1 esquerda, +1 direita
String estado = "", estadoAnterior = "";
int curvas = 0, perdas = 0;
long distancia = 999;
unsigned long inicio, lastLCD = 0, lastSonar = 0, lastPrint = 0;

// ---------- Motores (igual ao exemplo) ----------
void side(int en, int a, int b, int speed) {   // speed -255..255
  digitalWrite(a, speed >= 0 ? HIGH : LOW);
  digitalWrite(b, speed >= 0 ? LOW : HIGH);
  analogWrite(en, min(abs(speed), 255));
}
void drive(int left, int right) {
  side(EN_L, IN1, IN2, left);
  side(EN_R, IN3, IN4, right);
}

// ---------- Sensor ultrassônico ----------
long medirDistancia() {
  digitalWrite(TRIG, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long dur = pulseIn(ECHO, HIGH, 20000);
  if (dur == 0) return 999;          // nada à frente (ou sensor ausente)
  return dur / 58;
}

void setup() {
  Serial.begin(115200);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(LINE_L, INPUT); pinMode(LINE_C, INPUT); pinMode(LINE_R, INPUT);
  pinMode(LED, OUTPUT); pinMode(BUZZER, OUTPUT);
  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT);
  drive(0, 0);

  // Abertura no LCD com contagem regressiva
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0); lcd.print("  Robo Uninter  ");
  for (int i = 3; i >= 1; i--) {
    lcd.setCursor(0, 1); lcd.print("  Largada em "); lcd.print(i); lcd.print("  ");
    tone(BUZZER, 1000, 100);
    delay(600);
  }
  lcd.setCursor(0, 1); lcd.print("    VAMOS!!     ");
  tone(BUZZER, 1800, 300);
  delay(400);
  lcd.clear();

  Serial.println("Robo pronto!");
  inicio = millis();
}

void loop() {
  bool L = digitalRead(LINE_L) == LOW;
  bool C = digitalRead(LINE_C) == LOW;
  bool R = digitalRead(LINE_R) == LOW;

  // Lê o ultrassônico a cada 100 ms
  if (millis() - lastSonar >= 100) {
    lastSonar = millis();
    distancia = medirDistancia();
  }

  if (distancia < DIST_PARAR) {
    // INOVAÇÃO 1: obstáculo à frente -> para e avisa
    drive(0, 0);
    estado = "OBSTACULO!";
  } else if (C && !L && !R) {
    drive(CRUISE, CRUISE);                         estado = "Na linha";
  } else if (L && C) {
    drive(CRUISE - EASE, CRUISE); lastTurn = -1;   estado = "Ajuste ESQ";
  } else if (R && C) {
    drive(CRUISE, CRUISE - EASE); lastTurn = +1;   estado = "Ajuste DIR";
  } else if (L) {
    drive(CRUISE - TURN, CRUISE); lastTurn = -1;   estado = "Curva ESQ";
  } else if (R) {
    drive(CRUISE, CRUISE - TURN); lastTurn = +1;   estado = "Curva DIR";
  } else if (lastTurn < 0) {
    drive(0, SEARCH);                              estado = "Procurando<-";
  } else {
    drive(SEARCH, 0);                              estado = "Procurando->";
  }

  // INOVAÇÃO 2: LED e buzzer de alerta
  bool perdido   = estado.startsWith("Procurando");
  bool obstaculo = estado == "OBSTACULO!";
  digitalWrite(LED, (perdido || obstaculo) ? HIGH : LOW);

  if (estado != estadoAnterior) {
    if (estado.startsWith("Curva")) curvas++;
    if (perdido)   { perdas++; tone(BUZZER, 600, 80); }
    if (obstaculo) tone(BUZZER, 2000, 400);
    estadoAnterior = estado;
  }

  // Atualiza o LCD a cada 400 ms
  if (millis() - lastLCD >= 400) {
    lastLCD = millis();
    atualizarLCD(L, C, R);
  }

  if (millis() - lastPrint >= 500) {
    lastPrint = millis();
    Serial.print("linha "); Serial.print(L); Serial.print(C); Serial.print(R);
    Serial.print(" | "); Serial.print(estado);
    Serial.print(" | dist "); Serial.print(distancia); Serial.println(" cm");
  }
}

void atualizarLCD(bool L, bool C, bool R) {
  // Linha 1: o que o robô está fazendo + sensores ao vivo (ex.: "Na linha    010")
  lcd.setCursor(0, 0);
  lcd.print(estado);
  lcd.print("             ");
  lcd.setCursor(13, 0);
  lcd.print(L); lcd.print(C); lcd.print(R);

  // Linha 2: tempo de prova, nº de curvas e de vezes que perdeu a linha
  unsigned long s = (millis() - inicio) / 1000;
  lcd.setCursor(0, 1);
  lcd.print(s / 60); lcd.print(":");
  if (s % 60 < 10) lcd.print("0");
  lcd.print(s % 60);
  lcd.print(" C:"); lcd.print(curvas);
  lcd.print(" P:"); lcd.print(perdas);
  lcd.print("      ");
}
