# Robô seguidor de linha (Arduino)

Robô 2WD que segue uma fita preta usando três sensores de linha, com um display LCD 16x2 que mostra em tempo real o que ele está fazendo. Trabalho final de Arquitetura de Computadores 2 (FURB), simulado no [Velxio](https://velxio.dev) e modelado no Visuino.

## Versões

| Pasta | O que é |
|---|---|
| `robo_seguidor_velxio/` | Tradução em C++ do diagrama feito no Visuino (portas lógicas AND/NOT, mesmos valores de motor e mesmos textos no LCD), para rodar no Velxio |
| `robo_seguidor_linha/` | Versão estendida com inovações próprias |

## Inovações da versão estendida

- **Sensor ultrassônico HC-SR04:** o robô para e avisa quando há um obstáculo a menos de 15 cm.
- **LED e buzzer de alerta** quando ele perde a linha ou encontra um obstáculo.
- **Painel no LCD:** linha 1 mostra o estado (na linha, curva, procurando) e a leitura dos três sensores; linha 2 mostra o tempo de prova, o número de curvas e quantas vezes ele perdeu a linha.
- **Busca da linha:** quando perde a fita, gira para o lado da última curva até reencontrá-la.
- Contagem regressiva de abertura no LCD.

## Hardware e ligações

| Componente | Pinos |
|---|---|
| Ponte H L293D (motor esquerdo) | EN1 D5 (PWM), IN1 D4, IN2 D7 |
| Ponte H L293D (motor direito) | EN2 D6 (PWM), IN3 D8, IN4 D12 |
| Sensores de linha | Esquerdo D9, Meio D10, Direito D11 (LOW = sobre a fita) |
| LCD 16x2 I2C | SDA A4, SCL A5 |
| LED / Buzzer | A0 / A1 |
| HC-SR04 (opcional) | TRIG D2, ECHO D13 |

## Como rodar

1. Abra o `.ino` desejado na Arduino IDE ou cole no Velxio.
2. Instale a biblioteca **LiquidCrystal I2C** (Frank de Brabander).
3. Placa: Arduino Uno.

## Tecnologias

Arduino (C++), Velxio, Visuino.
