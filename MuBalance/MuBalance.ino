#include "capteur.h"
#include "moteur.h"
#include <SimpleKalmanFilter.h>

#define SAMPLE_TIME 1000

float P = 0;
float I = 0;
float D = 0;
float kp = 0.4;
float ki = 2.5;
float kd = 3;
float angle = 0;
float angle_ant = 0;
float max_angle = 55;
float alphaf = 0.2;
float dt;
int anti_windup = 100;
float target = -8.775; // Target angle (graus)

SimpleKalmanFilter simpleKalmanFilter(1, 1, 0.015);

unsigned long lastTick;

Readings readings;
Angles angles;

// Variáveis da comunicação serial
char serialBuffer[20];
byte serialIndex = 0;


// Lê os comandos sem bloquear o controle
void lerSerial() {
  while (Serial.available() > 0) {
    char caractere = Serial.read();

    if (caractere == '\n' || caractere == '\r') {
      if (serialIndex > 0) {
        serialBuffer[serialIndex] = '\0';

        // Aceita comandos com letras maiúsculas ou minúsculas
        serialBuffer[0] = tolower(serialBuffer[0]);
        serialBuffer[1] = tolower(serialBuffer[1]);

        if (serialBuffer[0] == 'k' && serialBuffer[1] == 'p') {
          kp = atof(serialBuffer + 2);

          Serial.print("Novo kp: ");
          Serial.println(kp, 4);
        }
        else if (serialBuffer[0] == 'k' && serialBuffer[1] == 'i') {
          ki = atof(serialBuffer + 2);

          Serial.print("Novo ki: ");
          Serial.println(ki, 4);
        }
        else if (serialBuffer[0] == 'k' && serialBuffer[1] == 'd') {
          kd = atof(serialBuffer + 2);

          Serial.print("Novo kd: ");
          Serial.println(kd, 4);
        }
        else if (serialBuffer[0] == 't') {
          target = atof(serialBuffer + 4);

          Serial.print("Novo target: ");
          Serial.println(target, 2);
        }
        else {
          Serial.println("Comando invalido");
        }

        serialIndex = 0;
      }
    }
    else {
      if (serialIndex < sizeof(serialBuffer) - 1) {
        serialBuffer[serialIndex] = caractere;
        serialIndex++;
      }
    }
  }
}


void setup() {
  Serial.begin(115200);
  moteurSetup();
  capteurSetup();
  lastTick = micros();
}


void loop() {

  // for(int i = 0; i < 255; i++) {
  //   controleMoteur(2, -i);
  //   Serial.println();
  //   delay(300);
  // }

  while (micros() - lastTick < SAMPLE_TIME);    // Soft timer
  dt = micros() - lastTick;
  lastTick = micros();

  readings = getReadings();
  angles = calculateAngles(readings);

  angle_ant = angle;
  //  angle = angle_ant + (alphaf * ((angles.z - target) - angle_ant));
  angle = simpleKalmanFilter.updateEstimate(angles.z - target);

  P = angle*abs(angle);
  I += angle * dt;
  I = constrain(I, -anti_windup, anti_windup);
  D = readings.gz;
  // D = angle - angle_ant;

  float vitesse = P * kp + I * ki + D * kd;

  if (angle < max_angle && angle > -max_angle) {
    controleMoteur(1, vitesse);
    controleMoteur(2, vitesse);
  }
  else {
    controleMoteur(1, 0);
    controleMoteur(2, 0);
  }

  // Verifica se chegou algum comando
  lerSerial();

  // Serial.print(" | Angulo Z: ");
  // Serial.print(angles.z, 2);

  // Serial.print(" graus");

  // Serial.print(" | Angulo: ");
  // Serial.print(angle);

  // Serial.println(" graus");

  // Serial.print(" | I: ");
  // Serial.print(I);

  // Serial.print(" | D: ");
  // Serial.println(D);
}