#pragma once

#include "song_format.h"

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

// Section table
const Section demoSections[] = {
  { {dMel1, dAlt1, dTen1, dBas1}, {7, 1, 1, 1} },
  { {dMel2, dAlt2, dTen2, dBas2}, {7, 1, 1, 1} },
  { {dMel3, dAlt3, dTen3, dBas3}, {7, 1, 1, 1} },
  { {dMel4, dAlt4, dTen4, dBas4}, {7, 1, 1, 1} },
};

// Song entry — add to SONGS[] in main.cpp:
// { demoSections, 4, 2000UL }
