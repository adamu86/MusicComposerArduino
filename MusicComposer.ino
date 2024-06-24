/**@file Project_Code.ino */
#include <Adafruit_LEDBackpack.h>
#include <Adafruit_LiquidCrystal.h>
#include <avr/wdt.h>

Adafruit_7segment led = Adafruit_7segment();
Adafruit_LiquidCrystal lcd(0);

#define C3 130 ///<  Frequency of C3 note
#define D3 146 ///<  Frequency of D3 note
#define E3 164 ///<  Frequency of E3 note
#define F3 174 ///<  Frequency of F3 note
#define G3 196 ///<  Frequency of G3 note
#define A3 220 ///<  Frequency of A3 note
#define B3 246 ///<  Frequency of B note 
#define C4 261 ///<  Frequency of C4 note
#define D4 293 ///<  Frequency of D4 note
#define E4 329 ///<  Frequency of E4 note
#define F4 349 ///<  Frequency of F4 note
#define G4 392 ///<  Frequency of G4 note
#define A4 440 ///<  Frequency of A4 note
#define B4 493 ///<  Frequency of B4 note
#define C5 523 ///<  Frequency of C5 note

String notesNames[] = {"C3", "D3", "E3","F3", "G3", "A3","B3", "C4", "D4", "E4", "F4", "G4", "A4", "B4", "C5"}; ///< Array of notes names
int notes[] = {130, 146, 164, 174, 196, 220, 246, 261, 293, 329, 349, 392, 440, 493, 523}; ///< Array of notes frequencies

int notesCount = 15; ///< Number of declared notes
int currentMelody = 0; ///< Chosen melody

int melody[4][20]; ///< Array storing melody notes
int melodySize[4] = {1, 1, 1, 1}; ///< Array storing melody sizes

int durations[4][40]; ///< Array for notes durations
int durationsSize[4] = {1, 1, 1, 1}; ///< Array storing sizes of durations

int button1 = 0; ///< Declaration of first button
int button2 = 0; ///< Declaration of second button
int button3 = 0; ///< Declaration of third button
int button4 = 0; ///< Declaration of fourth button
int button5 = 0; ///< Declaration of fifth button

int iterator = 0; ///< Selection of note frequency
int duration = 100; ///< Selection of note duration
int pauseDuration = 100; ///< Selection of pause between notes
int noteDuration; ///< Duration of current note

/** 
* @details Set diodes and LCD, disable WATCHDOG; call method start() and menu()
*/
void setup() {
  wdt_disable();
  Serial.begin(9600);
  led.begin(112);
  lcd.begin(16, 2);
  pinMode(8, OUTPUT);
  pinMode(13, OUTPUT);
  pinMode(12, OUTPUT);
  pinMode(11, OUTPUT);
  pinMode(10, OUTPUT);
  HeIsAPirate();
  start();
  menu();
}

/** 
* @details Main control
*/
void loop(){
  
  buttonState();
  iterator = 0;
  duration = 100;
  pauseDuration = 100;

  if (button1 == HIGH) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Note: ");
    lcd.setCursor(7, 0);
    lcd.print(notesNames[0]);
    lcd.setCursor(0, 1);
    lcd.print("Duration: ");
    delay(20);

    while (true) {
      buttonState();
      delay(20);
      lcd.setCursor(12, 0);
      lcd.print("N:");
      lcd.setCursor(14, 0);
      lcd.print(melodySize[currentMelody] - 1);

      if (button2 == HIGH) {
        ++iterator;
        if (iterator == notesCount) {
          iterator = 0;
        }
        lcd.setCursor(7, 0);
        lcd.print("   ");
        lcd.setCursor(7, 0);
        lcd.print(notesNames[iterator]);
        delay(20);
      } else if (button1 == HIGH) {
        --iterator;
        if (iterator < 0) {
          iterator = notesCount- 1;
        }
        lcd.setCursor(7, 0);
        lcd.print("   ");
        lcd.setCursor(7, 0);
        lcd.print(notesNames[iterator]);
        delay(20);
      } else if (button4 == HIGH) {
        if (melodySize[currentMelody] == 1) {
          Serial.println("No notes to delete");
        } else {
          Serial.print("Deleted note: ");
          Serial.println(melodySize[currentMelody] - 1);
          melodySize[currentMelody]--;

          if (melodySize[currentMelody == 9]) {
            lcd.setCursor(15, 0);
            lcd.print(" ");
          }
        }
        delay(50);
      } else if (button3 == HIGH) {
        durations[currentMelody][durationsSize[currentMelody]] = duration;
        ++durationsSize[currentMelody];
        melody[currentMelody][melodySize[currentMelody]] = notes[iterator];
        Serial.print(melodySize[currentMelody]);
        Serial.print(" ");
        Serial.print("Note: ");
        Serial.println(notesNames[iterator]);
        ++melodySize[currentMelody];
        lcd.setCursor(10, 1);
        lcd.print(duration);
        lcd.print("ms");

        while (true) {
          buttonState();

          if (button2 == HIGH) {
            duration += 100;
            if (duration > 1000) {
              duration = 100;
            }
            lcd.setCursor(10, 1);
            lcd.print("      ");
            lcd.setCursor(10, 1);
            lcd.print(duration);
            lcd.print("ms");
            delay(20);
          } else if (button1 == HIGH) {
            duration -= 100;
            if (duration < 100) {
              duration = 1000;
            }
            lcd.setCursor(10, 1);
            lcd.print("      ");
            lcd.setCursor(10, 1);
            lcd.print(duration);
            lcd.print("ms");
            delay(20);
          } else if (button3 == HIGH) {
            Serial.print("Duration: ");
            Serial.println(duration);
            lcd.setCursor(0, 1);
            lcd.print("Pause:          ");
            lcd.setCursor(7, 1);
            lcd.print(pauseDuration);
            lcd.print("ms");
            delay(20);

            while (true) {
              buttonState();
              if (button2 == HIGH) {
                pauseDuration += 100;
                if (pauseDuration > 1000) {
                  pauseDuration = 100;
                }
                lcd.setCursor(7, 1);
                lcd.print("      ");
                lcd.setCursor(7, 1);
                lcd.print(pauseDuration);
                lcd.print("ms");
                delay(20);
              } else if (button1 == HIGH) {
                pauseDuration -= 100;
                if (pauseDuration < 100) {
                  pauseDuration = 1000;
                }
                lcd.setCursor(7, 1);
                lcd.print("      ");
                lcd.setCursor(7, 1);
                lcd.print(pauseDuration);
                lcd.print("ms");
                delay(20);
              } else if (button3 == HIGH) {
                delay(20);
                Serial.print("Pause: ");
                Serial.println(pauseDuration);
                durations[currentMelody][durationsSize[currentMelody]] = pauseDuration;
                ++durationsSize[currentMelody];
                lcd.setCursor(10, 1);
                lcd.print("      ");
                lcd.setCursor(0, 1);
                lcd.print("Duration: ");
                delay(20);
                break;
              }
            }
            break;
          } else if (button5 == HIGH) {
            lcd.setCursor(10, 1);
            lcd.print("      ");
            melodySize[currentMelody]--;
            break;
          }
        }
      } else if (button5 == HIGH) {
        menu();
        buttonState();
        break;
      }
    }
  }

  if (button2 == HIGH){
    if (melodySize[currentMelody] != 1) {
      play();
      delay(150);
      menu();
    } else {
      lcd.clear();
      lcd.print("Compose melody");
      lcd.setCursor(0, 1);
      lcd.print("first!");
      delay(1200);
      menu();
    }
  } else if (button3 == HIGH) {
    if (currentMelody == 0) {
      currentMelody = 3;
    } else {
      currentMelody--;
    }
    lcd.setCursor(15, 0);
    lcd.print(currentMelody + 1);
    delay(100);
  }
  else if (button4 == HIGH) {
    if (currentMelody == 3) {
      currentMelody = 0;
    } else {
      currentMelody++;
    }
    lcd.setCursor(15, 0);
    lcd.print(currentMelody + 1);
    delay(100);
  }
}

