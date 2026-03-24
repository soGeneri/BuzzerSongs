/*
 * ============================================================
 *  4-Buzzer Independent Voice Player — Arduino Uno
 * ============================================================
 *
 *  Each buzzer plays its own independent note sequence,
 *  enabling true 4-voice polyphony with independent timing.
 *
 *  PINOUT  (no resistors needed for active buzzers)
 *  ─────────────────────────────────────────────────────────
 *  Buzzer 1 (+) -> Pin 8   (-) -> GND  | Melody (highest)
 *  Buzzer 2 (+) -> Pin 9   (-) -> GND  | Alto
 *  Buzzer 3 (+) -> Pin 10  (-) -> GND  | Tenor
 *  Buzzer 4 (+) -> Pin 11  (-) -> GND  | Bass  (lowest)
 *
 *  VOICE TRACK FORMAT
 *  ─────────────────────────────────────────────────────────
 *  Each voice is an array of Note {freq, ticks}.
 *  Ticks are in sixteenth-note units:
 *    W=16 (whole)  H=8 (half)  Q=4 (quarter)
 *    E=2  (eighth)  S=1 (sixteenth)
 *  Any integer works, so dotted/tied notes are easy.
 *
 *  A Section groups 4 voice tracks that start together
 *  but advance independently. Voices within a section
 *  should have the same total ticks to stay in sync.
 *
 *  HOW MULTI-TONE WORKS
 *  ─────────────────────────────────────────────────────────
 *  Timer1 fires an ISR at 40,000 Hz (every 25 us).
 *  Each buzzer has its own half-period counter; when it
 *  overflows the corresponding PORTB bit toggles, producing
 *  an independent square wave on each pin.
 * ============================================================
 */

#include <Arduino.h>
#include <avr/interrupt.h>
#include "notes.h"

// ── Timer1 ISR rate: 40,000 Hz ───────────────────────────
#define TICK_HALF  20000UL

volatile uint16_t halfPd[4]  = {0,0,0,0};
volatile uint16_t tickCnt[4] = {0,0,0,0};
volatile uint8_t  pinHi[4]   = {0,0,0,0};

ISR(TIMER1_COMPA_vect) {
  for (uint8_t i = 0; i < 4; i++) {
    if (halfPd[i] == 0) continue;
    if (++tickCnt[i] >= halfPd[i]) {
      tickCnt[i] = 0;
      pinHi[i]  ^= 1;
      if (pinHi[i]) PORTB |=  (1 << i);
      else          PORTB &= ~(1 << i);
    }
  }
}

void setFreq(uint8_t ch, int freq) {
  noInterrupts();
  if (freq <= 0) {
    halfPd[ch] = 0; tickCnt[ch] = 0; pinHi[ch] = 0;
    PORTB &= ~(1 << ch);
  } else {
    halfPd[ch] = (uint16_t)(TICK_HALF / (uint16_t)freq);
    tickCnt[ch] = 0;
  }
  interrupts();
}

void silenceAll() {
  for (uint8_t i = 0; i < 4; i++) setFreq(i, REST);
}

// ─────────────────────────────────────────────────────────
//  Data types
// ─────────────────────────────────────────────────────────

// Duration in sixteenth-note ticks
#define W   16   // whole
#define H    8   // half
#define Q    4   // quarter
#define E    2   // eighth
#define S    1   // sixteenth

struct Note {
  int     freq;
  uint8_t ticks;   // duration in sixteenth-note ticks
};

struct Section {
  const Note *voice[4];   // melody, alto, tenor, bass
  uint8_t     len[4];     // number of notes per voice
};

struct Song {
  const Section *sections;
  uint8_t        numSections;
  unsigned long  tempoWholeMs;  // milliseconds per whole note
};

// ─────────────────────────────────────────────────────────
//  "We Are Charlie Kirk"
//  Key: A minor  |  Tempo: ~100 BPM (2400ms/whole)
//
//  Melody: full rhythmic detail (articulated repeats)
//  Alto/Tenor/Bass: sustained chord tones (independent timing)
// ─────────────────────────────────────────────────────────

// — Section 1: Am7 — "We are Charlie Kirk..." (25 ticks)

