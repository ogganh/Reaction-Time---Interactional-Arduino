#include <LiquidCrystal.h>


const int ANIMATION_DELAY = 300;
const int buttonPin = 9;
const int ledPin = 10;
const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
int highScore = 0;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);



void showStartScreen() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Testa din-------");
  lcd.setCursor(0, 1);
  lcd.print("----reaktionstid");
}

void setup() {
  lcd.begin(16, 2);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);
  pinMode(buttonPin, INPUT_PULLUP);
  Serial.begin(9600);
  Serial.setTimeout(50);

  showStartScreen();
  Serial.println("Redo - skriv 'go' och tryck Enter");
}

void loop() {
  if (Serial.available() > 0) {
    String msg = Serial.readStringUntil('\n');
    msg.trim();

    if (msg == "go") {

      unsigned long waitStart = millis();
      unsigned long waitDuration = (unsigned long)random(3, 10) * 1000UL;

      Serial.print("Vantar (ms): ");
      Serial.println(waitDuration);

      while (millis() - waitStart < waitDuration) {
        for (int i = 0; i < 16; i++) {
          if (millis() - waitStart >= waitDuration) {
            break;
          }
          lcd.clear();
          lcd.setCursor(i, 0);
          lcd.print(".");
          delay(ANIMATION_DELAY);
        }

        for (int i = 15; i >= 0; i--) {
          if (millis() - waitStart >= waitDuration) {
            break;
          }
          lcd.clear();
          lcd.setCursor(i, 1);
          lcd.print(".");
          delay(ANIMATION_DELAY);
        }
      }
    }
      digitalWrite(ledPin, HIGH);
      unsigned long timeBegin = millis();
      Serial.println("Lysdiod tänd - tryck på knappen!");
      lcd.clear();
      lcd.setCursor(3,0);
      lcd.print("Tryck nu!!!");
      lcd.setCursor(0,0);


      while (true) {
        if (digitalRead(buttonPin) == LOW) {
          unsigned long reactionTime = millis() - timeBegin;
          digitalWrite(ledPin, LOW);

          Serial.print("Tid: ");
          Serial.print(reactionTime);
          Serial.println(" ms");

          lcd.clear();
          if(reactionTime < highScore || highScore == 0){
            highScore = reactionTime;
            lcd.setCursor(2, 0);
            lcd.print("Nytt rekord!:");
            lcd.setCursor(5, 1);
            lcd.print(highScore);
            lcd.print("ms");
            delay(5000);
          }
        
          else {
            lcd.setCursor(4, 0);
            lcd.print("Din tid: ");
            lcd.setCursor(4, 1);
            lcd.print(reactionTime);
            lcd.print(" ms");
            delay(4000);

            lcd.clear();
            lcd.setCursor(2, 0);
            lcd.print("Top tid idag:");
            lcd.setCursor(5, 1);
            lcd.print(highScore);
            lcd.print("ms");
            delay(3000);
          };
          
          showStartScreen();
          break;
        }
      }
    }
  }
