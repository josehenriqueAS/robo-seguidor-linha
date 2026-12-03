# Robô seguidor de linha com Visuino + Velxio (Arduino)

Robô 2WD que segue uma fita preta usando três sensores de linha e mostra num LCD 16x2 o que está fazendo. Foi o trabalho final de Arquitetura de Computadores 2 (FURB), programado em blocos no **Visuino** e simulado num mundo 3D no **Velxio.dev**.

[![Assista ao vídeo do robô](https://img.youtube.com/vi/ZuLgKWGUvrw/hqdefault.jpg)](https://youtu.be/ZuLgKWGUvrw)

*Clique na imagem para assistir ao vídeo.*

📝 **Blog com o passo a passo:** [robo-seguidor-furb.blogspot.com](https://robo-seguidor-furb.blogspot.com/2026/11/robo-seguidor-de-linha-com-visuino.html)
🎥 **Vídeo:** [youtu.be/ZuLgKWGUvrw](https://youtu.be/ZuLgKWGUvrw)
🕹️ **Simulação no Velxio:** [projeto com circuito e mundo 3D](https://velxio.dev/vilbertyasmin351/robo-seguidor-de-linha-visuino-lcd-flip-flop/)

## Como funciona

- Três sensores (esquerdo, meio, direito) e portas lógicas AND/NOT decidem se o robô segue reto, vira à esquerda ou à direita, ou procura a linha.
- O LCD mostra a ação atual: começa com "Largada!" e depois exibe mensagens como "Reto, na Linha" e "Curva DIR>>".
- **Inovação: busca com memória.** Um flip-flop SR guarda o último lado para onde o robô virou. Quando todos os sensores saem da linha, ele gira devagar para esse lado até reencontrá-la, o que acrescenta lógica sequencial às portas usadas em aula.

## Resultados

| Pista | Tempo por volta |
|---|---|
| Oval | 41,9 s |
| Oito, com cruzamento | 67,1 s (incluindo uma recuperação de busca após sair da linha numa curva) |

## Código neste repositório

| Pasta | O que é |
|---|---|
| `robo_seguidor_velxio/` | Tradução em C++ do diagrama do Visuino (mesmas portas lógicas, valores de motor e textos no LCD), para rodar no Velxio |
| `robo_seguidor_linha/` | Versão estendida com sensor ultrassônico HC-SR04 (para diante de obstáculos), LED e buzzer de alerta e um painel no LCD com tempo de prova, número de curvas e vezes que perdeu a linha |

**Para rodar:** abra o `.ino` na Arduino IDE ou no Velxio, instale a biblioteca **LiquidCrystal I2C** (Frank de Brabander) e use a placa Arduino Uno.

## Hardware

Arduino Uno, ponte H L293D, dois motores DC, sensores de linha DFRobot SEN0017 e LCD 16x2 I2C (endereço 0x27).

| Componente | Pinos |
|---|---|
| Motor esquerdo | EN D5 (PWM), IN1 D4, IN2 D7 |
| Motor direito | EN D6 (PWM), IN3 D8, IN4 D12 |
| Sensores de linha | Esquerdo D9, Meio D10, Direito D11 (LOW = sobre a fita) |
| LCD I2C | SDA A4, SCL A5 |

## Equipe

Trabalho em grupo: José Henrique Almeida da Silva, Yasmin Vilbert Brancher, Stephanie Otilia da Costa e Gabriella Maurea Bento.
