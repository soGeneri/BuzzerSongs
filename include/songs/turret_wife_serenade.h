#pragma once

#include "song_format.h"
#include <avr/pgmspace.h>

// ============================================================
//  "Portal 2   Turret Wife Serenade"
//  Converted from MIDI  |  Tempo: 100 BPM (2400ms/whole)
//  Melody   <- Melody (split)
//  Alto     <- Alto (split)
//  Tenor    <- Tenor (split)
//  Bass     <- Bass (split)
//  Storage: PROGMEM (flash) — requires pgm_read in engine
// ============================================================

// -- Section 1 (64 ticks)
const Note portalMel1[] PROGMEM = {
  {NOTE_AS3,1}, {REST,1}, {NOTE_F4,1}, {REST,1},
  {NOTE_CS4,1}, {REST,1}, {NOTE_F4,1}, {REST,1},
  {NOTE_C4,1}, {REST,1}, {NOTE_F4,1}, {REST,1},
  {NOTE_AS3,1}, {NOTE_C4,1}, {NOTE_F4,1}, {REST,1},
  {NOTE_AS3,1}, {REST,1}, {NOTE_F4,1}, {REST,1},
  {NOTE_CS4,1}, {REST,1}, {NOTE_F4,1}, {REST,1},
  {NOTE_C4,1}, {REST,1}, {NOTE_F4,1}, {REST,1},
  {NOTE_AS3,1}, {NOTE_C4,1}, {NOTE_F4,1}, {REST,1},
  {NOTE_A3,2}, {NOTE_DS4,1}, {REST,1}, {NOTE_C4,2},
  {NOTE_DS4,1}, {REST,1}, {NOTE_AS3,2}, {NOTE_DS4,1},
  {REST,1}, {NOTE_A3,1}, {NOTE_AS3,1}, {NOTE_DS4,1},
  {REST,1}, {NOTE_A3,2}, {NOTE_DS4,1}, {REST,1},
  {NOTE_C4,2}, {NOTE_DS4,1}, {REST,1}, {NOTE_AS3,2},
  {NOTE_DS4,1}, {REST,1}, {NOTE_A3,1}, {NOTE_AS3,1},
  {NOTE_DS4,1}, {REST,1}
};
const Note portalAlt1[] PROGMEM = {
  {REST,2}, {NOTE_C4,1}, {REST,3}, {NOTE_AS3,1},
  {REST,3}, {NOTE_CS4,1}, {REST,3}, {NOTE_CS4,2},
  {REST,2}, {NOTE_C4,1}, {REST,3}, {NOTE_AS3,1},
  {REST,3}, {NOTE_CS4,1}, {REST,3}, {NOTE_CS4,2},
  {REST,2}, {NOTE_AS3,2}, {REST,2}, {NOTE_A3,2},
  {REST,2}, {NOTE_C4,2}, {REST,2}, {NOTE_C4,2},
  {REST,2}, {NOTE_AS3,2}, {REST,2}, {NOTE_A3,2},
  {REST,2}, {NOTE_C4,2}, {REST,2}, {NOTE_C4,2}
};
const Note portalTen1[] PROGMEM = {
  {REST,64}
};
const Note portalBas1[] PROGMEM = {
  {REST,64}
};

