# MuBalance · A vaca equilibrista

[English](README.md) · [Notas técnicas em inglês](technical.md) · [Código Arduino](MuBalance/MuBalance.ino)

Os professores da opção de Sistemas Mecatrônicos e Robótica propuseram um desafio de controle. A ideia era construir um robô que se equilibrasse sozinho sobre duas rodas. A nossa solução ganhou chifres, orelhas e o nome MuBalance.

Como manter uma vaca em pé sobre duas rodas? Repare nas rodas quando o corpo começa a tombar. Elas avançam na direção da queda para trazer o ponto de apoio de volta para baixo do centro de massa. A MuBalance é um **pêndulo invertido** em miniatura que usa um Arduino MKR Zero e um MPU6050.

| Soltura na bancada | Equilíbrio no chão |
| :---: | :---: |
| ![A vaca é solta na bancada e começa a se equilibrar](assets/bench.gif) | ![A vaca se desloca pelo chão sobre duas rodas](assets/floor.gif) |

O teste no chão mostra que manter o equilíbrio e ficar parado são dois problemas de controle diferentes. A vaca percorre vários diâmetros de roda enquanto se mantém em pé. O firmware controla a **inclinação**. Ele não mede a posição das rodas nem tenta voltar ao ponto de partida.

## Por dentro da vaca

| Vista de frente | Lado da protoboard |
| :---: | :---: |
| ![Contorno transparente da vaca com chifres, olhos e duas rodas](assets/front.jpg) | ![Sensor, placa e drivers montados na vertical](assets/electronics.jpg) |

As orelhas e os chifres fazem parte do contorno transparente. Os olhos ficam bem em cima da bateria. Do outro lado, uma única protoboard vertical reúne a eletrônica de medição, controle e acionamento.

[Ampliar o detalhe da eletrônica](assets/board.jpg)

| Posição | Componente | Função |
| --- | --- | --- |
| Topo da protoboard | IMU MPU6050 | Envia aceleração e velocidade angular por I²C no endereço `0x68` |
| Centro | Arduino MKR Zero | Lê o sensor, calcula a correção e atualiza as quatro saídas |
| Base da protoboard | Dois drivers de motor | Acionam os motores de acordo com o sentido e o PWM |
| Eixo das rodas | Motores, rodas e suportes da Pololu | Deslocam o ponto de apoio para a frente ou para trás |
| Atrás dos olhos | Bateria 1S | Alimenta o robô e pode ser recarregada pelo circuito integrado à placa Arduino |

A marcação MKR ZERO aparece na foto ampliada. O código define os pinos dos dois drivers, mas não identifica o modelo deles.

## Como lidar com o ruído da IMU

Na bancada, um dos desafios foi distinguir uma queda real das oscilações na leitura da IMU. Se o controle reagir a cada variação do sinal, as rodas podem corrigir um movimento que a vaca nem chegou a fazer. Suavizar demais a leitura também tem um custo. Quando a vaca começa a cair, qualquer atraso reduz o tempo disponível para reagir.

O código trata os dois sinais por caminhos diferentes. O filtro de Kalman suaviza o erro de inclinação calculado pelo acelerômetro. Já o giroscópio fornece a velocidade angular diretamente ao controlador. Assim, o programa consegue reagir à rotação sem precisar estimar a velocidade pela diferença entre duas leituras ruidosas de ângulo.

## Como a vaca corrige a inclinação

1. **Estimar a inclinação.** [A rotina do sensor](MuBalance/capteur.cpp) calcula o ângulo a partir dos três eixos do acelerômetro. O programa subtrai a referência de **−8,775°** e suaviza o erro com um filtro de Kalman escalar.
2. **Reagir ao movimento.** [O controlador](MuBalance/MuBalance.ino) combina o quadrado do erro com sinal, uma integral limitada e a velocidade angular do eixo Z do giroscópio. A leitura do giroscópio entra diretamente no controle, fora do filtro.
3. **Acionar as rodas.** Os dois motores recebem o mesmo pedido de correção. [A rotina de acionamento](MuBalance/moteur.cpp) adapta esse valor a cada roda e sentido. Quando o módulo do erro filtrado atinge **55°**, o controlador pede comando zero enquanto o erro permanecer nessa faixa ou acima dela.

O termo proporcional torna esse controlador do tipo PID não linear. Com erro de 2°, sua contribuição é de 1,6 unidade de comando. Com 4°, ela sobe para 6,4. Ao dobrar o erro, essa parcela da correção quadruplica.

## Por que as rodas recebem valores diferentes de PWM?

Um comando pequeno pode ser insuficiente para colocar o motor em movimento. A MuBalance usa quatro valores de compensação da zona morta, um para cada combinação de roda e sentido. A referência para direita e esquerda é a **vista de frente para a protoboard**.

| Roda | Pino e compensação (+) | Pino e compensação (−) | PWM a +20 | PWM a −20 |
| --- | --- | --- | ---: | ---: |
| M1 · direita | D4 / 55 | D5 / 37 | 70 | 54 |
| M2 · esquerda | D7 / 45 | D6 / 30 | 61 | 47 |

![PWM com sinal de cada motor perto do zero](assets/pwm-pt.png)

O gráfico mostra a diferença entre os valores escritos nos dois pinos de cada motor. No comando zero, o programa escreve 1 em ambos. O [teste em C++](tests/check.cpp) verifica a rotina original com 601 comandos inteiros de −300 a +300. Para medir a velocidade real das rodas ou o tempo de estabilização seria preciso instrumentar o robô.

## Como abrir e ajustar

Abra [MuBalance.ino](MuBalance/MuBalance.ino) na IDE do Arduino com os demais arquivos da mesma pasta. Instale o pacote Arduino SAMD Boards e a biblioteca SimpleKalmanFilter. Selecione Arduino MKR Zero e use a biblioteca Wire incluída no pacote. Confira a polaridade dos motores e a orientação do sensor com as rodas suspensas antes do teste livre.

No monitor serial, selecione **115200 baud** e termine cada comando com uma quebra de linha. Envie `kp0.4`, `ki2.5`, `kd3` ou `tgt=-8.775` em linhas separadas. Os ajustes valem até reiniciar a placa.

**Um detalhe de sintonia.** A integral usa microssegundos. Um erro de apenas 1° durante 1 ms já leva o acumulador de zero ao limite. As [notas técnicas](technical.md) detalham as equações, a temporização e como reproduzir o teste.
