#pragma once

#include "song_format.h"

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

// Section table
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

// Song entry — add to SONGS[] in main.cpp:
// { charlieSections, 8, 2400UL }
