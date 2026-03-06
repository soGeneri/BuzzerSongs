/*
 * ============================================================
 *  4-Buzzer Harmony Song Player — Arduino Uno
 * ============================================================
 *
 *  Every note in each song is voiced as a 4-part major chord
 *  played SIMULTANEOUSLY across all 4 buzzers.
 *
 *  PINOUT  (100 Ω series resistor recommended per buzzer)
 *  ─────────────────────────────────────────────────────────
 *  Buzzer 1 (+) ──[100Ω]──► Pin 8   (-) ──► GND  │ melody (top)
 *  Buzzer 2 (+) ──[100Ω]──► Pin 9   (-) ──► GND  │ perfect 5th
 *  Buzzer 3 (+) ──[100Ω]──► Pin 10  (-) ──► GND  │ major 3rd
 *  Buzzer 4 (+) ──[100Ω]──► Pin 11  (-) ──► GND  │ root / bass
 *
 *  CHORD VOICING (auto-computed from melody frequency f)
 *  ─────────────────────────────────────────────────────────
 *  BUZ1 = f           melody note (highest voice)
 *  BUZ2 = f × 3/4    perfect 5th above root
 *  BUZ3 = f × 5/8    major 3rd above root
 *  BUZ4 = f / 2      root note (octave below melody)
 *
 *  Example — melody plays E5 (659 Hz):
 *    BUZ4 = 330 Hz (E4 root)
 *    BUZ3 = 412 Hz (≈ G#4 major 3rd)
 *    BUZ2 = 494 Hz (B4  perfect 5th)
 *    BUZ1 = 659 Hz (E5  melody)   → E major chord
 *
 *  HOW MULTI-TONE WORKS
 *  ─────────────────────────────────────────────────────────
 *  Arduino Uno's tone() can only drive one pin at a time.
 *  Instead, Timer1 fires an ISR at 40 000 Hz (every 25 µs).
 *  Each buzzer has a half-period counter; when it overflows
 *  the corresponding PORTB bit is toggled, producing a square
 *  wave at the desired frequency on each pin independently.
 *  millis() (Timer0) is untouched, so delay() still works.
 *
 *  SONGS  (cycle endlessly)
 *  ─────────────────────────────────────────────────────────
 *  1. Super Mario Bros Theme   (~180 BPM)
 *  2. Twinkle Twinkle          (~120 BPM)
 *  3. Happy Birthday           (~120 BPM)
 *  4. Jingle Bells             (~140 BPM)
 * ============================================================
 */

#include <Arduino.h>
#include <avr/interrupt.h>

// ── Pins 8-11 map to PORTB bits 0-3 ──────────────────────
// Do NOT move the buzzers to other pins without updating
// the PORTB bit operations in the ISR and silenceAll().

// ── Timer1 ISR rate: 40 000 Hz  (25 µs per tick) ─────────
// For a frequency f: half-period in ticks = 20 000 / f
#define TICK_HALF  20000UL

// ── Per-channel volatile state (4 channels = 4 buzzers) ──
volatile uint16_t halfPd[4]  = {0, 0, 0, 0};  // 0 → muted
volatile uint16_t tickCnt[4] = {0, 0, 0, 0};
volatile uint8_t  pinHi[4]   = {0, 0, 0, 0};

#include "notes.h"

// ─────────────────────────────────────────────────────────
//  SONGS  (melody voice only — harmonies auto-generated)
//
//  Duration notation: 1=whole  2=half  4=quarter  8=eighth
// ─────────────────────────────────────────────────────────

