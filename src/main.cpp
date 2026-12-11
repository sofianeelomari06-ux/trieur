#include <Arduino.h>
#include "rgb_lcd.h"

rgb_lcd lcd;

// Boutons (actifs à l'état bas)
const int BP0 = 0;    // bleu  -> sens 1
const int BP1 = 2;    // rouge -> sens 2
const int BP2 = 12;   // vert

// Potentiomètre
const int POT = 33;

// Hacheur DRV8838
const int ON  = 25;   // /SLEEP
const int SGN = 26;   // PHASE
const int PWM = 27;   // ENABLE

// PWM
const int FREQ_PWM   = 25000;   // 25 kHz
const int RESOLUTION = 11;      // 11 bits -> 0 à 2047

void setup() {
  // Hacheur désactivé pendant l'initialisation
  pinMode(ON, OUTPUT);
  digitalWrite(ON, LOW);
  pinMode(SGN, OUTPUT);
  digitalWrite(SGN, LOW);

  Serial.begin(115200);
  Serial.printf("Initialisation du programme...\n");

  // Écran LCD
  Wire1.setPins(15, 5);
  lcd.begin(16, 2, LCD_5x8DOTS, Wire1);
  lcd.setRGB(0, 255, 0);
  lcd.printf("Commande moteur");

  // Boutons
  pinMode(BP0, INPUT_PULLUP);
  pinMode(BP1, INPUT_PULLUP);
  pinMode(BP2, INPUT_PULLUP);

  // Potentiomètre
  analogReadResolution(12);

  // PWM 25 kHz, 11 bits, sur GPIO27 (syntaxe core ESP32 v3)
  ledcAttach(PWM, FREQ_PWM, RESOLUTION);
  ledcWrite(PWM, 0);

  // Activation du hacheur
  digitalWrite(ON, HIGH);
  delay(1000);
  lcd.clear();
}

void loop() {
  int etat0 = digitalRead(BP0);   // 0 = appuyé
  int etat1 = digitalRead(BP1);

  // Rapport cyclique réglé par le potentiomètre : 0..4095 -> 0..2047
  int valeurPot = analogRead(POT);
  int rapport = valeurPot / 2;

  const char* sens;

  if (etat0 == 0 && etat1 == 1) {          // bouton bleu seul
    digitalWrite(SGN, LOW);
    ledcWrite(PWM, rapport);
    sens = "Sens 1";
  }
  else if (etat1 == 0 && etat0 == 1) {     // bouton rouge seul
    digitalWrite(SGN, HIGH);
    ledcWrite(PWM, rapport);
    sens = "Sens 2";
  }
  else {                                   // aucun ou les deux : arrêt
    ledcWrite(PWM, 0);
    sens = "Arret ";
  }

  // Rapport cyclique en pourcentage
  int pourcent = rapport * 100 / 2048;

  // Affichage terminal
  Serial.printf("%s | PWM = %4d / 2048 (%3d %%)\n", sens, rapport, pourcent);

  // Affichage LCD
  lcd.setCursor(0, 0);
  lcd.printf("%s         ", sens);
  lcd.setCursor(0, 1);
  lcd.printf("PWM:%4d %3d%%  ", rapport, pourcent);

  delay(100);
}

