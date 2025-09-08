#include "HID-Project.h"

#define PIN_KEYS1 A0
#define PIN_KEYS2 A1
#define FIRST_DELAY 400
#define NEXT_DELAY 100
#define MIN_NONE 100
#define LONG_PRESS 2000

/*
            k1 k2
none 1018-1022 1018-1022
vol+           31
vol-        31
up             17-18
down        17
lf             13
rg       12-13

k1
13    17     31
   15    24      40
r     d      v-

k2
13    17     31
   15     25     40
l     u      v+

*/

enum {
  KEYS_NONE,
  KEYS_OK,
  KEYS_BACK,
  KEYS_HOME,
  KEYS_UP,
  KEYS_DOWN,
  KEYS_LEFT,
  KEYS_RIGHT
};

int DetectKey() { 
  int val = analogRead(PIN_KEYS1);
  if (val < 16) return KEYS_RIGHT;
  if (val < 24) return KEYS_DOWN;
  if (val < 40) return KEYS_BACK;

  val = analogRead(PIN_KEYS2);
  if (val < 16) return KEYS_LEFT;
  if (val < 24) return KEYS_UP;
  if (val < 40) return KEYS_OK;

  return KEYS_NONE;
}

int GetKey() {
  static int prev = KEYS_NONE;
  static unsigned long ts = 0;
  static unsigned long prev_none_interval = 0;
  static int cnt = 0;

  unsigned long t = millis();
  int val = DetectKey();
  delay(1);
  int val1 = DetectKey();
  int res = KEYS_NONE;

  if (val == val1) {
    if (val == KEYS_NONE) {
      if (prev != KEYS_NONE) {
        if (cnt == 0 && prev_none_interval >= MIN_NONE) {
          if (prev == KEYS_BACK && t-ts >= LONG_PRESS) res = KEYS_HOME;
          else                                         res = prev;
        }
        prev = KEYS_NONE;
        ts = t;
      }
    } else {
      if (prev == KEYS_NONE) {
        prev_none_interval = ts-t;
        prev = val;
        ts = t;
        cnt = 0;
      } else if (prev == val && prev_none_interval >= MIN_NONE) {
        if (val == KEYS_RIGHT || val == KEYS_LEFT ||
            val == KEYS_DOWN  || val == KEYS_UP) {
          if ((cnt == 0 && t-ts >= FIRST_DELAY) || 
              (cnt >  0 && t-ts >= NEXT_DELAY)) {
            res = prev;
            cnt++;
            ts = t;
          }
        }
      }
    }
  }

  return res;
}

void setup() {
  pinMode(PIN_KEYS1, INPUT_PULLUP);
  pinMode(PIN_KEYS2, INPUT_PULLUP);

  Consumer.begin();
  Keyboard.begin();
}

void loop() {
  int key = GetKey();

  switch (key) {
    case KEYS_NONE:
      break;
    case KEYS_OK:
      Keyboard.write(KEY_ENTER);
      break;
    case KEYS_BACK:
      Consumer.write(CONSUMER_BROWSER_BACK);
      break;
    case KEYS_HOME:
      Consumer.write(HID_CONSUMER_AC_HOME);
      break;
    case KEYS_UP:
      Keyboard.write(KEY_UP_ARROW);
      break;
    case KEYS_DOWN:
      Keyboard.write(KEY_DOWN_ARROW);
      break;
    case KEYS_LEFT:
      Keyboard.write(KEY_LEFT_ARROW);
      break;
    case KEYS_RIGHT:
      Keyboard.write(KEY_RIGHT_ARROW);
      break;
  }
}