// -- Section 2 (64 ticks)
const Note portalMel2[] PROGMEM = {
  {NOTE_AS3,1}, {REST,1}, {NOTE_AS4,1}, {REST,1},
  {NOTE_CS5,1}, {REST,1}, {NOTE_AS4,1}, {REST,1},
  {NOTE_F5,1}, {REST,1}, {NOTE_AS4,1}, {REST,1},
  {NOTE_CS5,1}, {NOTE_C4,1}, {NOTE_DS5,1}, {REST,1},
  {NOTE_AS3,1}, {REST,1}, {NOTE_AS4,1}, {REST,1},
  {NOTE_CS5,1}, {REST,1}, {NOTE_AS4,1}, {REST,1},
  {NOTE_F5,1}, {REST,1}, {NOTE_AS4,1}, {REST,1},
  {NOTE_DS5,2}, {REST,2}, {NOTE_A3,2}, {NOTE_A4,1},
  {REST,1}, {NOTE_C5,1}, {REST,1}, {NOTE_A4,1},
  {REST,1}, {NOTE_DS5,1}, {REST,1}, {NOTE_A4,1},
  {REST,1}, {NOTE_C5,2}, {NOTE_CS5,2}, {NOTE_A3,2},
  {NOTE_A4,1}, {REST,1}, {NOTE_C5,1}, {REST,1},
  {NOTE_A4,1}, {REST,1}, {NOTE_DS5,2}, {REST,4},
  {NOTE_CS5,2}
};
const Note portalAlt2[] PROGMEM = {
  {REST,2}, {NOTE_F4,1}, {REST,1}, {NOTE_CS4,1},
  {REST,1}, {NOTE_F4,1}, {REST,1}, {NOTE_C4,1},
  {REST,1}, {NOTE_F4,1}, {REST,1}, {NOTE_AS3,1},
  {REST,1}, {NOTE_F4,1}, {REST,3}, {NOTE_F4,1},
  {REST,1}, {NOTE_CS4,1}, {REST,1}, {NOTE_F4,1},
  {REST,1}, {NOTE_C4,1}, {REST,1}, {NOTE_F4,1},
  {REST,1}, {NOTE_AS3,1}, {NOTE_C4,1}, {NOTE_C5,2},
  {REST,2}, {NOTE_DS4,1}, {REST,1}, {NOTE_C4,2},
  {NOTE_DS4,1}, {REST,1}, {NOTE_AS3,2}, {NOTE_DS4,1},
  {REST,1}, {NOTE_A3,1}, {NOTE_AS3,1}, {REST,4},
  {NOTE_DS4,1}, {REST,1}, {NOTE_C4,2}, {NOTE_DS4,1},
  {REST,1}, {NOTE_AS3,2}, {NOTE_CS5,2}, {NOTE_C5,1},
  {NOTE_AS3,1}, {REST,2}
};
const Note portalTen2[] PROGMEM = {
  {REST,2}, {NOTE_C4,1}, {REST,3}, {NOTE_AS3,1},
  {REST,3}, {NOTE_CS4,1}, {REST,3}, {NOTE_CS4,1},
  {REST,3}, {NOTE_C4,1}, {REST,3}, {NOTE_AS3,1},
  {REST,3}, {NOTE_CS4,1}, {REST,3}, {NOTE_F4,1},
  {REST,3}, {NOTE_AS3,1}, {REST,3}, {NOTE_A3,1},
  {REST,3}, {NOTE_C4,1}, {REST,3}, {NOTE_DS4,1},
  {REST,3}, {NOTE_AS3,1}, {REST,3}, {NOTE_A3,1},
  {REST,3}, {NOTE_DS4,1}, {REST,1}, {NOTE_A3,1},
  {REST,1}, {NOTE_DS4,1}, {REST,1}
};
const Note portalBas2[] PROGMEM = {
  {REST,30}, {NOTE_CS4,1}, {REST,15}, {NOTE_C4,1},
  {REST,11}, {NOTE_C4,1}, {REST,3}, {NOTE_C4,1},
  {REST,1}
};

