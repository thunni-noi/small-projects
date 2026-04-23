#include <Servo.h>
#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 10
#define RST_PIN 9
MFRC522 rfid(SS_PIN, RST_PIN);

Servo myServo;

int servoPin = 2;
int buzzerPin = 3;
byte validUID1[] = {0x93, 0x09, 0x76, 0x1A};
byte validUID2[] = {0x91,0xF7, 0x2F, 0x1D};

// 0 = idle, 1 = card1 correct waiting for card 2
int curState = 0;
unsigned long stepTimestamp = 0;
const unsigned long STEP_TIMEOUT = 5000;

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();
  rfid.PCD_DumpVersionToSerial();

  pinMode(buzzerPin, OUTPUT);

  myServo.attach(servoPin);
  myServo.write(0);
  Serial.print("Ready to read!");
  // buzzer
  tone(buzzerPin, 250, 76);
  delay(100);

}

void loop(){
    if (curState == 1 && millis() - stepTimestamp > STEP_TIMEOUT) {
      Serial.println("Second level authorization failed, resetting...");
      tone(buzzerPin, 200, 400);
      curState = 0;
    }
  
    if (! rfid.PICC_IsNewCardPresent())return;

    if (! rfid.PICC_ReadCardSerial())return;

    byte readUID[4];
    for (byte i = 0; i < 4; i++) {
      readUID[i] = rfid.uid.uidByte[i];
      Serial.print(readUID[i]);
      Serial.print(" - ");
    }
    Serial.println();

    // idle
    if (curState == 0){
      if(checkUID(readUID, validUID1)){
        Serial.println("Card 1 authorized, waiting for card 2...");
        tone(buzzerPin, 100, 200);
        curState = 1;
        stepTimestamp = millis();
      } else {
        Serial.println("Wrong card!");
        playDenied();
      }
    } else if (curState == 1){
      if(checkUID(readUID, validUID2)){
        Serial.println("Card 2 authorized, unlocking...");
        curState = 0;
        unlock();
      } else {
        Serial.println("Wrong second card! Resetting");
        playDenied();
        curState = 0;
      }
    }
   

    rfid.PICC_HaltA();
    rfid.PCD_StopCrypto1();
  }

  bool checkUID(byte *currentUID, byte *correctUID){
    for (byte i = 0; i < 4; i++){
      if(currentUID[i] != correctUID[i]){
        return false;
      }
    }
    return true;
  }

void unlock(){
  myServo.write(90);
  playBadApple();
  delay(1000);
  myServo.write(0);
  delay(200);
}
  
void playDenied(){
  tone(buzzerPin, 600, 100);
  delay(120);
  tone(buzzerPin, 700, 100);
}

void playBadApple() {
   tone(buzzerPin, 466, 76.5305625);
    delay(85.0339583333);
    tone(buzzerPin, 622, 76.5305625);
    delay(85.0339583333);
    tone(buzzerPin, 622, 76.5305625);
    delay(85.0339583333);
    tone(buzzerPin, 698, 76.5305625);
    delay(85.0339583333);
    tone(buzzerPin, 698, 76.5305625);
    delay(85.0339583333);
    tone(buzzerPin, 739, 76.5305625);
    delay(85.0339583333);
    tone(buzzerPin, 739, 76.5305625);
    delay(85.0339583333);
    tone(buzzerPin, 698, 76.5305625);
    delay(85.0339583333);
    tone(buzzerPin, 698, 76.5305625);
    delay(85.0339583333);
    tone(buzzerPin, 622, 76.5305625);
    delay(85.0339583333);
    tone(buzzerPin, 622, 76.5305625);
    delay(85.0339583333);
    tone(buzzerPin, 554, 76.5305625);
    delay(85.0339583333);
    tone(buzzerPin, 554, 76.5305625);
    delay(85.0339583333);
    tone(buzzerPin, 466, 76.5305625);
    delay(85.0339583333);
    delay(170.067916667);
    tone(buzzerPin, 466, 76.5305625);
    delay(85.0339583333);
    tone(buzzerPin, 415, 76.5305625);
    delay(85.0339583333);
    tone(buzzerPin, 415, 76.5305625);
    delay(85.0339583333);
    tone(buzzerPin, 466, 76.5305625);
    delay(85.0339583333);
    tone(buzzerPin, 466, 76.5305625);
    delay(85.0339583333);
    tone(buzzerPin, 415, 76.5305625);
    delay(85.0339583333);
    tone(buzzerPin, 415, 76.5305625);
    delay(85.0339583333);
    tone(buzzerPin, 369, 76.5305625);
    delay(85.0339583333);
    tone(buzzerPin, 369, 76.5305625);
    delay(85.0339583333);
    tone(buzzerPin, 349, 76.5305625);
    delay(85.0339583333);
    tone(buzzerPin, 349, 76.5305625);
    delay(85.0339583333);
    tone(buzzerPin, 277, 76.5305625);
    delay(85.0339583333);
    tone(buzzerPin, 277, 76.5305625);
    delay(85.0339583333);
    tone(buzzerPin, 311, 76.5305625);
    delay(85.0339583333);
    delay(170.067916667);
    tone(buzzerPin, 311, 76.5305625);
    delay(85.0339583333);
    tone(buzzerPin, 466, 76.5305625);
    delay(85.0339583333);
    tone(buzzerPin, 466, 76.5305625);
    delay(85.0339583333);
    tone(buzzerPin, 554, 76.5305625);
    delay(85.0339583333);
    tone(buzzerPin, 554, 76.5305625);
    delay(85.0339583333);
    tone(buzzerPin, 554, 153.061125);
    delay(170.067916667);
    tone(buzzerPin, 622, 153.061125);
    delay(170.067916667);
    tone(buzzerPin, 466, 153.061125);
    delay(170.067916667);
    tone(buzzerPin, 415, 153.061125);
    delay(170.067916667);
    tone(buzzerPin, 466, 76.5305625);
    delay(85.0339583333);
    delay(170.067916667);
    tone(buzzerPin, 466, 76.5305625);
    delay(85.0339583333);
    tone(buzzerPin, 415, 153.061125);
    delay(170.067916667);
    tone(buzzerPin, 466, 153.061125);
    delay(170.067916667);
    tone(buzzerPin, 554, 153.061125);
    delay(170.067916667);
    tone(buzzerPin, 622, 153.061125);
    delay(170.067916667);
    tone(buzzerPin, 466, 153.061125);
    delay(170.067916667);
}
