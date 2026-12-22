#include <Arduino.h>

const int IN1_M1 = 4; 
const int IN2_M1 = 5;
const int IN1_M2 = 7; 
const int IN2_M2 = 6;

// zone morte de chaque moteur
const int zm1_s1 = 55; 
const int zm1_s2 = 37;
const int zm2_s1 = 45; 
const int zm2_s2 = 30;
// const int zm1_s1 = 44; 
// const int zm1_s2 = 36;
// const int zm2_s1 = 35; 
// const int zm2_s2 = 27;

// moteur 1 = droit   (en face de la protoboard)
// moteur 2 = gauche  (en face de la protoboard)

void moteurSetup();

void controleMoteur(int moteur, int vitesse);