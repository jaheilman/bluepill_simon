#include <Arduino.h>
#include "pitches.h"
#include "tonegen.hpp"

/* Simon Game
 *
 * 
 */


 void initialize_pattern();


const int NUM_BUTTONS = 6;
const int PATTERN_SIZE = 100;
int pattern[PATTERN_SIZE] = {};
float game_speed = 1.f;
int dwell_time_ms = 1000;
int space_time_ms = 100;
int input_time_ms = 3000;
int pattern_index = 0;

// tone defs

// Hardware defs
int unused_analog_pin = A0;
int leds[NUM_BUTTONS] = {2, 3, 4, 5};
int speaker = 6;
int game_pin = 7;

// Tones
ToneGen<NUM_BUTTONS> button_tones;
ToneGen<6> tally_ho;
ToneGen<4> game_over;
ToneGen<16> scale;

void setup() {
  Serial.begin(115200);
  Serial.println("Simon");

  // setup hardware
  for (int i=0; i < NUM_BUTTONS; i++){
    pinMode(leds[i], OUTPUT);
  }
  pinMode(speaker, OUTPUT);

  initialize_pattern();
  dwell_time_ms *= game_speed;
  space_time_ms *= game_speed;

}



void loop() {

}


void initialize_tones(){
  // pitches

  // button tones
  button_tones.addTone(NOTE_C3, 1000);
  button_tones.addTone(NOTE_E3, 1000);
  button_tones.addTone(NOTE_G3, 1000);
  button_tones.addTone(NOTE_AS3, 1000);
  button_tones.addTone(NOTE_D4, 1000);
  button_tones.addTone(NOTE_F4, 3000);

  // tally ho
  tally_ho.addTone(NOTE_C3, 1000);
  tally_ho.addTone(NOTE_E3, 1000);
  tally_ho.addTone(NOTE_G3, 1000);
  tally_ho.addTone(NOTE_C4, 2000);
  tally_ho.addTone(NOTE_G3, 1000);
  tally_ho.addTone(NOTE_C4, 3000);

  // game over
  game_over.addTone(NOTE_C3, 1000);
  game_over.addTone(NOTE_G2, 1000);
  game_over.addTone(NOTE_DS2, 1000);
  game_over.addTone(NOTE_C2, 3000);

  scale.addTone(NOTE_C3, 1000);
  scale.addTone(NOTE_D3, 1000);
  scale.addTone(NOTE_E3, 1000);
  scale.addTone(NOTE_F3, 1000);
  scale.addTone(NOTE_G3, 1000);
  scale.addTone(NOTE_A3, 1000);
  scale.addTone(NOTE_B3, 1000);
  scale.addTone(NOTE_C4, 1000);
  scale.addTone(NOTE_B3,  500);
  scale.addTone(NOTE_A3,  500);
  scale.addTone(NOTE_G3,  500);
  scale.addTone(NOTE_F3,  500);
  scale.addTone(NOTE_E3,  500);
  scale.addTone(NOTE_D3,  500);
  scale.addTone(NOTE_C3, 3000);
}

void initialize_pattern(){
  randomSeed(analogRead(unused_analog_pin));
  for (int i = 0; i < PATTERN_SIZE; i++){
    pattern[i] = random(NUM_BUTTONS);
  }
}



void play_plattern(){
  // iterate over the pattern:
  for (int i = 0; i <= pattern_index; i++) {
    tone(speaker, pattern[i], dwell_time_ms);
    delay(space_time_ms);
    // stop the tone playing:
    noTone(speaker);
  }
}