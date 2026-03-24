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
 *  HOW TO ADD SONGS
 *  ─────────────────────────────────────────────────────────
 *  1. Create a header in include/songs/  (see existing ones)
 *  2. #include it below
 *  3. Add an entry to the SONGS[] array
 *     Set .progmem = true if Note arrays use PROGMEM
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
#include <avr/pgmspace.h>
#include "song_format.h"

// ── Import songs ─────────────────────────────────────────
#include "songs/charlie_kirk.h"
#include "songs/chord_arpeggios.h"
#include "songs/turret_wife_serenade.h"

// ── Song registry ────────────────────────────────────────
const Song SONGS[] = {
  { portalSections, 11, 2400UL, true  },  // Turret Wife Serenade (PROGMEM)
  { charlieSections, 8, 2400UL, false },   // Charlie Kirk ~100 BPM
  { demoSections,    4, 2000UL, false },   // Chord Arpeggios 120 BPM
};
const int NUM_SONGS = sizeof(SONGS) / sizeof(SONGS[0]);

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

// ── Read a Note from RAM or PROGMEM ─────────────────────
Note readNote(const Note *ptr, bool pm) {
  Note n;
  if (pm) {
    memcpy_P(&n, ptr, sizeof(Note));
  } else {
    n = *ptr;
  }
  return n;
}

// ── Playback engine — independent voice state machine ────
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
  Note n = readNote(&sec.voice[ch][vIdx[ch]], song.progmem);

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