/** 
* @details Show the inscription "Music Composer" at startup
*/
void start() {
  lcd.clear();
  lcd.setCursor(1, 0);
  lcd.print("Music Composer");
  delay(1200);
  lcd.clear();
}

/** 
* @details Play melody
*/
void play() {
  lcd.clear();
  lcd.setCursor(2, 0);
  lcd.print("Playing Song");
  for (int i = 1; i <= melodySize[currentMelody]; i++) {
    noteDuration = durations[currentMelody][i * 2 - 1];
    tone(8, melody[currentMelody][i], noteDuration);
    if (i % 2 == 0) {
      digitalWrite(13, HIGH);
    } else {
      digitalWrite(12, HIGH);
    }
    delay(durations[currentMelody][i * 2]);
    digitalWrite(13, LOW);
    digitalWrite(12, LOW);
    noTone(8);
  }
  lcd.clear();
}

/** 
* @details Show menu at LCD
*/
void menu() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("1. Compose");
  lcd.setCursor(13, 0);
  lcd.print("M:");
  lcd.setCursor(15, 0);
  lcd.print(currentMelody + 1);
  lcd.setCursor(0, 1);
  lcd.print("2. Play");
}

/** 
* @details Read buttons state
*/
void buttonState() {
  button1 = digitalRead(7);
  button2 = digitalRead(6);
  button3 = digitalRead(5);
  button4 = digitalRead(4);
  button5 = digitalRead(3);
}

/** 
* @details Declare melody example
*/
void HeIsAPirate() {
  melody[3][1] = A3;
  durations[3][1] = 250;
  durations[3][2] = 500;
  melody[3][2] = C4;
  durations[3][3] = 250;
  durations[3][4] = 500;
  melody[3][3] = D4;
  durations[3][5] = 500;
  durations[3][6] = 500;
  melody[3][4] = D4;
  durations[3][7] = 500;
  durations[3][8] = 500;
  melody[3][5] = D4;
  durations[3][9] = 250;
  durations[3][10] = 500;
  melody[3][6] = E4;
  durations[3][10] = 250;
  durations[3][11] = 500;
  melody[3][7] = F4;
  durations[3][12] = 500;
  durations[3][13] = 500;
  melody[3][8] = F4;
  durations[3][14] = 500;
  durations[3][15] = 500;
  melody[3][9] = F4;
  durations[3][16] = 250;
  durations[3][17] = 500;
  melody[3][10] = F4;
  durations[3][18] = 250;
  durations[3][19] = 500;
  melody[3][11] = G4;
  durations[3][20] = 250;
  durations[3][21] = 500;
  melody[3][12] = E4;
  durations[3][22] = 500;
  durations[3][23] = 500;
  melody[3][13] = E4;
  durations[3][24] = 500;
  durations[3][25] = 500;
  melody[3][14] = D4;
  durations[3][26] = 250;
  durations[3][27] = 500;
  melody[3][15] = C4;
  durations[3][28] = 250;
  durations[3][29] = 500;
  melody[3][16] = C4;
  durations[3][30] = 250;
  durations[3][31] = 500;
  melody[3][17] = D4;
  durations[3][32] = 500;
  durations[3][33] = 500;
  melody[3][18] = D4;
  durations[3][34] = 500;
  durations[3][35] = 500;

  melodySize[3] = 19;
  durationsSize[3] = 37;
}