// ── 1. Super Mario Bros Theme ─────────────────────────────
const int mario[] = {
  NOTE_E5, NOTE_E5, REST,    NOTE_E5, REST,    NOTE_C5, NOTE_E5, REST,
  NOTE_G5, REST,    REST,    REST,    NOTE_G4,  REST,    REST,    REST,
  NOTE_C5, REST,    REST,    NOTE_G4, REST,     REST,    NOTE_E4, REST,
  REST,    NOTE_A4, REST,    NOTE_B4, REST,     NOTE_AS4,NOTE_A4, REST,
  NOTE_G4, NOTE_E5, NOTE_G5, NOTE_A5, REST,    NOTE_F5, NOTE_G5,
  REST,    NOTE_E5, REST,    NOTE_C5, NOTE_D5,  NOTE_B4
};
const int marioDur[] = {
  8, 8, 8, 8, 8, 8, 8, 8,
  8, 8, 8, 8, 8, 8, 8, 8,
  4, 8, 8, 4, 8, 8, 4, 8,
  8, 4, 8, 4, 8, 8, 4, 8,
  8, 8, 8, 4, 8, 8, 8,
  8, 4, 8, 8, 8, 4
};
const int MARIO_LEN = sizeof(mario) / sizeof(mario[0]);

// ── 2. Twinkle Twinkle Little Star ───────────────────────
const int twinkle[] = {
  NOTE_C4, NOTE_C4, NOTE_G4, NOTE_G4, NOTE_A4, NOTE_A4, NOTE_G4,
  NOTE_F4, NOTE_F4, NOTE_E4, NOTE_E4, NOTE_D4, NOTE_D4, NOTE_C4,
  NOTE_G4, NOTE_G4, NOTE_F4, NOTE_F4, NOTE_E4, NOTE_E4, NOTE_D4,
  NOTE_G4, NOTE_G4, NOTE_F4, NOTE_F4, NOTE_E4, NOTE_E4, NOTE_D4,
  NOTE_C4, NOTE_C4, NOTE_G4, NOTE_G4, NOTE_A4, NOTE_A4, NOTE_G4,
  NOTE_F4, NOTE_F4, NOTE_E4, NOTE_E4, NOTE_D4, NOTE_D4, NOTE_C4
};
const int twinkleDur[] = {
  4, 4, 4, 4, 4, 4, 2,
  4, 4, 4, 4, 4, 4, 2,
  4, 4, 4, 4, 4, 4, 2,
  4, 4, 4, 4, 4, 4, 2,
  4, 4, 4, 4, 4, 4, 2,
  4, 4, 4, 4, 4, 4, 2
};
const int TWINKLE_LEN = sizeof(twinkle) / sizeof(twinkle[0]);

// ── 3. Happy Birthday ─────────────────────────────────────
const int birthday[] = {
  NOTE_C4, NOTE_C4, NOTE_D4, NOTE_C4, NOTE_F4, NOTE_E4, REST,
  NOTE_C4, NOTE_C4, NOTE_D4, NOTE_C4, NOTE_G4, NOTE_F4, REST,
  NOTE_C4, NOTE_C4, NOTE_C5, NOTE_A4, NOTE_F4, NOTE_E4, NOTE_D4, REST,
  NOTE_AS4, NOTE_AS4, NOTE_A4, NOTE_F4, NOTE_G4, NOTE_F4
};
const int birthdayDur[] = {
  8, 8, 4, 4, 4, 2, 8,
  8, 8, 4, 4, 4, 2, 8,
  8, 8, 4, 4, 4, 4, 2, 8,
  8, 8, 4, 4, 4, 2
};
const int BIRTHDAY_LEN = sizeof(birthday) / sizeof(birthday[0]);

// ── 4. Jingle Bells ──────────────────────────────────────
const int jingle[] = {
  NOTE_E4, NOTE_E4, NOTE_E4, REST,
  NOTE_E4, NOTE_E4, NOTE_E4, REST,
  NOTE_E4, NOTE_G4, NOTE_C4, NOTE_D4, NOTE_E4, REST,
  NOTE_F4, NOTE_F4, NOTE_F4, NOTE_F4, NOTE_F4, NOTE_E4, NOTE_E4, NOTE_E4,
  NOTE_G4, NOTE_G4, NOTE_F4, NOTE_D4, NOTE_C4, REST,    NOTE_G4
};
const int jingleDur[] = {
  4, 4, 2, 4,
  4, 4, 2, 4,
  4, 4, 4, 4, 2, 4,
  4, 4, 4, 8, 8, 4, 4, 8,
  8, 4, 4, 4, 2, 4, 2
};
const int JINGLE_LEN = sizeof(jingle) / sizeof(jingle[0]);