// -- Section 3 (64 ticks)
const Note portalMel3[] PROGMEM = {
  {NOTE_AS3,1}, {REST,1}, {NOTE_AS4,1}, {REST,1},
  {NOTE_CS5,1}, {REST,1}, {NOTE_AS4,1}, {REST,1},
  {NOTE_F5,1}, {REST,1}, {NOTE_AS4,1}, {REST,1},
  {NOTE_CS5,2}, {NOTE_DS5,2}, {NOTE_AS3,1}, {REST,1},
  {NOTE_AS4,1}, {REST,1}, {NOTE_CS5,1}, {REST,1},
  {NOTE_AS4,1}, {REST,1}, {NOTE_F5,2}, {REST,2},
  {NOTE_C5,2}, {NOTE_CS5,2}, {NOTE_A3,2}, {NOTE_F5,2},
  {NOTE_DS5,1}, {REST,1}, {NOTE_CS5,1}, {REST,1},
  {NOTE_DS5,2}, {REST,2}, {NOTE_C5,1}, {NOTE_AS3,1},
  {NOTE_CS5,1}, {REST,1}, {NOTE_A3,2}, {NOTE_DS5,2},
  {NOTE_CS5,2}, {NOTE_C5,2}, {NOTE_CS5,2}, {NOTE_C5,2},
  {NOTE_AS4,2}, {NOTE_A4,2}
};
const Note portalAlt3[] PROGMEM = {
  {REST,2}, {NOTE_F4,1}, {REST,1}, {NOTE_CS4,1},
  {REST,1}, {NOTE_F4,1}, {REST,1}, {NOTE_C4,1},
  {REST,1}, {NOTE_F4,1}, {REST,1}, {NOTE_GS4,1},
  {NOTE_C4,1}, {REST,4}, {NOTE_F4,1}, {REST,1},
  {NOTE_CS4,1}, {REST,1}, {NOTE_F4,1}, {REST,1},
  {NOTE_C4,1}, {REST,1}, {NOTE_AS4,2}, {REST,1},
  {NOTE_C4,1}, {REST,4}, {NOTE_DS4,1}, {REST,1},
  {NOTE_C4,2}, {NOTE_DS4,1}, {REST,1}, {NOTE_AS3,2},
  {NOTE_CS5,2}, {NOTE_F4,1}, {REST,1}, {NOTE_FS4,1},
  {REST,3}, {NOTE_DS4,2}, {NOTE_F4,2}, {NOTE_FS4,2},
  {NOTE_F4,2}, {NOTE_FS4,2}, {NOTE_GS4,1}, {NOTE_AS3,1},
  {NOTE_C4,2}
};
const Note portalTen3[] PROGMEM = {
  {REST,2}, {NOTE_C4,1}, {REST,3}, {NOTE_AS3,1},
  {REST,3}, {NOTE_CS4,1}, {REST,1}, {NOTE_AS3,1},
  {REST,1}, {NOTE_FS4,1}, {REST,3}, {NOTE_C4,1},
  {REST,3}, {NOTE_AS3,1}, {REST,3}, {NOTE_F4,1},
  {REST,1}, {NOTE_FS4,1}, {REST,1}, {NOTE_F4,1},
  {REST,3}, {NOTE_AS3,1}, {REST,3}, {NOTE_A3,1},
  {REST,3}, {NOTE_DS4,1}, {REST,1}, {NOTE_A3,1},
  {REST,1}, {NOTE_C4,1}, {REST,3}, {NOTE_AS3,2},
  {NOTE_C4,2}, {NOTE_A3,2}, {NOTE_AS3,2}, {NOTE_C4,2},
  {NOTE_A3,1}, {REST,3}
};
const Note portalBas3[] PROGMEM = {
  {REST,14}, {NOTE_CS4,1}, {REST,11}, {NOTE_CS4,1},
  {REST,1}, {NOTE_AS3,1}, {REST,1}, {NOTE_CS4,1},
  {REST,11}, {NOTE_C4,1}, {REST,21}
};

// -- Section 4 (64 ticks)
const Note portalMel4[] PROGMEM = {
  {NOTE_AS4,6}, {REST,10}, {NOTE_GS4,4}, {NOTE_AS4,6},
  {NOTE_F4,1}, {REST,1}, {NOTE_AS3,1}, {NOTE_C4,1},
  {NOTE_C5,1}, {REST,1}, {NOTE_CS5,6}, {REST,8},
  {NOTE_CS5,2}, {REST,8}, {NOTE_AS3,2}, {NOTE_DS4,1},
  {REST,1}, {NOTE_A3,1}, {NOTE_AS3,1}, {NOTE_DS5,2}
};
const Note portalAlt4[] PROGMEM = {
  {NOTE_AS3,1}, {REST,1}, {NOTE_F4,1}, {REST,1},
  {NOTE_CS4,1}, {REST,1}, {NOTE_A4,2}, {NOTE_GS4,2},
  {NOTE_F4,1}, {REST,1}, {NOTE_AS3,1}, {NOTE_C4,1},
  {NOTE_G4,2}, {REST,2}, {NOTE_F4,1}, {REST,3},
  {NOTE_F4,1}, {REST,1}, {NOTE_C4,1}, {REST,1},
  {NOTE_CS4,1}, {REST,3}, {NOTE_F4,1}, {NOTE_AS4,1},
  {REST,2}, {NOTE_DS4,1}, {REST,1}, {NOTE_C4,2},
  {NOTE_C5,2}, {NOTE_AS4,2}, {NOTE_DS4,1}, {REST,1},
  {NOTE_A3,1}, {NOTE_AS3,1}, {REST,2}, {NOTE_C5,2},
  {NOTE_DS4,1}, {REST,1}, {NOTE_C4,2}, {NOTE_DS4,1},
  {REST,3}, {NOTE_C4,1}, {REST,3}, {NOTE_DS4,1},
  {REST,1}
};
const Note portalTen4[] PROGMEM = {
  {REST,2}, {NOTE_C4,1}, {REST,3}, {NOTE_F4,1},
  {REST,1}, {NOTE_C4,1}, {REST,1}, {NOTE_CS4,1},
  {REST,3}, {NOTE_F4,1}, {REST,1}, {NOTE_AS3,1},
  {REST,1}, {NOTE_C4,1}, {REST,1}, {NOTE_CS4,1},
  {REST,1}, {NOTE_AS3,1}, {REST,7}, {NOTE_CS4,1},
  {REST,1}, {NOTE_A3,2}, {NOTE_AS3,1}, {REST,3},
  {NOTE_DS4,1}, {REST,1}, {NOTE_AS3,2}, {NOTE_C4,1},
  {REST,3}, {NOTE_DS4,1}, {REST,1}, {NOTE_A3,2},
  {NOTE_AS3,1}, {REST,3}, {NOTE_A3,1}, {REST,7},
  {NOTE_C4,1}, {REST,1}
};
const Note portalBas4[] PROGMEM = {
  {REST,6}, {NOTE_AS3,1}, {REST,7}, {NOTE_CS4,1},
  {REST,23}, {NOTE_A3,1}, {REST,7}, {NOTE_C4,1},
  {REST,17}
};