const Note cMel1[] = {
  {NOTE_E5,E}, {NOTE_E5,E}, {NOTE_A5,E}, {NOTE_A5,S},
  {NOTE_B5,S}, {NOTE_C6,Q}, {NOTE_C6,E}, {NOTE_E5,S},
  {NOTE_C6,E}, {NOTE_C6,Q}, {NOTE_C6,E}, {NOTE_B5,S}, {NOTE_A5,S}
};
const Note cAlt1[] = {
  {NOTE_C5,Q}, {NOTE_E5,3}, {NOTE_G5,S}, {NOTE_A5,6},
  {NOTE_C5,S}, {NOTE_A5,H}, {NOTE_G5,S}, {NOTE_E5,S}
};
const Note cTen1[] = {
  {NOTE_A4,Q}, {NOTE_C5,3}, {NOTE_E5,7},
  {NOTE_A4,S}, {NOTE_E5,9}, {NOTE_C5,S}
};
const Note cBas1[] = {
  {NOTE_A3,7}, {NOTE_E4,S}, {NOTE_A3,15}, {NOTE_E4,S}, {NOTE_A3,S}
};

// — Section 2: Dm7 — "...we carry the flame" (18 ticks)

const Note cMel2[] = {
  {NOTE_F5,Q}, {NOTE_F5,E}, {NOTE_A4,S}, {NOTE_F5,S},
  {NOTE_C6,E}, {NOTE_C6,S}, {NOTE_B5,E}, {NOTE_B5,S},
  {NOTE_A5,S}, {NOTE_A5,E}, {NOTE_A5,S}
};
const Note cAlt2[] = {
  {NOTE_C5,6}, {NOTE_F4,S}, {NOTE_C5,S},
  {NOTE_A5,3}, {NOTE_G5,3}, {NOTE_F5,Q}
};
const Note cTen2[] = {
  {NOTE_A4,6}, {NOTE_D4,S}, {NOTE_A4,S},
  {NOTE_F5,3}, {NOTE_D5,3}, {NOTE_C5,Q}
};
const Note cBas2[] = {
  {NOTE_D4,6}, {NOTE_D3,S}, {NOTE_D4,Q},
  {NOTE_G3,3}, {NOTE_D4,Q}
};

// — Section 3: G7 -> Cmaj7 — "We'll fight for the Gospel..." (16 ticks)

const Note cMel3[] = {
  {NOTE_G5,E}, {NOTE_G5,E}, {NOTE_D5,E}, {NOTE_G5,E},
  {NOTE_A5,E}, {NOTE_A5,S}, {NOTE_G5,E}, {NOTE_D5,S}, {NOTE_F5,E}
};
const Note cAlt3[] = {
  {NOTE_D5,Q}, {NOTE_B4,E}, {NOTE_D5,E},
  {NOTE_E5,5}, {NOTE_B4,S}, {NOTE_C5,E}
};
const Note cTen3[] = {
  {NOTE_B4,Q}, {NOTE_G4,E}, {NOTE_B4,E},
  {NOTE_C5,5}, {NOTE_G4,S}, {NOTE_A4,E}
};
const Note cBas3[] = {
  {NOTE_G3,H}, {NOTE_A3,3}, {NOTE_C4,E},
  {NOTE_G3,S}, {NOTE_F3,E}
};

// — Section 4: E7 — "...we'll honor his name" (22 ticks)

const Note cMel4[] = {
  {NOTE_E5,H}, {NOTE_E5,Q}, {NOTE_E5,E},
  {NOTE_F5,S}, {NOTE_E5,S}, {NOTE_E5,Q}, {NOTE_E5,E}
};
const Note cAlt4[] = {
  {NOTE_B4,14}, {NOTE_C5,S}, {NOTE_B4,7}
};
const Note cTen4[] = {
  {NOTE_GS4,22}
};
const Note cBas4[] = {
  {NOTE_E4,14}, {NOTE_F4,S}, {NOTE_E4,7}
};

// — Section 5: Am7 -> Dm7 — "his courage..." (15 ticks)

const Note cMel5[] = {
  {NOTE_E5,E}, {NOTE_E5,E}, {NOTE_D5,E}, {NOTE_D5,S},
  {NOTE_D5,E}, {NOTE_A4,Q}, {NOTE_A4,E}
};
const Note cAlt5[] = {
  {NOTE_C5,Q}, {NOTE_A4,5}, {NOTE_F4,6}
};
const Note cTen5[] = {
  {NOTE_A4,Q}, {NOTE_F4,5}, {NOTE_D4,6}
};
const Note cBas5[] = {
  {NOTE_A3,Q}, {NOTE_D4,5}, {NOTE_D3,6}
};

