#include <Arduino.h>

const int PIN_AD8232 = A0;   
const int PIN_BUZZER = 12;
const int PIN_LED_GREEN = 9;    
const int PIN_LED_RED = 8;    
const int PIN_LED_WHITE = 10;    

int thresh = 600;       
unsigned long last_bip = 0;   
int break_time = 300;   


bool erreur_active = false;
bool mesure_demarree = false;

void setup() {
  Serial.begin(115200);
  
  pinMode(PIN_AD8232, INPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_LED_GREEN, OUTPUT);
  pinMode(PIN_LED_RED, OUTPUT);
  pinMode(PIN_LED_WHITE, OUTPUT);
  
  digitalWrite(PIN_LED_WHITE, HIGH);
  digitalWrite(PIN_LED_RED, LOW);
  digitalWrite(PIN_LED_GREEN, LOW);
  
  delay(1000); 
}

void loop() {
  int valeur = analogRead(PIN_AD8232);
  unsigned long temps_actuel = millis();

  // === GESTION DES ERREURS (Valeur = 0) ===
  if (valeur == 0) {
    if (!erreur_active) {
      erreur_active = true;
      digitalWrite(PIN_LED_RED, HIGH);   
      digitalWrite(PIN_LED_GREEN, LOW);  
      digitalWrite(PIN_LED_WHITE, LOW);  
      
      tone(PIN_BUZZER, 150); 
    }
  } 
  else {
    if (erreur_active) {
      noTone(PIN_BUZZER);
      erreur_active = false;
      digitalWrite(PIN_LED_RED, LOW);
    }

    if (!mesure_demarree) {
      mesure_demarree = true;
      analogWrite(PIN_LED_WHITE, 512); 
    }
    
    // // === DÉTECTION DU PIC QRS (Buzzer) ===
    if (valeur > thresh && (temps_actuel - last_bip) > break_time) {
      tone(PIN_BUZZER, 1000, 50); // Bip aigu (1000 Hz) court de 50ms
      digitalWrite(PIN_LED_GREEN, HIGH);
      last_bip = temps_actuel;
    }
    else{
      digitalWrite(PIN_LED_GREEN, LOW);
    }
  }

  // === ENVOI DES DONNÉES AU PC ===
  Serial.print(temps_actuel);
  Serial.print(",");
  Serial.println(valeur);
  
  delay(4); 
}