// -- Section 5 (64 ticks)
const Note portalMel5[] PROGMEM = {
  {REST,8}, {NOTE_C5,1}, {NOTE_CS5,5}, {NOTE_DS5,2},
  {NOTE_F5,4}, {REST,12}, {NOTE_CS5,6}, {REST,18},
  {NOTE_A4,6}, {NOTE_AS4,2}
};
const Note portalAlt5[] PROGMEM = {
  {NOTE_CS5,2}, {NOTE_F4,1}, {REST,1}, {NOTE_CS4,1},
  {REST,1}, {NOTE_C5,1}, {NOTE_AS4,1}, {REST,2},
  {NOTE_F4,1}, {REST,1}, {NOTE_AS3,1}, {NOTE_C4,1},
  {REST,4}, {NOTE_F4,1}, {REST,1}, {NOTE_DS5,2},
  {NOTE_F4,1}, {REST,1}, {NOTE_C4,1}, {REST,1},
  {NOTE_CS5,2}, {NOTE_AS3,1}, {NOTE_C4,1}, {NOTE_C5,2},
  {REST,2}, {NOTE_DS4,1}, {REST,1}, {NOTE_C4,2},
  {NOTE_C5,1}, {NOTE_AS4,1}, {NOTE_AS3,2}, {NOTE_DS4,1},
  {REST,1}, {NOTE_A3,1}, {NOTE_AS3,1}, {NOTE_A4,1},
  {NOTE_GS4,1}, {NOTE_G4,2}, {NOTE_DS4,1}, {REST,1},
  {NOTE_C4,2}, {NOTE_DS4,1}, {REST,1}, {NOTE_AS3,2},
  {NOTE_DS4,1}, {REST,1}, {NOTE_A3,1}, {NOTE_AS3,1},
  {NOTE_DS4,1}, {REST,1}
};
const Note portalTen5[] PROGMEM = {
  {NOTE_AS3,1}, {REST,1}, {NOTE_C4,1}, {REST,3},
  {NOTE_F4,1}, {REST,1}, {NOTE_C4,1}, {REST,1},
  {NOTE_CS4,1}, {REST,3}, {NOTE_F4,1}, {REST,1},
  {NOTE_AS3,1}, {REST,1}, {NOTE_C4,1}, {REST,1},
  {NOTE_CS4,1}, {REST,1}, {NOTE_AS3,1}, {REST,3},
  {NOTE_F4,1}, {REST,3}, {NOTE_F4,1}, {REST,1},
  {NOTE_A3,2}, {NOTE_AS3,1}, {REST,3}, {NOTE_DS4,1},
  {REST,3}, {NOTE_C4,1}, {REST,3}, {NOTE_DS4,1},
  {REST,1}, {NOTE_A3,2}, {NOTE_AS3,1}, {REST,3},
  {NOTE_A3,1}, {REST,3}, {NOTE_C4,1}, {REST,3},
  {NOTE_C4,1}, {REST,1}
};
const Note portalBas5[] PROGMEM = {
  {REST,6}, {NOTE_AS3,1}, {REST,7}, {NOTE_CS4,1},
  {REST,11}, {NOTE_CS4,1}, {REST,3}, {NOTE_CS4,1},
  {REST,7}, {NOTE_A3,1}, {REST,7}, {NOTE_C4,1},
  {REST,17}
};