// — Section 6: Am7 -> E7 — "...our own, Together un-" (18 ticks)

const Note cMel6[] = {
  {NOTE_E5,Q}, {NOTE_E5,E}, {NOTE_D5,E},
  {NOTE_C5,E}, {NOTE_C5,E}, {NOTE_A4,Q}, {NOTE_A4,E}
};
const Note cAlt6[] = {
  {NOTE_C5,6}, {NOTE_A4,6}, {NOTE_E4,6}
};
const Note cTen6[] = {
  {NOTE_A4,6}, {NOTE_F4,E}, {NOTE_E4,Q}, {NOTE_C4,6}
};
const Note cBas6[] = {
  {NOTE_A3,6}, {NOTE_D4,E}, {NOTE_A3,10}
};

// — Section 7: Fmaj7 -> E7 — "...broken, we'll make Heaven known" (12 ticks)

const Note cMel7[] = {
  {NOTE_C5,Q}, {NOTE_D5,E}, {NOTE_C5,E}, {NOTE_B4,Q}
};
const Note cAlt7[] = {
  {NOTE_A4,H}, {NOTE_GS4,Q}
};
const Note cTen7[] = {
  {NOTE_E4,Q}, {NOTE_F4,E}, {NOTE_E4,6}
};
const Note cBas7[] = {
  {NOTE_A3,Q}, {NOTE_D4,E}, {NOTE_A3,E}, {NOTE_E3,Q}
};

// — Section 8: Final Am7 (16 ticks)

const Note cMel8[] = { {NOTE_A4,W} };
const Note cAlt8[] = { {NOTE_E4,W} };
const Note cTen8[] = { {NOTE_C4,W} };
const Note cBas8[] = { {NOTE_A3,W} };

// Charlie Kirk section table
const Section charlieSections[] = {
  { {cMel1, cAlt1, cTen1, cBas1}, {13, 8, 6, 5} },
  { {cMel2, cAlt2, cTen2, cBas2}, {11, 6, 6, 5} },
  { {cMel3, cAlt3, cTen3, cBas3}, { 9, 6, 6, 5} },
  { {cMel4, cAlt4, cTen4, cBas4}, { 7, 3, 1, 3} },
  { {cMel5, cAlt5, cTen5, cBas5}, { 7, 3, 3, 3} },
  { {cMel6, cAlt6, cTen6, cBas6}, { 7, 3, 4, 3} },
  { {cMel7, cAlt7, cTen7, cBas7}, { 4, 2, 3, 4} },
  { {cMel8, cAlt8, cTen8, cBas8}, { 1, 1, 1, 1} },
};

// ─────────────────────────────────────────────────────────
//  "Chord Arpeggios" — Demo of independent voice timing
//  Melody arpeggios over sustained bass/tenor/alto chords
//  Key: C major  |  Tempo: 120 BPM (2000ms/whole)
// ─────────────────────────────────────────────────────────

// — Section 1: C major (16 ticks)
const Note dMel1[] = {
  {NOTE_C5,E}, {NOTE_E5,E}, {NOTE_G5,E}, {NOTE_C6,E},
  {NOTE_G5,E}, {NOTE_E5,E}, {NOTE_C5,Q}
};
const Note dAlt1[] = { {NOTE_E4,W} };
const Note dTen1[] = { {NOTE_G4,W} };
const Note dBas1[] = { {NOTE_C3,W} };

// — Section 2: G major (16 ticks)
const Note dMel2[] = {
  {NOTE_G4,E}, {NOTE_B4,E}, {NOTE_D5,E}, {NOTE_G5,E},
  {NOTE_D5,E}, {NOTE_B4,E}, {NOTE_G4,Q}
};
const Note dAlt2[] = { {NOTE_B3,W} };
const Note dTen2[] = { {NOTE_D4,W} };
const Note dBas2[] = { {NOTE_G3,W} };

// — Section 3: A minor (16 ticks)
const Note dMel3[] = {
  {NOTE_A4,E}, {NOTE_C5,E}, {NOTE_E5,E}, {NOTE_A5,E},
  {NOTE_E5,E}, {NOTE_C5,E}, {NOTE_A4,Q}
};
const Note dAlt3[] = { {NOTE_C4,W} };
const Note dTen3[] = { {NOTE_E4,W} };
const Note dBas3[] = { {NOTE_A3,W} };

