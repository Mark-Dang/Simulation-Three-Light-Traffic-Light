#include <Arduino.h>

typedef enum {RED_PIN = 32, YELLOW_PIN = 33, GREEN_PIN = 25} pin;
typedef enum {BUTTON = 38, BUZZER = 22} peripherals;
typedef enum {RED_STATE = 0, RED_YELLOW_STATE = 1, YELLOW_STATE = 2, GREEN_STATE = 3} light_state;

light_state state;
unsigned long tl_time = 0;
unsigned long cur_time = 0;
unsigned long buzzer_on_time = 0;
unsigned long buzzer_off_time = 0;

// put function declarations here:
void change_state();
void run_state();


void setup() {
  Serial.begin(9600);
  pinMode(RED_PIN, OUTPUT);
  pinMode(YELLOW_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(22, OUTPUT);

  pinMode(BUTTON, INPUT); //0 not pressed; 1 pressed
  state = RED_STATE;
  
  Serial.println("LIGHT START");
}

void loop() {
  //Serial.println(digitalRead(BUTTON)); //for testing purposes
  run_state();
  change_state();
}

// put function definitions here:
void run_state() {
    switch(state) {
    case(RED_STATE):
      digitalWrite(RED_PIN, HIGH);
      break;
    case(RED_YELLOW_STATE):
      digitalWrite(RED_PIN, HIGH);
      digitalWrite(YELLOW_PIN, HIGH);
      break;
    case(YELLOW_STATE):
      digitalWrite(YELLOW_PIN, HIGH);
      break;
    case(GREEN_STATE):
      digitalWrite(GREEN_PIN, HIGH);
      break;
  }
}

void change_state() {
  switch(state) {
    case(RED_STATE): //10 seconds
      tl_time = millis() + 10000;
      buzzer_on_time = millis() + 250;
      tone(BUZZER, 440);

      while (1) {
        cur_time = millis();
        if (cur_time >= tl_time) {
          digitalWrite(RED_PIN, LOW);
          noTone(BUZZER);
          state = RED_YELLOW_STATE;
          break;
        }
        if (cur_time >= buzzer_on_time) {
          buzzer_on_time = buzzer_on_time + 500;
          buzzer_off_time = cur_time + 250;
          noTone(BUZZER);
        }
        if (cur_time >= buzzer_off_time) {
          buzzer_off_time = buzzer_off_time + 500;
          buzzer_on_time = cur_time + 250;
          tone(BUZZER, 440);
        }
      }
      break;
    case(RED_YELLOW_STATE): // 2 seconds
      tl_time = millis() + 2000;
      while (1) {
        cur_time = millis();
        if (cur_time >= tl_time) {
          digitalWrite(RED_PIN, LOW);
          digitalWrite(YELLOW_PIN, LOW);
          state = GREEN_STATE;
          break;
        }
      }
      break;
    case(YELLOW_STATE): //2 seconds
      tl_time = millis() + 2000;
      while (1) {
        cur_time = millis();
        if (cur_time >= tl_time) {
          digitalWrite(YELLOW_PIN, LOW);
          state = RED_STATE;
          break;
        }
      }
      break;
    case(GREEN_STATE): //until button then 5 seconds; need to finish tone here
      buzzer_on_time = millis() + 500;
      tone(BUZZER, 440);

      while (1) {
        cur_time = millis();
        
        if (digitalRead(BUTTON) == HIGH) {
          tl_time = millis() + 5000;
          noTone(BUZZER);
          while (1) {
            cur_time = millis();
            if (cur_time >= tl_time) {
              digitalWrite(GREEN_PIN, LOW);
              noTone(BUZZER);
              state = YELLOW_STATE;
              break;
            }
            if (cur_time >= buzzer_on_time) {
              buzzer_on_time += 2000;
              buzzer_off_time = cur_time + 1500;
              noTone(BUZZER);
            }
            else if (cur_time >= buzzer_off_time) {
              buzzer_off_time += 1000;
              buzzer_on_time = cur_time + 500;
              tone(BUZZER, 440);
            }
          }
          break;
        }

        if (cur_time >= buzzer_on_time) {
          buzzer_on_time += 2000;
          buzzer_off_time = cur_time + 1500;
          noTone(BUZZER);
        }
        else if (cur_time >= buzzer_off_time) {
          buzzer_off_time += 1000;
          buzzer_on_time = cur_time + 500;
          tone(BUZZER, 440);
        }
      }
      break;
  }
}

//tone
//noTone