// -- Section 6 (64 ticks)
const Note portalMel6[] PROGMEM = {
  {NOTE_C5,6}, {NOTE_CS5,2}, {REST,6}, {NOTE_CS5,2},
  {NOTE_F5,4}, {REST,8}, {NOTE_A3,1}, {NOTE_AS3,1},
  {NOTE_DS5,1}, {NOTE_F5,1}, {NOTE_FS5,6}, {REST,9},
  {NOTE_DS5,1}, {REST,8}, {NOTE_AS3,2}, {NOTE_DS4,1},
  {REST,1}, {NOTE_A3,1}, {NOTE_AS3,1}, {NOTE_DS5,1},
  {NOTE_F5,1}
};
const Note portalAlt6[] PROGMEM = {
  {REST,2}, {NOTE_F4,1}, {REST,1}, {NOTE_AS3,2},
  {REST,2}, {NOTE_C5,2}, {NOTE_F4,1}, {REST,1},
  {NOTE_G3,1}, {NOTE_A3,1}, {REST,4}, {NOTE_DS4,1},
  {REST,1}, {NOTE_DS5,2}, {NOTE_DS4,1}, {REST,1},
  {NOTE_AS3,2}, {NOTE_DS4,1}, {REST,3}, {NOTE_DS4,1},
  {REST,3}, {NOTE_F4,1}, {REST,1}, {NOTE_CS4,1},
  {REST,1}, {NOTE_F5,2}, {NOTE_DS5,2}, {NOTE_F4,1},
  {REST,1}, {NOTE_AS3,1}, {NOTE_C4,1}, {NOTE_CS5,1},
  {REST,1}, {NOTE_C5,2}, {NOTE_DS4,1}, {REST,1},
  {NOTE_C4,2}, {NOTE_DS4,1}, {REST,3}, {NOTE_C4,1},
  {REST,3}, {NOTE_DS4,1}, {REST,1}
};
const Note portalTen6[] PROGMEM = {
  {NOTE_G3,2}, {NOTE_A3,1}, {REST,3}, {NOTE_F4,1},
  {REST,1}, {NOTE_A3,2}, {NOTE_AS3,1}, {REST,3},
  {NOTE_F4,1}, {REST,1}, {NOTE_A3,2}, {NOTE_AS3,1},
  {REST,1}, {NOTE_C4,2}, {NOTE_A3,1}, {REST,3},
  {NOTE_C4,1}, {REST,3}, {NOTE_C4,1}, {REST,1},
  {NOTE_AS3,1}, {REST,1}, {NOTE_C4,1}, {REST,3},
  {NOTE_F4,1}, {REST,1}, {NOTE_C4,1}, {REST,1},
  {NOTE_CS4,1}, {REST,3}, {NOTE_F4,1}, {REST,1},
  {NOTE_A3,2}, {NOTE_AS3,1}, {REST,3}, {NOTE_A3,1},
  {REST,7}, {NOTE_C4,1}, {REST,1}
};
const Note portalBas6[] PROGMEM = {
  {REST,6}, {NOTE_G3,1}, {REST,7}, {NOTE_AS3,1},
  {REST,23}, {NOTE_AS3,1}, {REST,7}, {NOTE_CS4,1},
  {REST,17}
};

// -- Section 7 (64 ticks)
const Note portalMel7[] PROGMEM = {
  {NOTE_FS5,6}, {NOTE_GS5,2}, {NOTE_FS5,6}, {NOTE_AS5,2},
  {NOTE_GS5,4}, {NOTE_FS5,4}, {REST,6}, {NOTE_FS5,1},
  {NOTE_GS5,1}, {REST,14}, {NOTE_F5,1}, {REST,17}
};
const Note portalAlt7[] PROGMEM = {
  {NOTE_DS4,2}, {NOTE_F4,2}, {NOTE_AS4,12}, {NOTE_CS4,2},
  {NOTE_DS4,2}, {NOTE_GS4,4}, {NOTE_DS4,2}, {NOTE_FS4,2},
  {NOTE_CS4,1}, {NOTE_DS4,1}, {REST,2}, {NOTE_FS5,2},
  {NOTE_CS4,2}, {NOTE_F5,4}, {NOTE_DS5,6}, {REST,1},
  {NOTE_DS5,1}, {NOTE_CS5,8}, {NOTE_C5,4}, {NOTE_A4,4}
};
const Note portalTen7[] PROGMEM = {
  {REST,4}, {NOTE_FS4,2}, {NOTE_DS4,2}, {NOTE_F4,2},
  {NOTE_FS4,2}, {NOTE_DS4,1}, {NOTE_F4,1}, {NOTE_FS4,2},
  {REST,4}, {NOTE_FS4,2}, {NOTE_CS4,2}, {REST,6},
  {NOTE_FS4,2}, {NOTE_C4,2}, {REST,2}, {NOTE_FS4,2},
  {NOTE_C4,2}, {REST,2}, {NOTE_DS4,2}, {NOTE_C4,1},
  {NOTE_CS4,1}, {REST,2}, {NOTE_F4,2}, {NOTE_AS3,2},
  {NOTE_C4,2}, {NOTE_A3,2}, {NOTE_DS4,2}, {NOTE_C4,2},
  {REST,1}, {NOTE_AS3,1}, {NOTE_C4,2}
};
const Note portalBas7[] PROGMEM = {
  {REST,36}, {NOTE_DS4,2}, {REST,2}, {NOTE_CS4,2},
  {REST,4}, {NOTE_DS4,2}, {NOTE_A3,2}, {REST,6},
  {NOTE_AS3,2}, {REST,2}, {NOTE_A3,1}, {REST,3}
};

