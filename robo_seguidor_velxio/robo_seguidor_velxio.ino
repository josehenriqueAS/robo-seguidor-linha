// =====================================================================
//  ROBÔ SEGUIDOR DE LINHA - versão para o Velxio
//  Tradução fiel do diagrama feito no Visuino (trabalho_final.visuino):
//  mesmas portas AND/NOT, mesmos valores dos motores e mesmos textos no LCD.
//  (O Velxio não tem as bibliotecas OpenWire/Mitov do Visuino.)
//
//  LIGAÇÕES
//  Sensores de linha : ESQ D9 | MEIO D10 | DIR D11  (LOW = sobre a fita preta)
//  Motor ESQUERDO    : Forward D4 | Reverse D7 | Speed D5 (PWM)
//  Motor DIREITO     : Forward D8 | Reverse D12 | Speed D6 (PWM)
//  LCD 16x2 I2C      : SDA A4 | SCL A5 | VCC 5V | GND
//
//  Biblioteca: LiquidCrystal I2C (Frank de Brabander)
// =====================================================================

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);   // endereço 39 (0x27), igual ao Visuino

// ---------- Pinos ----------
const int S_ESQ = 9, S_MEIO = 10, S_DIR = 11;
const int E_FWD = 4, E_REV = 7, E_SPD = 5;    // Motors[0] - esquerdo
const int D_FWD = 8, D_REV = 12, D_SPD = 6;   // Motors[1] - direito

// ---------- Set Values (escala do Visuino: 0.5 parado, >0.5 frente) ----------
// AnalogValue1 = motor esquerdo | AnalogValue2 = motor direito
const float RETO_E = 0.60, RETO_D = 0.60;   // Set Value1 (And1)
const float ESQ_E  = 0.52, ESQ_D  = 0.62;   // Set Value2 (And2) - curva fechada
const float DIR_E  = 0.62, DIR_D  = 0.52;   // Set Value3 (And3) - curva fechada

bool and1Ant = false, and2Ant = false, and3Ant = false;

// Igual ao "Dual DC Motor Driver 3 Pin Bridge (L298N)" do Visuino:
// 0.5 = parado, 0.5→1.0 = frente (0 a 100%), 0.5→0.0 = ré (0 a 100%)
void motor(int fwd, int rev, int spd, float valor) {
  float v = (valor - 0.5) * 2.0;           // -1.0 ... +1.0
  digitalWrite(fwd, v > 0 ? HIGH : LOW);
  digitalWrite(rev, v < 0 ? HIGH : LOW);
  analogWrite(spd, (int)(abs(v) * 255));
}

void motores(float esq, float dir) {
  motor(E_FWD, E_REV, E_SPD, esq);         // AnalogValue1 -> Motors[0]
  motor(D_FWD, D_REV, D_SPD, dir);         // AnalogValue2 -> Motors[1]
}

void textoLinha2(const char *t) {          // TextValue1 -> TextField2 (Row 1)
  lcd.setCursor(0, 1);
  lcd.print("                ");
  lcd.setCursor(0, 1);
  lcd.print(t);
}

void setup() {
  pinMode(S_ESQ, INPUT); pinMode(S_MEIO, INPUT); pinMode(S_DIR, INPUT);
  pinMode(E_FWD, OUTPUT); pinMode(E_REV, OUTPUT); pinMode(E_SPD, OUTPUT);
  pinMode(D_FWD, OUTPUT); pinMode(D_REV, OUTPUT); pinMode(D_SPD, OUTPUT);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Robo do grupo");      // TextField1 (Row 0)
  textoLinha2("Largada!");         // valor inicial do TextValue1

  motores(0.60, 0.60);             // valor inicial dos AnalogValues
}

void loop() {
  bool d9  = digitalRead(S_ESQ);
  bool d10 = digitalRead(S_MEIO);
  bool d11 = digitalRead(S_DIR);

  // Portas lógicas (mesmas ligações do Visuino)
  bool inv1 = !d9, inv2 = !d10, inv3 = !d11;
  bool and1 = d9   && inv2 && d11;   // reto:     só o MEIO na fita
  bool and2 = inv1 && d11;           // esquerda: ESQ na fita e DIR fora (meio tanto faz)
  bool and3 = d9   && inv3;          // direita:  DIR na fita e ESQ fora (meio tanto faz)

  // Cada AND dispara o seu Set Value quando LIGA (borda de subida),
  // igual ao Clock no Visuino. Se nenhuma liga, o último valor continua.
  if (and1 && !and1Ant) { motores(RETO_E, RETO_D); textoLinha2("Reto, na Linha"); }
  if (and2 && !and2Ant) { motores(ESQ_E,  ESQ_D);  textoLinha2("<< Curva ESQ"); }
  if (and3 && !and3Ant) { motores(DIR_E,  DIR_D);  textoLinha2("Curva DIR>>"); }

  and1Ant = and1; and2Ant = and2; and3Ant = and3;
}