// ── 5. We Are Charlie Kirk ────────────────────────────────
const int charlie[] = {
  NOTE_E5, NOTE_E5, NOTE_A5, NOTE_A5, NOTE_B5, NOTE_C6,
  NOTE_E5, NOTE_C6, NOTE_C6, NOTE_C6, NOTE_B5, NOTE_A5,
  NOTE_F5, NOTE_F5, NOTE_A4, NOTE_F5, NOTE_C6, NOTE_C6,
  NOTE_B5, NOTE_B5, NOTE_A5, NOTE_A5, NOTE_G5, NOTE_G5,
  NOTE_D5, NOTE_G5, NOTE_A5, NOTE_A5, NOTE_G5, NOTE_D5,
  NOTE_F5, NOTE_E5, NOTE_E5, NOTE_E5, NOTE_F5, NOTE_E5,
  NOTE_E5, NOTE_E5, NOTE_E5, NOTE_E5, NOTE_D5, NOTE_D5,
  NOTE_D5, NOTE_D5, NOTE_A4, NOTE_A4, NOTE_E5, NOTE_E5,
  NOTE_E5, NOTE_D5, NOTE_C5, NOTE_C5, NOTE_A4, NOTE_A4,
  NOTE_C5, NOTE_C5, NOTE_D5, NOTE_C5, NOTE_B4, NOTE_A4,
  NOTE_E4, NOTE_E4, NOTE_A4, NOTE_A4, NOTE_A5, NOTE_C5,
  NOTE_E4, NOTE_C5, NOTE_C5, NOTE_C5, NOTE_B4, NOTE_A4,
  NOTE_F4, NOTE_F4, NOTE_F4, NOTE_C5, NOTE_C5, NOTE_B4,
  NOTE_B4, NOTE_A4, NOTE_A4, NOTE_G4, NOTE_G4, NOTE_D4,
  NOTE_G4, NOTE_A4, NOTE_A4, NOTE_G4, NOTE_D4, NOTE_F4,
  NOTE_E4, NOTE_E4, NOTE_E4, NOTE_F4, NOTE_E4, NOTE_E4,
  NOTE_E4, NOTE_E4, NOTE_E4, NOTE_D4, NOTE_D4, NOTE_D4,
  NOTE_D4, NOTE_E4, NOTE_E4, NOTE_E4, NOTE_D4, NOTE_C4,
  NOTE_C4, NOTE_C4, NOTE_C4, NOTE_D4, NOTE_C4
};
const int charlieDur[] = {
  8, 8, 8, 16, 16, 4, 16, 8, 4, 8, 16, 16,
  4, 8, 16, 16, 8, 16, 8, 16, 16, 16, 8, 8,
  8, 8, 8, 16, 8, 16, 8, 2, 16, 4, 16, 16,
  2, 8, 8, 16, 8, 16, 8, 4, 8, 16, 16, 4,
  8, 8, 8, 8, 8, 16, 16, 4, 8, 8, 4, 8,
  8, 8, 8, 16, 16, 4, 16, 8, 4, 8, 16, 16,
  4, 8, 16, 8, 16, 8, 16, 16, 16, 8, 8, 8,
  8, 8, 16, 8, 16, 8, 2, 16, 4, 16, 16, 2,
  8, 8, 16, 8, 16, 8, 4, 16, 4, 8, 8, 8,
  8, 16, 4, 8, 8
};
const int CHARLIE_LEN = sizeof(charlie) / sizeof(charlie[0]);