// -- Section 8 (64 ticks)
const Note portalMel8[] PROGMEM = {
  {NOTE_AS3,1}, {REST,1}, {NOTE_F4,1}, {REST,1},
  {NOTE_CS4,1}, {REST,1}, {NOTE_F4,1}, {REST,1},
  {NOTE_C4,1}, {REST,1}, {NOTE_F4,1}, {REST,1},
  {NOTE_AS3,1}, {NOTE_C4,1}, {NOTE_F4,1}, {REST,1},
  {NOTE_AS3,1}, {REST,1}, {NOTE_F4,1}, {REST,1},
  {NOTE_CS4,1}, {REST,1}, {NOTE_F4,1}, {REST,1},
  {NOTE_C4,1}, {REST,1}, {NOTE_F4,1}, {REST,1},
  {NOTE_AS3,1}, {NOTE_C4,1}, {NOTE_F4,1}, {REST,1},
  {NOTE_A3,2}, {NOTE_DS4,1}, {REST,1}, {NOTE_C4,2},
  {NOTE_DS4,1}, {REST,1}, {NOTE_AS3,2}, {NOTE_DS4,1},
  {REST,1}, {NOTE_A3,1}, {NOTE_AS3,1}, {NOTE_DS4,1},
  {REST,1}, {NOTE_A3,2}, {NOTE_DS4,1}, {REST,1},
  {NOTE_C4,2}, {NOTE_DS4,1}, {REST,1}, {NOTE_AS3,2},
  {NOTE_DS4,1}, {REST,1}, {NOTE_A3,1}, {NOTE_AS3,1},
  {NOTE_DS4,1}, {REST,1}
};
const Note portalAlt8[] PROGMEM = {
  {REST,2}, {NOTE_C4,1}, {REST,3}, {NOTE_AS3,1},
  {REST,3}, {NOTE_CS4,1}, {REST,3}, {NOTE_CS4,2},
  {REST,2}, {NOTE_C4,1}, {REST,3}, {NOTE_AS3,1},
  {REST,3}, {NOTE_CS4,1}, {REST,3}, {NOTE_CS4,2},
  {REST,2}, {NOTE_AS3,2}, {REST,2}, {NOTE_A3,2},
  {REST,2}, {NOTE_C4,2}, {REST,2}, {NOTE_C4,2},
  {REST,2}, {NOTE_AS3,2}, {REST,2}, {NOTE_A3,2},
  {REST,2}, {NOTE_C4,2}, {REST,2}, {NOTE_C4,2}
};
const Note portalTen8[] PROGMEM = {
  {REST,64}
};
const Note portalBas8[] PROGMEM = {
  {REST,64}
};

