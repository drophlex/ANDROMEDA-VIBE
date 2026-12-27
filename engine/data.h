// ANDROMEDA engine · data.h — scales, sounds, kits, moods, parameters
#pragma once
#include "dsp.h"

namespace andro {

struct Scale { const char* id; const char* name; int n; int iv[7]; };
static const Scale SCALES[] = {
  {"lydian", "LYDIAN", 7, {0, 2, 4, 6, 7, 9, 11}}, {"major", "MAJOR", 7, {0, 2, 4, 5, 7, 9, 11}}, {"mixo", "MIXOLYDIAN", 7, {0, 2, 4, 5, 7, 9, 10}},
  {"dorian", "DORIAN", 7, {0, 2, 3, 5, 7, 9, 10}}, {"aeolian", "MINOR", 7, {0, 2, 3, 5, 7, 8, 10}}, {"phrygian", "PHRYGIAN", 7, {0, 1, 3, 5, 7, 8, 10}},
  {"harmmin", "HARMONIC MIN", 7, {0, 2, 3, 5, 7, 8, 11}}, {"penta", "PENTATONIC", 5, {0, 2, 4, 7, 9}}, {"mpenta", "MINOR PENTA", 5, {0, 3, 5, 7, 10}},
  {"hira", "HIRAJOSHI", 5, {0, 2, 3, 7, 8}}, {"whole", "WHOLE TONE", 6, {0, 2, 4, 6, 8, 10}}, {"insen", "IN SEN", 5, {0, 1, 5, 7, 10}}};
constexpr int NSCALES = 12;
inline int scaleNote(const Scale& s, int deg) { int L = s.n, o = deg >= 0 ? deg / L : -((-deg + L - 1) / L), d = deg - o * L; return s.iv[d] + 12 * o; }
inline bool inScale(const Scale& s, int key, int pc) { pc = ((pc - key) % 12 + 12) % 12; for (int i = 0; i < s.n; i++) if (s.iv[i] == pc) return true; return false; }

enum TrackKind { K_DRUM, K_SYNTH, K_TEX, K_INPUT };
struct TrackDef { const char* name; TrackKind kind; int base; int lo, hi; };
static const TrackDef TRACKS[8] = {{"DRUMS", K_DRUM, 36, 0, 127}, {"BASS", K_SYNTH, 36, 28, 57}, {"PAD", K_SYNTH, 60, 40, 86}, {"VOICE", K_SYNTH, 60, 45, 86},
  {"BELLS", K_SYNTH, 72, 52, 98}, {"LEAD", K_SYNTH, 72, 48, 93}, {"TEXTURE", K_TEX, 48, 0, 127}, {"INPUT", K_INPUT, 60, 0, 127}};
static const int RATE_STEPS[5] = {16, 8, 4, 2, 1};

// ---- tunings: cents away from the piano for the twelve notes above the key. Slow chords change completely with them
struct Tuning { const char* name; const char* desc; float c[12]; float stretch; };
static const Tuning TUNINGS[] = {
  {"PIANO", "the usual twelve", {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, 0},
  {"PURE", "chords that stand still", {0, 11.7f, 3.9f, 15.6f, -13.7f, -2.f, -9.8f, 2.f, 13.7f, -15.6f, -3.9f, -11.7f}, 0},
  {"SEVENTH", "sweet and strange sevenths", {0, 5, 3.9f, -33.1f, -13.7f, -2.f, -17.5f, 2.f, 13.7f, -15.6f, -31.2f, -11.7f}, 0},
  {"ISLANDS", "five wide steps, far away", {0, 20, 28, 34, -18, -14, 0, 14, 22, 8, -28, -10}, 4},
  {"OLD PIANO", "nobody tuned it for years", {0, -7, 6, -11, 4, 9, -5, 3, -9, 7, -13, 5}, 5},
  {"DUST", "every note a little lost", {0, 18, -14, 9, -22, 12, -8, 6, 20, -17, 14, -11}, -3},
  {"NARROW", "octaves that lean in", {0, 0, 2, -4, -6, 3, 0, 1, 5, -5, -3, -6}, -9}};
constexpr int NTUNE = 7;

// ---- synth patches: every value 0..127 (same data as the web prototype and the FM-1)
enum Eng { E_PAD, E_CHOIR, E_FM, E_BASS, E_LEAD, E_BOWED, E_GLASS, E_CLOUD, E_COUNT };   // E_FM is the struck engine since version 3
enum PF { PF_ENG, PF_W1, PF_W2, PF_DET, PF_MIX, PF_UNI, PF_SUB, PF_NOISE, PF_CUT, PF_RES, PF_ENV, PF_A, PF_D, PF_S, PF_R, PF_FA, PF_FD, PF_WARBLE, PF_VIB,
  PF_RATIO, PF_INDEX, PF_IDEC, PF_VOWEL, PF_GLIDE, PF_DRIVE, PF_LVL, PF_SPREAD, PF_OCT, PF_PWM, PF_CHORUS, PF_COUNT };
static const char* PF_NAMES[PF_COUNT] = {"eng", "w1", "w2", "det", "mix", "uni", "sub", "noise", "cut", "res", "env", "a", "d", "s", "r", "fa", "fd", "warble", "vib",
  "ratio", "index", "idec", "vowel", "glide", "drive", "lvl", "spread", "oct", "pwm", "chorus"};
static const uint8_t PF_DEF[PF_COUNT] = {0, 0, 0, 20, 90, 1, 0, 0, 70, 20, 30, 60, 70, 100, 80, 60, 70, 30, 10, 20, 40, 60, 0, 0, 10, 100, 60, 64, 0, 40};
struct Patch { char name[24]; char cat[8]; uint8_t v[PF_COUNT]; };
static const float FM_RATIOS[16] = {0.5f, 1, 2, 3, 4, 3.5f, 5, 7, 1.41f, 2.76f, 3.14f, 4.2f, 5.4f, 7.13f, 9.33f, 11.7f};
static const float BOW_SETS[4][3] = {{1.f, 2.f, 3.f}, {1.f, 2.76f, 5.4f}, {1.f, 1.59f, 2.14f}, {1.f, 3.01f, 4.95f}};
static const float VOWELS[5][3] = {{800, 1150, 2900}, {400, 1600, 2700}, {270, 2290, 3010}, {450, 800, 2830}, {325, 700, 2530}};

// name|cat|engine|values  (oct is stored +64)
static const char* PRESET_SRC[] = {   // version 3: sixty sounds, named after places and hours in Yucatan
  // pad
  "Cenote|PAD|pad|w1=2 w2=0 mix=54 det=34 uni=2 cut=46 res=14 env=12 a=98 d=104 s=112 r=106 fa=104 fd=112 warble=44 spread=110 sub=26 noise=10 lvl=33 chorus=0",
  "Sisal|PAD|pad|w1=0 w2=0 mix=80 det=52 uni=2 cut=50 res=10 env=20 a=92 d=100 s=104 r=102 fa=100 fd=108 warble=50 spread=120 noise=8 lvl=43 chorus=0",
  "Limestone|PAD|pad|w1=1 w2=2 mix=70 det=26 uni=1 cut=42 res=22 env=10 a=100 d=104 s=116 r=108 warble=36 spread=96 noise=16 lvl=19 chorus=0",
  "Celestun|PAD|pad|w1=4 w2=0 mix=60 pwm=70 det=40 uni=2 cut=56 res=8 env=16 a=96 s=108 r=106 fa=104 fd=112 warble=40 spread=120 lvl=24 chorus=0",
  "Long Afternoon|PAD|pad|w1=0 w2=2 mix=70 det=70 uni=2 cut=44 res=18 env=26 a=104 d=112 s=100 r=110 fa=112 fd=118 warble=74 spread=116 drive=12 lvl=40 chorus=0",
  "Hammock|PAD|pad|w1=3 w2=2 mix=70 det=60 uni=2 cut=66 res=0 env=0 a=98 s=118 r=106 warble=86 spread=104 noise=12 lvl=25 chorus=0",
  "Norte|PAD|pad|w1=2 w2=2 mix=60 det=44 uni=2 cut=60 res=40 env=30 a=106 d=110 s=96 r=112 fa=112 fd=116 warble=60 spread=127 noise=46 lvl=36 chorus=0",
  "Pink Salt|PAD|pad|w1=0 w2=4 mix=64 pwm=90 det=36 uni=2 cut=62 res=6 env=8 a=88 s=112 r=100 warble=34 spread=127 chorus=40 lvl=30",
  "Old Hacienda|PAD|pad|w1=0 w2=1 mix=50 det=58 uni=2 cut=38 res=30 env=24 a=90 d=104 s=100 r=104 fa=96 fd=108 warble=90 spread=90 drive=30 noise=24 lvl=26 chorus=0",
  "Low Ceiba|PAD|pad|w1=2 w2=0 mix=44 det=24 uni=2 cut=34 res=12 env=6 a=104 s=124 r=112 sub=60 warble=30 spread=80 oct=63 lvl=43 chorus=0",
  // choir
  "Night Chapel|CHOIR|choir|w1=0 w2=0 mix=80 det=60 uni=2 vowel=102 a=98 s=120 r=108 warble=40 noise=26 cut=88 spread=120 lvl=25 chorus=0",
  "Copal|CHOIR|choir|w1=0 w2=2 mix=70 det=50 uni=2 vowel=88 a=104 s=118 r=112 warble=60 noise=60 cut=80 spread=127 lvl=27 chorus=0",
  "Far Choir|CHOIR|choir|w1=0 w2=0 mix=80 det=76 uni=2 vowel=14 a=100 s=116 r=110 warble=50 noise=20 cut=74 spread=127 lvl=30 chorus=0",
  "Under Water|CHOIR|choir|w1=4 w2=0 mix=70 pwm=60 det=40 uni=2 vowel=116 a=96 s=120 r=108 warble=90 noise=30 cut=60 spread=104 chorus=60 lvl=8",
  "Sleepers|CHOIR|choir|w1=2 w2=0 mix=40 det=30 uni=1 vowel=96 a=92 s=110 r=104 warble=54 noise=90 cut=84 spread=110 lvl=31 chorus=0",
  "Empty Church|CHOIR|choir|w1=0 w2=0 mix=80 det=44 uni=2 vowel=110 a=110 s=127 r=116 warble=24 noise=16 cut=70 sub=30 spread=110 oct=63 lvl=27 chorus=0",
  // glass
  "Still Water|GLASS|glass|ratio=0 index=40 det=30 cut=84 a=100 s=127 r=108 warble=40 spread=90 lvl=34 chorus=0",
  "Morning Glass|GLASS|glass|ratio=50 index=58 det=40 cut=92 a=94 s=127 r=104 warble=56 spread=110 noise=8 lvl=29 chorus=0",
  "Seventh Light|GLASS|glass|ratio=70 index=56 det=26 cut=88 a=102 s=127 r=110 warble=44 spread=110 lvl=34 chorus=0",
  "Ria|GLASS|glass|ratio=0 index=74 det=50 cut=76 a=96 s=127 r=106 warble=80 spread=120 noise=20 lvl=31 chorus=0",
  "Stalactite|GLASS|glass|ratio=26 index=60 det=22 cut=86 a=92 s=127 r=108 warble=36 spread=110 lvl=31 chorus=0",
  "Slow Halo|GLASS|glass|ratio=90 index=60 det=70 cut=80 a=108 s=127 r=114 warble=60 spread=127 noise=12 lvl=38 chorus=0",
  "Underground River|GLASS|glass|ratio=90 index=50 det=60 cut=56 a=106 s=127 r=114 warble=90 spread=104 noise=40 oct=63 lvl=53 chorus=0",
  "White Noon|GLASS|glass|ratio=116 index=76 det=36 cut=98 a=98 s=127 r=106 warble=50 spread=120 noise=16 lvl=28 chorus=0",
  // bell
  "Felt Bell|BELL|struck|ratio=0 index=50 idec=70 det=40 a=0 d=104 r=110 noise=10 spread=90 lvl=26 chorus=0",
  "Rain on Tile|BELL|struck|ratio=13 index=44 idec=40 det=50 a=0 d=92 r=100 noise=30 spread=120 lvl=42 chorus=0",
  "Church at Six|BELL|struck|ratio=26 index=66 idec=80 det=60 a=6 d=116 r=118 noise=6 spread=110 oct=63 lvl=23 chorus=0",
  "Singing Cup|BELL|struck|ratio=39 index=50 idec=90 det=70 a=62 d=114 r=114 noise=0 spread=127 lvl=28 chorus=0",
  "Wood Bar|BELL|struck|ratio=52 index=60 idec=50 det=16 a=0 d=84 r=96 noise=36 spread=80 lvl=59 chorus=0",
  "Small Gong|BELL|struck|ratio=64 index=66 idec=64 det=80 a=20 d=112 r=114 noise=20 spread=127 oct=63 lvl=21 chorus=0",
  "Music Box|BELL|struck|ratio=77 index=62 idec=60 det=24 a=0 d=98 r=106 noise=14 spread=100 lvl=28 chorus=0",
  "Old Piano|BELL|struck|ratio=90 index=56 idec=54 det=60 a=2 d=102 r=98 noise=40 spread=90 lvl=28 chorus=0",
  "Broken Bell|BELL|struck|ratio=103 index=64 idec=60 det=90 a=0 d=104 r=108 noise=16 spread=127 lvl=29 chorus=0",
  "Seventh Cup|BELL|struck|ratio=116 index=54 idec=74 det=34 a=4 d=106 r=110 noise=8 spread=110 lvl=23 chorus=0",
  // metal
  "Bowed Rail|METAL|bowed|ratio=40 noise=70 cut=78 res=84 a=104 s=120 r=112 warble=40 lvl=56 chorus=0",
  "Water Tank|METAL|bowed|ratio=90 noise=60 cut=62 res=100 a=108 s=124 r=116 warble=60 oct=63 lvl=80 chorus=0",
  "Grey Wire|METAL|bowed|ratio=110 noise=90 cut=74 res=70 a=106 s=127 r=114 warble=50 lvl=54 chorus=0",
  "Glass Rim|METAL|bowed|ratio=4 noise=46 cut=96 res=116 a=94 s=120 r=106 warble=30 lvl=57 chorus=0",
  "Windmill|METAL|bowed|ratio=70 noise=110 cut=60 res=56 a=100 s=120 r=112 warble=90 lvl=55 chorus=0",
  "Rust Coast|METAL|bowed|ratio=100 noise=100 cut=54 res=90 a=112 s=127 r=118 warble=70 oct=63 lvl=103 chorus=0",
  // cloud
  "Fireflies|CLOUD|cloud|index=110 idec=30 det=30 cut=100 a=80 s=127 r=104 lvl=35 chorus=0",
  "Pollen|CLOUD|cloud|index=70 idec=60 det=50 cut=84 a=92 s=127 r=106 lvl=32 chorus=0",
  "Swarm|CLOUD|cloud|index=40 idec=84 det=127 cut=72 a=98 s=127 r=108 lvl=29 chorus=0",
  "Soft Rain|CLOUD|cloud|index=127 idec=8 det=20 cut=94 a=70 s=127 r=100 lvl=36 chorus=0",
  "Heat Haze|CLOUD|cloud|index=20 idec=110 det=90 cut=66 a=104 s=127 r=112 lvl=24 chorus=0",
  "Star Dust|CLOUD|cloud|index=127 idec=50 det=10 cut=110 a=88 s=127 r=108 lvl=32 chorus=0",
  // bass
  "Deep Well|BASS|bass|w1=3 sub=90 cut=60 res=0 env=0 a=60 d=90 s=116 r=92 glide=30 warble=20 lvl=31 chorus=0",
  "Bare Foot|BASS|bass|w1=2 sub=70 cut=48 res=10 env=30 a=8 d=88 s=70 r=74 fd=70 glide=12 warble=16 lvl=55 chorus=0",
  "Ground Hum|BASS|bass|w1=0 sub=60 cut=26 res=20 env=6 a=84 s=127 r=104 warble=30 lvl=62 chorus=0",
  "Soft Thumb|BASS|bass|w1=2 sub=50 cut=42 res=16 env=54 a=2 d=78 s=40 r=66 fd=60 warble=12 lvl=104 chorus=0",
  "Slow Engine|BASS|bass|w1=4 pwm=70 sub=60 cut=32 res=24 env=14 a=70 s=120 r=98 warble=50 lvl=29 chorus=0",
  "Old Fridge|BASS|bass|w1=1 sub=30 cut=30 res=40 env=10 a=90 s=127 r=108 warble=70 noise=30 lvl=28 chorus=0",
  // lead
  "Sine Bird|LEAD|lead|w1=3 w2=3 mix=30 det=8 cut=100 res=0 env=0 a=56 s=112 r=92 warble=30 vib=36 noise=16 glide=30 spread=40 lvl=37 chorus=0",
  "Thin Voice|LEAD|lead|w1=4 w2=2 mix=50 pwm=50 det=10 cut=70 res=20 env=16 a=60 s=104 r=94 warble=50 vib=40 glide=34 spread=50 lvl=32 chorus=0",
  "Toy Reed|LEAD|lead|w1=1 w2=1 mix=40 det=12 cut=56 res=24 env=26 a=30 d=84 s=90 r=84 fd=70 warble=70 vib=20 glide=10 spread=50 lvl=33 chorus=0",
  "Far Horn|LEAD|lead|w1=0 w2=2 mix=50 det=14 cut=42 res=10 env=36 a=74 d=96 s=96 r=100 fa=80 fd=100 warble=44 vib=24 glide=20 spread=40 lvl=54 chorus=0",
  "Tape Flute|LEAD|lead|w1=2 w2=3 mix=60 det=16 cut=76 res=0 env=8 a=48 s=108 r=90 warble=96 vib=26 noise=50 glide=26 spread=50 lvl=44 chorus=0",
  "Lonely Valve|LEAD|lead|w1=0 w2=4 mix=40 pwm=40 det=20 cut=50 res=34 env=24 a=52 d=90 s=92 r=96 fd=90 warble=60 vib=30 drive=34 glide=40 spread=44 lvl=51 chorus=0",
  "Warm Whistle|LEAD|lead|w1=3 w2=2 mix=24 det=6 cut=90 a=66 s=118 r=96 warble=40 vib=54 noise=8 glide=60 spread=30 lvl=42 chorus=0",
  "Dusk Line|LEAD|lead|w1=2 w2=0 mix=36 det=24 cut=60 res=12 env=20 a=44 d=96 s=80 r=98 fa=60 fd=96 warble=50 vib=18 spread=70 chorus=40 lvl=82",
};
constexpr int NPRESETS = sizeof(PRESET_SRC) / sizeof(PRESET_SRC[0]);

// ---- drum kits (synth recipes; voices: 0 kick 1 snare 2 hat 3 open hat 4 clap 5 rim 6 tom 7 clank 8 shaker 9 blip 10 cowbell)
static const char* DRUM_NAMES[11] = {"KICK", "SNARE", "HAT", "OPEN HAT", "CLAP", "RIM", "TOM", "CLANK", "SHAKER", "BLIP", "COWBELL"};
struct Kit { const char* name; const char* desc; uint8_t kp, kd, kc, st, sn, ht, crunch, lp, tone, metal; };
static const Kit KITS[] = {
  {"DUST", "an old box behind a curtain", 46, 48, 10, 50, 50, 60, 12, 46, 40, 10},
  {"FELT", "a heart under a blanket", 36, 70, 0, 40, 40, 50, 0, 40, 30, 0},
  {"RUST", "iron, far away", 34, 70, 16, 60, 76, 80, 14, 56, 60, 70},
  {"TIN", "small, dry, almost nothing", 60, 30, 8, 74, 46, 90, 4, 70, 60, 20},
  {"WOOD", "sticks and boxes", 50, 44, 20, 66, 56, 70, 4, 66, 50, 10},
  {"STONE", "long and low", 26, 110, 4, 46, 60, 70, 4, 48, 40, 60},
  {"PAPER", "brushes and paper", 44, 52, 14, 56, 100, 80, 6, 62, 76, 0}};
constexpr int NKITS = 7;
static const char* TEX_NAMES[7] = {"WIND", "RAIN", "VINYL", "TAPE HISS", "OCEAN", "RADIO", "DEEP HUM"};

// ---- moods
struct Mood { const char* id; const char* name; const char* desc; int bpmLo, bpmHi; const char* scales[3]; const char* drums; int kit, tex;
  const char* p[5]; float dens[6]; int echoMode, echoRate, echoInt, echoWow, cosmos, chordBars; const char* bass; const char* pad; const char* bells; const char* lead; int tune; };
static const Mood MOODS[] = {
  {"drift", "DRIFT", "beatless, one long breath", 56, 66, {"lydian", "major", "penta"}, "none", 1, 0, {"Deep Well", "Cenote", "Far Choir", "Felt Bell", "Sine Bird"}, {0.5f, 1, 0.7f, 0.6f, 0.25f, 1}, 9, 84, 58, 50, 112, 4, "drone", "hold", "chime", "sparse", 1},
  {"tidal", "TIDAL", "slow swell with a soft heart", 62, 74, {"dorian", "mixo", "major"}, "heart", 1, 4, {"Bare Foot", "Celestun", "Night Chapel", "Old Piano", "Thin Voice"}, {1, 1, 0.5f, 0.7f, 0.4f, 0.8f}, 8, 66, 54, 40, 96, 4, "pulse", "hold", "chime", "sparse", 4},
  {"haze", "HAZE", "a tune heard through a wall", 70, 84, {"major", "lydian", "mixo"}, "soft", 0, 3, {"Soft Thumb", "Old Hacienda", "Sleepers", "Music Box", "Dusk Line"}, {1, 1, 0.5f, 1, 0.8f, 0.8f}, 4, 58, 48, 60, 88, 4, "walk", "hold", "sparkle", "sparse", 4},
  {"glass", "GLASS", "glass breathing on its own", 60, 76, {"major", "lydian", "penta"}, "none", 3, 3, {"Deep Well", "Morning Glass", "Copal", "Rain on Tile", "Tape Flute"}, {0.6f, 1, 0.4f, 0.9f, 0.4f, 0.9f}, 10, 60, 50, 30, 108, 4, "drone", "hold", "sparkle", "sparse", 1},
  {"pulse", "PULSE", "the same two chords, for hours", 82, 96, {"dorian", "aeolian", "mixo"}, "heart", 6, 3, {"Slow Engine", "Pink Salt", "Copal", "Wood Bar", "Toy Reed"}, {1, 1, 0.4f, 0.8f, 0.6f, 0.6f}, 3, 52, 44, 36, 84, 4, "pulse", "pulse", "arp", "sparse", 0},
  {"rust", "RUST", "machines left running", 58, 72, {"phrygian", "insen", "aeolian"}, "clank", 2, 6, {"Old Fridge", "Water Tank", "Under Water", "Small Gong", "Lonely Valve"}, {0.9f, 1, 0.5f, 0.6f, 0.25f, 1}, 11, 84, 70, 64, 118, 4, "drone", "hold", "chime", "sparse", 5},
  {"breath", "BREATH", "voices without words", 52, 64, {"aeolian", "dorian", "lydian"}, "none", 1, 0, {"Deep Well", "Ria", "Night Chapel", "Singing Cup", "Sine Bird"}, {0.6f, 0.8f, 1, 0.5f, 0.2f, 0.7f}, 9, 90, 56, 54, 118, 4, "drone", "hold", "chime", "sparse", 1},
  {"lullaby", "LULLABY", "small, close and a bit worn", 68, 82, {"major", "dorian", "aeolian"}, "none", 0, 2, {"Soft Thumb", "Hammock", "Sleepers", "Old Piano", "Warm Whistle"}, {1, 0.9f, 0.4f, 0.9f, 0.8f, 1}, 4, 54, 46, 70, 84, 2, "walk", "hold", "arp", "sparse", 4},
  {"orbit", "ORBIT", "patterns that never line up", 78, 92, {"dorian", "lydian", "mpenta"}, "tick", 4, 3, {"Bare Foot", "Still Water", "Copal", "Wood Bar", "Toy Reed"}, {0.9f, 0.9f, 0.3f, 1, 0.5f, 0.5f}, 3, 48, 46, 30, 84, 4, "pulse", "hold", "arp", "sparse", 3},
  {"abyss", "ABYSS", "very low, very slow", 46, 58, {"phrygian", "harmmin", "hira"}, "none", 1, 6, {"Ground Hum", "Low Ceiba", "Empty Church", "Church at Six", "Far Horn"}, {1, 1, 0.7f, 0.4f, 0.2f, 1}, 11, 100, 66, 60, 127, 4, "drone", "hold", "chime", "sparse", 2},
  {"chrome", "CHROME", "cold metal, no people", 54, 68, {"insen", "phrygian", "whole"}, "none", 5, 5, {"Ground Hum", "Grey Wire", "Bowed Rail", "Broken Bell", "Lonely Valve"}, {0.7f, 1, 0.6f, 0.6f, 0.2f, 1}, 10, 80, 62, 50, 120, 4, "drone", "hold", "chime", "sparse", 3},
  {"dawn", "DAWN", "light coming in", 62, 76, {"lydian", "major", "mixo"}, "none", 3, 4, {"Deep Well", "Sisal", "Morning Glass", "Felt Bell", "Warm Whistle"}, {0.8f, 1, 0.7f, 0.8f, 0.5f, 0.7f}, 8, 66, 52, 40, 104, 4, "drone", "hold", "sparkle", "sparse", 1},
  {"static", "STATIC", "fireflies and radio", 56, 70, {"whole", "hira", "insen"}, "none", 2, 5, {"Old Fridge", "Slow Halo", "Fireflies", "Seventh Cup", "Tape Flute"}, {0.5f, 0.8f, 1, 0.7f, 0.3f, 1}, 10, 74, 62, 70, 114, 4, "drone", "hold", "sparkle", "sparse", 2},
};
constexpr int NMOODS = sizeof(MOODS) / sizeof(MOODS[0]);

// ---- Space Tape: 12 modes like a classic three-head echo (heads bitmask + spring)
struct EchoMode { uint8_t heads, spring; };
static const EchoMode ECHO_MODES[12] = {{1, 0}, {2, 0}, {4, 0}, {6, 0}, {1, 1}, {2, 1}, {4, 1}, {3, 1}, {6, 1}, {5, 1}, {7, 1}, {0, 1}};
static const float HEAD_RATIO[3] = {1.f, 1.94f, 2.9f};
static const float SYNC_DIVS[8] = {0.125f, 0.25f, 0.375f, 1.f / 3.f, 0.5f, 0.75f, 1.f, 1.5f};

// ---- live FX rack (filters and effects you can play)
static const char* FX_NAMES[16] = {"LADDER", "ACID", "MS", "HIGH SWEEP", "BAND", "VOWEL", "ENVELOPE", "NOTCH",
                                   "PHASER", "JET", "ENSEMBLE", "REPEAT", "DUST", "HALF-SPEED", "GATE", "METAL"};
constexpr int NFX = 16;

// ---- host parameters: 8 banks of 8 (the KeyLab / any controller shows them bank by bank)
enum Param {
  // 1 PERFORM
  P_DRIFT, P_HAZE, P_BLOOM, P_GRAVITY, P_AUTO, P_AUTO_AMT, P_ENERGY, P_FX_MIX,
  // 2 SPACE TAPE
  P_ST_MODE, P_ST_RATE, P_ST_INT, P_ST_ECHO, P_ST_REVERB, P_ST_BASS, P_ST_TREBLE, P_ST_INPUT,
  // 3 TAPE + COSMOS
  P_ST_WOW, P_ST_FLUTTER, P_ST_AGE, P_ST_ON, P_COS_SIZE, P_COS_DAMP, P_COS_PRE, P_COS_VOL,
  // 4..6 MIX
  P_VOL1, P_VOL2, P_VOL3, P_VOL4, P_VOL5, P_VOL6, P_VOL7, P_VOL8,
  P_ECH1, P_ECH2, P_ECH3, P_ECH4, P_ECH5, P_ECH6, P_ECH7, P_ECH8,
  P_REV1, P_REV2, P_REV3, P_REV4, P_REV5, P_REV6, P_REV7, P_REV8,
  // 7 SOUND (selected track)
  P_S_CUT, P_S_RES, P_S_ATT, P_S_REL, P_S_WARBLE, P_S_DRIVE, P_S_LEVEL, P_S_ENV,
  // 8 FX + SCENE
  P_FX_TYPE, P_FX_X, P_FX_Y, P_FX_ON, P_SCENE, P_MOOD, P_CHAOS, P_SWING,
  // not in banks (still automatable)
  P_MASTER, P_ST_SYNC, P_ST_DIV, P_ST_FREEZE, P_IN_FILTER, P_IN_RES, P_IN_DRIVE, P_IN_MOTION, P_TRACK, P_KEYMODE, P_TUNING,
  P_COUNT
};
struct ParamMeta { const char* name; float def; int steps; };   // def 0..1, steps>0 = stepped
static const ParamMeta PARAMS[P_COUNT] = {
  {"Drift", .24f, 0}, {"Haze", .08f, 0}, {"Bloom", .5f, 0}, {"Gravity", .5f, 0}, {"Auto", 0, 2}, {"Auto Amount", .4f, 0}, {"Energy", .6f, 0}, {"FX Mix", 1, 0},
  {"Tape Mode", 8 / 11.f, 12}, {"Repeat Rate", .55f, 0}, {"Intensity", .47f, 0}, {"Echo Volume", .72f, 0}, {"Reverb Volume", .44f, 0}, {"Tape Bass", .5f, 0}, {"Tape Treble", .47f, 0}, {"Input Volume", .5f, 0},
  {"Wow", .32f, 0}, {"Flutter", .24f, 0}, {"Tape Age", .47f, 0}, {"Echo On", 1, 2}, {"Cosmos Size", .79f, 0}, {"Cosmos Damp", .47f, 0}, {"Cosmos Pre", .24f, 0}, {"Cosmos Volume", .72f, 0},
  {"Drums Vol", .82f, 0}, {"Bass Vol", .79f, 0}, {"Pad Vol", .72f, 0}, {"Voice Vol", .66f, 0}, {"Bells Vol", .66f, 0}, {"Lead Vol", .66f, 0}, {"Texture Vol", .63f, 0}, {"Input Vol", .79f, 0},
  {"Drums Echo", .08f, 0}, {"Bass Echo", .08f, 0}, {"Pad Echo", .24f, 0}, {"Voice Echo", .31f, 0}, {"Bells Echo", .5f, 0}, {"Lead Echo", .44f, 0}, {"Texture Echo", .16f, 0}, {"Input Echo", .55f, 0},
  {"Drums Cosmos", .16f, 0}, {"Bass Cosmos", .16f, 0}, {"Pad Cosmos", .55f, 0}, {"Voice Cosmos", .63f, 0}, {"Bells Cosmos", .55f, 0}, {"Lead Cosmos", .47f, 0}, {"Texture Cosmos", .47f, 0}, {"Input Cosmos", .39f, 0},
  {"Cutoff", .5f, 0}, {"Resonance", .5f, 0}, {"Attack", .5f, 0}, {"Release", .5f, 0}, {"Warble", .5f, 0}, {"Drive", .5f, 0}, {"Level", .5f, 0}, {"Filter Env", .5f, 0},
  {"FX Type", 0, NFX}, {"FX X", .5f, 0}, {"FX Y", .5f, 0}, {"FX On", 0, 2}, {"Scene", 0, 8}, {"Mood", 1.f / (NMOODS - 1), NMOODS}, {"Chaos", .31f, 0}, {"Swing", 0, 0},
  {"Master", .8f, 0}, {"Tape Sync", 0, 2}, {"Tape Division", 4 / 7.f, 8}, {"Tape Freeze", 0, 2}, {"Input Filter", 1, 0}, {"Input Reso", .1f, 0}, {"Input Drive", .1f, 0}, {"Input Motion", 0, 0}, {"Track", 2 / 7.f, 8}, {"Key Follow", 1, 3}, {"Tuning", 0, NTUNE},
};

} // namespace andro
