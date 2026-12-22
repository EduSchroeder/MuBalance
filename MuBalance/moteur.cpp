#include "moteur.h"

// moteur 1 = droit   (en face de la protoboard)
// moteur 2 = gauche  (en face de la protoboard)

void moteurSetup() {
  
   pinMode (IN1_M1, OUTPUT); 
   pinMode (IN2_M1, OUTPUT);
   pinMode (IN1_M2, OUTPUT); 
   pinMode (IN2_M2, OUTPUT);

   analogWrite(IN1_M1, 0);
   analogWrite(IN2_M1, 0);
   analogWrite(IN1_M2, 0);
   analogWrite(IN2_M2, 0);
   
}

void controleMoteur(int moteur, int vitesse) {

    if(vitesse < -255){ vitesse = -255; }
    if(vitesse >  255){ vitesse =  255; }
    
    // Serial.print("Moteur");
    // Serial.print(moteur);
    // Serial.print(": ");
    // Serial.print(vitesse);
    // Serial.print(" ");

    if(vitesse < 0) {
      vitesse = -vitesse;
      if(moteur == 1) {
        int pwm_M1 = (255 - zm1_s2) * vitesse / 255 + zm1_s2;
        analogWrite(IN1_M1, 0);
        analogWrite(IN2_M1, pwm_M1);
      }
      if(moteur == 2) {
        int pwm_M2 = (255 - zm2_s2) * vitesse / 255 + zm2_s2;
        analogWrite(IN1_M2, 0);
        analogWrite(IN2_M2, pwm_M2);
      }
    }else if (vitesse > 0)  {
      if(moteur == 1) {
        int pwm_M1 = (255 - zm1_s1) * vitesse / 255 + zm1_s1;
        analogWrite(IN2_M1, 0);
        analogWrite(IN1_M1, pwm_M1);
      }
      if(moteur == 2) {
        int pwm_M2 = (255 - zm2_s1) * vitesse / 255 + zm2_s1;
        analogWrite(IN2_M2, 0);
        analogWrite(IN1_M2, pwm_M2);
      }
    }else {
      if(moteur == 1) {
        analogWrite(IN1_M1, 1);
        analogWrite(IN2_M1, 1);
      }
      if(moteur == 2) {
        analogWrite(IN1_M2, 1);
        analogWrite(IN2_M2, 1);
      }
    }
   
}