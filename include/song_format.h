#pragma once

#include "notes.h"
#include <stdint.h>

// ── Duration in sixteenth-note ticks ─────────────────────
#define W   16   // whole
#define H    8   // half
#define Q    4   // quarter
#define E    2   // eighth
#define S    1   // sixteenth

// ── Data types ───────────────────────────────────────────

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
  bool           progmem;       // true if Note arrays are in PROGMEM
};