// -- Section 9 (64 ticks)
const Note portalMel9[] PROGMEM = {
  {NOTE_AS3,1}, {REST,1}, {NOTE_AS4,1}, {REST,1},
  {NOTE_CS5,1}, {REST,1}, {NOTE_AS4,1}, {REST,1},
  {NOTE_F5,1}, {REST,1}, {NOTE_AS4,1}, {REST,1},
  {NOTE_CS5,1}, {NOTE_C4,1}, {NOTE_DS5,1}, {REST,1},
  {NOTE_AS3,1}, {REST,1}, {NOTE_AS4,1}, {REST,1},
  {NOTE_CS5,1}, {REST,1}, {NOTE_AS4,1}, {REST,1},
  {NOTE_F5,1}, {REST,1}, {NOTE_AS4,1}, {REST,1},
  {NOTE_DS5,2}, {REST,2}, {NOTE_A3,2}, {NOTE_A4,1},
  {REST,1}, {NOTE_C5,1}, {REST,1}, {NOTE_A4,1},
  {REST,1}, {NOTE_DS5,1}, {REST,1}, {NOTE_A4,1},
  {REST,1}, {NOTE_C5,2}, {NOTE_CS5,2}, {NOTE_A3,2},
  {NOTE_A4,1}, {REST,1}, {NOTE_C5,1}, {REST,1},
  {NOTE_A4,1}, {REST,1}, {NOTE_DS5,2}, {REST,4},
  {NOTE_CS5,2}
};
const Note portalAlt9[] PROGMEM = {
  {REST,2}, {NOTE_F4,1}, {REST,1}, {NOTE_CS4,1},
  {REST,1}, {NOTE_F4,1}, {REST,1}, {NOTE_C4,1},
  {REST,1}, {NOTE_F4,1}, {REST,1}, {NOTE_AS3,1},
  {REST,1}, {NOTE_F4,1}, {REST,3}, {NOTE_F4,1},
  {REST,1}, {NOTE_CS4,1}, {REST,1}, {NOTE_F4,1},
  {REST,1}, {NOTE_C4,1}, {REST,1}, {NOTE_F4,1},
  {REST,1}, {NOTE_AS3,1}, {NOTE_C4,1}, {NOTE_C5,2},
  {REST,2}, {NOTE_DS4,1}, {REST,1}, {NOTE_C4,2},
  {NOTE_DS4,1}, {REST,1}, {NOTE_AS3,2}, {NOTE_DS4,1},
  {REST,1}, {NOTE_A3,1}, {NOTE_AS3,1}, {REST,4},
  {NOTE_DS4,1}, {REST,1}, {NOTE_C4,2}, {NOTE_DS4,1},
  {REST,1}, {NOTE_AS3,2}, {NOTE_CS5,2}, {NOTE_C5,1},
  {NOTE_AS3,1}, {REST,2}
};
const Note portalTen9[] PROGMEM = {
  {REST,2}, {NOTE_C4,1}, {REST,3}, {NOTE_AS3,1},
  {REST,3}, {NOTE_CS4,1}, {REST,3}, {NOTE_CS4,1},
  {REST,3}, {NOTE_C4,1}, {REST,3}, {NOTE_AS3,1},
  {REST,3}, {NOTE_CS4,1}, {REST,3}, {NOTE_F4,1},
  {REST,3}, {NOTE_AS3,1}, {REST,3}, {NOTE_A3,1},
  {REST,3}, {NOTE_C4,1}, {REST,3}, {NOTE_DS4,1},
  {REST,3}, {NOTE_AS3,1}, {REST,3}, {NOTE_A3,1},
  {REST,3}, {NOTE_DS4,1}, {REST,1}, {NOTE_A3,1},
  {REST,1}, {NOTE_DS4,1}, {REST,1}
};
const Note portalBas9[] PROGMEM = {
  {REST,30}, {NOTE_CS4,1}, {REST,15}, {NOTE_C4,1},
  {REST,11}, {NOTE_C4,1}, {REST,3}, {NOTE_C4,1},
  {REST,1}
};