// ─────────────────────────────────────────────────────────
//  Song registry
// ─────────────────────────────────────────────────────────
struct Song {
  const int    *notes;
  const int    *durs;
  int           len;
  unsigned long tempoWholeMs;  // whole-note duration in ms
};

const Song SONGS[] = {
  // { mario,    marioDur,    MARIO_LEN,    1333UL },  // ~180 BPM
  // { twinkle,  twinkleDur,  TWINKLE_LEN,  2000UL },  // ~120 BPM
  // { birthday, birthdayDur, BIRTHDAY_LEN, 2000UL },  // ~120 BPM
  // { jingle,   jingleDur,   JINGLE_LEN,   1714UL },   // ~140 BPM
  { charlie,  charlieDur,  CHARLIE_LEN,  2400UL }    // ~100 BPM
};
const int NUM_SONGS = sizeof(SONGS) / sizeof(SONGS[0]);

// ─────────────────────────────────────────────────────────
//  Timer1 ISR — 40 kHz software multi-tone generator
//
//  Pins 8-11 = PORTB bits 0-3.
//  Each channel has a half-period counter; when it reaches
//  halfPd[i] the pin is toggled, producing the target freq.
// ─────────────────────────────────────────────────────────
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

// ─────────────────────────────────────────────────────────
//  Channel helpers
// ─────────────────────────────────────────────────────────

void setFreq(uint8_t ch, int freq) {
  noInterrupts();
  if (freq <= 0) {
    halfPd[ch]  = 0;
    tickCnt[ch] = 0;
    pinHi[ch]   = 0;
    PORTB &= ~(1 << ch);
  } else {
    halfPd[ch]  = (uint16_t)(TICK_HALF / (uint16_t)freq);
    tickCnt[ch] = 0;
  }
  interrupts();
}

void silenceAll() {
  for (uint8_t i = 0; i < 4; i++) setFreq(i, REST);
}

// Voice a major chord from a single melody frequency.
//   BUZ4 = root  (f/2)      — octave below melody
//   BUZ3 = 3rd   (f×5/8)    — major 3rd above root
//   BUZ2 = 5th   (f×3/4)    — perfect 5th above root
//   BUZ1 = top   (f)        — melody
void playChord(int f) {
  if (f == REST) { silenceAll(); return; }
  setFreq(3, f / 2);
  setFreq(2, f * 5 / 8);
  setFreq(1, f * 3 / 4);
  setFreq(0, f);
}

// ─────────────────────────────────────────────────────────
//  Playback engine (non-blocking via millis)
// ─────────────────────────────────────────────────────────
int           curSong   = 0;
int           noteIdx   = 0;
unsigned long noteStart = 0;
unsigned long noteMs    = 0;

void startCurrentNote() {
  const Song &s = SONGS[curSong];
  noteMs = s.tempoWholeMs / (unsigned long)s.durs[noteIdx];
  playChord(s.notes[noteIdx]);
  noteStart = millis();
}

// ─────────────────────────────────────────────────────────
void setup() {
  DDRB |= 0x0F;  // pins 8-11 → OUTPUT (PORTB bits 0-3)

  // Timer1: CTC mode, prescaler /8, OCR1A=49
  // → 16 MHz / 8 / 50 = 40 000 Hz ISR
  TCCR1A = 0;
  TCCR1B = (1 << WGM12) | (1 << CS11);
  OCR1A  = 49;
  TIMSK1 = (1 << OCIE1A);
  sei();

  startCurrentNote();
}

void loop() {
  unsigned long el = millis() - noteStart;

  if (el < noteMs) return;

  silenceAll();
  if (el < noteMs * 13UL / 10UL) return;

  noteIdx++;
  if (noteIdx >= SONGS[curSong].len) {
    noteIdx = 0;
    delay(1500);
    curSong = (curSong + 1) % NUM_SONGS;
  }
  startCurrentNote();
}