// — Section 4: F major (16 ticks)
const Note dMel4[] = {
  {NOTE_F4,E}, {NOTE_A4,E}, {NOTE_C5,E}, {NOTE_F5,E},
  {NOTE_C5,E}, {NOTE_A4,E}, {NOTE_F4,Q}
};
const Note dAlt4[] = { {NOTE_A3,W} };
const Note dTen4[] = { {NOTE_C4,W} };
const Note dBas4[] = { {NOTE_F3,W} };

// Demo section table
const Section demoSections[] = {
  { {dMel1, dAlt1, dTen1, dBas1}, {7, 1, 1, 1} },
  { {dMel2, dAlt2, dTen2, dBas2}, {7, 1, 1, 1} },
  { {dMel3, dAlt3, dTen3, dBas3}, {7, 1, 1, 1} },
  { {dMel4, dAlt4, dTen4, dBas4}, {7, 1, 1, 1} },
};

// ─────────────────────────────────────────────────────────
//  Song registry
// ─────────────────────────────────────────────────────────
const Song SONGS[] = {
  { charlieSections, 8, 2400UL },   // Charlie Kirk ~100 BPM
  { demoSections,    4, 2000UL },   // Chord Arpeggios 120 BPM
};
const int NUM_SONGS = sizeof(SONGS) / sizeof(SONGS[0]);

// ─────────────────────────────────────────────────────────
//  Playback engine — independent voice state machine
// ─────────────────────────────────────────────────────────
enum VState : uint8_t { V_PLAY, V_GAP, V_DONE };

uint8_t       curSong    = 0;
uint8_t       curSection = 0;

VState        vState[4];
uint8_t       vIdx[4];
unsigned long vStart[4];
unsigned long vPlayMs[4];
unsigned long vGapMs[4];

void startNote(uint8_t ch) {
  const Song    &song = SONGS[curSong];
  const Section &sec  = song.sections[curSection];
  const Note    &n    = sec.voice[ch][vIdx[ch]];

  unsigned long tickMs = song.tempoWholeMs / 16UL;
  vPlayMs[ch] = (unsigned long)n.ticks * tickMs;
  vGapMs[ch]  = vPlayMs[ch] * 3UL / 10UL;

  setFreq(ch, n.freq);
  vState[ch] = V_PLAY;
  vStart[ch] = millis();
}

void startSection() {
  const Section &sec = SONGS[curSong].sections[curSection];
  for (uint8_t i = 0; i < 4; i++) {
    vIdx[i] = 0;
    if (sec.len[i] > 0) {
      startNote(i);
    } else {
      vState[i] = V_DONE;
      setFreq(i, REST);
    }
  }
}

// ─────────────────────────────────────────────────────────
void setup() {
  DDRB |= 0x0F;  // pins 8-11 -> OUTPUT

  // Timer1: CTC mode, prescaler /8 -> 40,000 Hz ISR
  TCCR1A = 0;
  TCCR1B = (1 << WGM12) | (1 << CS11);
  OCR1A  = 49;
  TIMSK1 = (1 << OCIE1A);
  sei();

  startSection();
}

void loop() {
  const Section &sec = SONGS[curSong].sections[curSection];
  bool allDone = true;

  for (uint8_t i = 0; i < 4; i++) {
    if (vState[i] == V_DONE) continue;
    allDone = false;
    unsigned long el = millis() - vStart[i];

    if (vState[i] == V_PLAY && el >= vPlayMs[i]) {
      setFreq(i, REST);
      vState[i] = V_GAP;
      vStart[i] = millis();
    }
    else if (vState[i] == V_GAP && el >= vGapMs[i]) {
      vIdx[i]++;
      if (vIdx[i] >= sec.len[i]) {
        vState[i] = V_DONE;
      } else {
        startNote(i);
      }
    }
  }

  if (!allDone) return;

  // Advance to next section or next song
  curSection++;
  if (curSection >= SONGS[curSong].numSections) {
    curSection = 0;
    silenceAll();
    delay(1500);
    curSong = (curSong + 1) % NUM_SONGS;
  }
  startSection();
}