// -- Section 10 (64 ticks)
const Note portalMel10[] PROGMEM = {
  {NOTE_AS3,1}, {REST,1}, {NOTE_AS4,1}, {REST,1},
  {NOTE_CS5,1}, {REST,1}, {NOTE_AS4,1}, {REST,1},
  {NOTE_F5,1}, {REST,1}, {NOTE_AS4,1}, {REST,1},
  {NOTE_CS5,2}, {NOTE_DS5,2}, {NOTE_AS3,1}, {REST,1},
  {NOTE_AS4,1}, {REST,1}, {NOTE_CS5,1}, {REST,1},
  {NOTE_AS4,1}, {REST,1}, {NOTE_F5,2}, {REST,2},
  {NOTE_C5,2}, {NOTE_CS5,2}, {NOTE_A3,2}, {NOTE_F5,2},
  {NOTE_DS5,1}, {REST,1}, {NOTE_CS5,1}, {REST,1},
  {NOTE_DS5,2}, {REST,2}, {NOTE_C5,1}, {NOTE_AS3,1},
  {NOTE_CS5,1}, {REST,1}, {NOTE_A3,2}, {NOTE_DS5,2},
  {NOTE_CS5,2}, {NOTE_C5,2}, {NOTE_CS5,2}, {NOTE_C5,2},
  {NOTE_AS4,2}, {NOTE_A4,2}
};
const Note portalAlt10[] PROGMEM = {
  {REST,2}, {NOTE_F4,1}, {REST,1}, {NOTE_CS4,1},
  {REST,1}, {NOTE_F4,1}, {REST,1}, {NOTE_C4,1},
  {REST,1}, {NOTE_F4,1}, {REST,1}, {NOTE_GS4,1},
  {NOTE_C4,1}, {REST,4}, {NOTE_F4,1}, {REST,1},
  {NOTE_CS4,1}, {REST,1}, {NOTE_F4,1}, {REST,1},
  {NOTE_C4,1}, {REST,1}, {NOTE_AS4,2}, {REST,1},
  {NOTE_C4,1}, {REST,4}, {NOTE_DS4,1}, {REST,1},
  {NOTE_C4,2}, {NOTE_DS4,1}, {REST,1}, {NOTE_AS3,2},
  {NOTE_CS5,2}, {NOTE_F4,1}, {REST,1}, {NOTE_FS4,1},
  {REST,3}, {NOTE_DS4,2}, {NOTE_F4,2}, {NOTE_FS4,2},
  {NOTE_F4,2}, {NOTE_FS4,2}, {NOTE_GS4,1}, {NOTE_AS3,1},
  {NOTE_C4,2}
};
const Note portalTen10[] PROGMEM = {
  {REST,2}, {NOTE_C4,1}, {REST,3}, {NOTE_AS3,1},
  {REST,3}, {NOTE_CS4,1}, {REST,1}, {NOTE_AS3,1},
  {REST,1}, {NOTE_FS4,1}, {REST,3}, {NOTE_C4,1},
  {REST,3}, {NOTE_AS3,1}, {REST,3}, {NOTE_F4,1},
  {REST,1}, {NOTE_FS4,1}, {REST,1}, {NOTE_F4,1},
  {REST,3}, {NOTE_AS3,1}, {REST,3}, {NOTE_A3,1},
  {REST,3}, {NOTE_DS4,1}, {REST,1}, {NOTE_A3,1},
  {REST,1}, {NOTE_C4,1}, {REST,3}, {NOTE_AS3,2},
  {NOTE_C4,2}, {NOTE_A3,2}, {NOTE_AS3,2}, {NOTE_C4,2},
  {NOTE_A3,1}, {REST,3}
};
const Note portalBas10[] PROGMEM = {
  {REST,14}, {NOTE_CS4,1}, {REST,11}, {NOTE_CS4,1},
  {REST,1}, {NOTE_AS3,1}, {REST,1}, {NOTE_CS4,1},
  {REST,11}, {NOTE_C4,1}, {REST,21}
};

// -- Section 11 (8 ticks)
const Note portalMel11[] PROGMEM = {
  {NOTE_AS4,8}
};
const Note portalAlt11[] PROGMEM = {
  {NOTE_F4,8}
};
const Note portalTen11[] PROGMEM = {
  {NOTE_CS4,8}
};
const Note portalBas11[] PROGMEM = {
  {REST,8}
};

const Section portalSections[] = {
  { {portalMel1, portalAlt1, portalTen1, portalBas1}, {58, 32, 1, 1} },
  { {portalMel2, portalAlt2, portalTen2, portalBas2}, {53, 50, 35, 9} },
  { {portalMel3, portalAlt3, portalTen3, portalBas3}, {46, 45, 38, 11} },
  { {portalMel4, portalAlt4, portalTen4, portalBas4}, {20, 45, 38, 9} },
  { {portalMel5, portalAlt5, portalTen5, portalBas5}, {10, 50, 42, 13} },
  { {portalMel6, portalAlt6, portalTen6, portalBas6}, {21, 43, 39, 9} },
  { {portalMel7, portalAlt7, portalTen7, portalBas7}, {12, 20, 31, 12} },
  { {portalMel8, portalAlt8, portalTen8, portalBas8}, {58, 32, 1, 1} },
  { {portalMel9, portalAlt9, portalTen9, portalBas9}, {53, 50, 35, 9} },
  { {portalMel10, portalAlt10, portalTen10, portalBas10}, {46, 45, 38, 11} },
  { {portalMel11, portalAlt11, portalTen11, portalBas11}, {1, 1, 1, 1} },
};

// To use this song:
//  1. Save this file to include/songs/portal_2___turret_wife_serenade.h
//  2. In main.cpp, add:  #include "songs/portal_2___turret_wife_serenade.h"
//  3. In SONGS[] array:  { portalSections, 11, 2400UL },

// Estimated Flash (PROGMEM): 1176 notes x 3B + 11 sections x 12B = 3660 bytes
