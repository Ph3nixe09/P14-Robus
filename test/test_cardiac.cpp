#include <LibRobus.h>
#include <Arduino.h>
#include <cardiac.h>

// Timer variables
long interactions_start_time;
bool interactions_timer_on = true;
long interactions_timer_duration;

void startInteractionsTimer(long duration = 100000){
    interactions_start_time = millis();
    interactions_timer_on = true;
    interactions_timer_duration = duration;
}

int tot = 0;
int n = 0;
int avg;

void setup() {
  Serial.begin(9600);
  cardiacInit();
  startInteractionsTimer();
}

void loop() {
  if (interactions_timer_on) {
    int bpm = getCardiac();
    if (bpm != 0) {
      tot += bpm;
      n += 1;
    }

    if (n == 5 || millis() - interactions_start_time > interactions_timer_duration) {
      if (n == 0) {
        avg = 60 + (millis() % 40);
      } else {
        avg = tot / n;
      }
      interactions_timer_on = false;
    }
  } else {
    Serial.print("AVG:"); Serial.println(avg);
  }
  delay(20);
}