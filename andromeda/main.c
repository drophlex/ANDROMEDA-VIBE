/* SPDX-License-Identifier: AGPL-3.0-or-later
 * ANDROMEDA – an ambient instrument, as a native Vibe for VIBE FM (VIBE FM SDK 28).
 * DARK FUNK DURCAL DESIGN · CREATED AT POLARIS SOUND LAB · MÉRIDA, YUCATÁN, MÉXICO
 * Instagram @polaris.sound.lab · YouTube PolarisSoundLab · donate: PayPal drophlex@gmail.com
 *
 * The engine of the web version, the plug-in and the FM-1 (engine/, unchanged but for a MIDI-out tap): eight parts (drums,
 * bass, pad, voice, bells, lead, texture, input), 13 moods that write a whole piece in key, scenes A–H and song mode, the
 * MUSE (AUTO) that keeps writing from your pattern, the SPACE TAPE (a three-head tape echo with a spring), the COSMOS hall
 * and 16 live FX.
 * What the FM-1 could not: the 480 x 320 screen (the tape machine, drawn moving; the sky, drawn from the music), 16 pads
 * (scenes + live moves, or the steps), the four knobs + A / B / DATA, IN 1 / IN 2 through the tape and the hall, MIDI out
 * (every part on its own channel, sample-exact) and MIDI clock, CV / gate, the DAW's song position, the stage, the Editor.
 *
 * Two flows (VIBE_PARALLEL_AUDIO): the audio flow owns the engine. The control flow sends it every change through ONE
 * ring of commands (one writer, one reader) and reads back what the engine shows (floats, bytes – for the screen only).
 */
#include "vibe.h"
#include "vibe_dsp.h"
#include "vibe_gfx.h"
#include "andro_engine.h"
size_t strlen(const char *s);
char *strcpy(char *d, const char *s);
int strcmp(const char *a, const char *b);

VIBE_PARALLEL_AUDIO

#define VERSION "1.0"
#define C_BG     0x07060F
#define C_PANEL  0x14122A
#define C_LINE   0x2A2648
#define C_DIM    0x7C78A6
#define C_TXT    0xEDEBFF
#define C_GOLD   0xFFC76A
#define C_ROSE   0xFF7AA8
#define C_SKY    0x7AD8FF
#define C_VIOLET 0xA98BFF
#define C_MINT   0x7CF2C4
#define C_RED    0xFF4A5E

/* ---------------------------------------------------------------------------------------------- the parameters */
/* the engine's P_COUNT (0..1 each), then the Vibe's own, then the mixer (SDK 11) */
enum { X_MIDIOUT = P_COUNT, X_INPUT, X_CVSRC, MIX0, MIX_SEL = MIX0 + 16, NPAR };
static vibe_param PL[NPAR];
static const char *GR[NPAR];
static char IDS[NPAR][24];
static float rep[NPAR];                    /* the control flow's truth: what it last set or reported */
static const char *const TRK[8] = { "DRUMS", "BASS", "PAD", "VOICE", "BELLS", "LEAD", "TEXTURE", "INPUT" };
static const uint32_t TRK_COL[8] = { 0xFF8A5C, 0xFFC76A, 0xA98BFF, 0xFF7AA8, 0x7AD8FF, 0x7CF2C4, 0xB8B0D8, 0xE8E8E8 };
static const char *const NN[12] = { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" };
static const char *const CH_ONOFF[] = { "OFF", "ON" };
static const char *const CH_MIDI[] = { "OFF", "A CHANNEL A PART", "ALL ON CH 1" };
static const char *const CH_KEY[] = { "RAW", "SNAP", "SHIFT" };
static const char *const CH_SCENE[] = { "A", "B", "C", "D", "E", "F", "G", "H" };
static const char *const CH_TAPE[] = { "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12" };
static const char *const CH_DIV[] = { "1/32", "1/16", "3/32", "1/12", "1/8", "3/16", "1/4", "3/8" };
static const char *CH_MOOD[16], *CH_FX[16];
static const char *const MIX_NAMES[16] = { "Drums Level", "Bass Level", "Pad Level", "Voice Level", "Bells Level", "Lead Level", "Texture Level", "Input Level",
  "Drums Mute", "Bass Mute", "Pad Mute", "Voice Mute", "Bells Mute", "Lead Mute", "Texture Mute", "Input Mute" };

static const char *grp(int i)
{
  if (i <= P_FX_MIX) return "PLAY \xC2\xB7 SKY";
  if (i <= P_ST_INPUT || (i >= P_ST_WOW && i <= P_ST_ON) || i == P_ST_SYNC || i == P_ST_DIV || i == P_ST_FREEZE) return "TAPE \xC2\xB7 SPACE TAPE";
  if (i <= P_COS_VOL) return "TAPE \xC2\xB7 COSMOS";
  if (i <= P_VOL8) return "MIX \xC2\xB7 LEVELS";
  if (i <= P_ECH8) return "MIX \xC2\xB7 ECHO SENDS";
  if (i <= P_REV8) return "MIX \xC2\xB7 COSMOS SENDS";
  if (i <= P_S_ENV) return "SOUND \xC2\xB7 VOICE";
  if (i <= P_FX_ON) return "FX \xC2\xB7 LIVE FX";
  if (i <= P_SWING) return "PLAY \xC2\xB7 SCENE & MOOD";
  if (i == P_MASTER) return "PLAY \xC2\xB7 SKY";
  if (i <= P_IN_MOTION) return "FX \xC2\xB7 INPUT";
  return "SOUND \xC2\xB7 VOICE";
}
static void params_build(void)
{
  for (int i = 0; i < andro_nmoods() && i < 16; i++) CH_MOOD[i] = andro_mood_name(i);
  for (int i = 0; i < 16; i++) CH_FX[i] = andro_fx_name(i);
  for (int i = 0; i < P_COUNT; i++) {
    const char *n = andro_param_name(i); int j = 0;
    for (; n[j] && j < 22; j++) { char c = n[j]; IDS[i][j] = c >= 'A' && c <= 'Z' ? (char)(c + 32) : c == ' ' || c == '-' ? '_' : c; }
    IDS[i][j] = 0;
    vibe_param *p = &PL[i]; int st = andro_param_steps(i);
    p->id = IDS[i]; p->name = n; p->min = 0; p->max = 1; p->def = andro_param_def(i); p->unit = ""; p->steps = st; p->choices = st == 2 ? CH_ONOFF : 0;
    GR[i] = grp(i);
  }
  PL[P_ST_MODE].choices = CH_TAPE; PL[P_FX_TYPE].choices = CH_FX; PL[P_SCENE].choices = CH_SCENE; PL[P_MOOD].choices = CH_MOOD;
  PL[P_ST_DIV].choices = CH_DIV; PL[P_TRACK].choices = TRK; PL[P_KEYMODE].choices = CH_KEY;
  static const vibe_param X[3] = {
    { "midi_out", "MIDI Out", 0, 2, 1, "", 3, CH_MIDI },
    { "audio_in", "Audio In", 0, 1, 0, "", 2, CH_ONOFF },
    { "cv_track", "CV / Gate Part", 1, 5, 1, "", 5, 0 },
  };
  for (int i = 0; i < 3; i++) { PL[X_MIDIOUT + i] = X[i]; GR[X_MIDIOUT + i] = "MIX \xC2\xB7 OUT"; }
  for (int k = 0; k < 8; k++) {
    static char lid[8][16], mid[8][16];
    strcpy(lid[k], "mix_0_level"); lid[k][4] = (char)('1' + k); strcpy(mid[k], "mix_0_mute"); mid[k][4] = (char)('1' + k);
    vibe_param a = { lid[k], MIX_NAMES[k], 0, 1, andro_param_def(P_VOL1 + k), "", 0, 0 };
    vibe_param b = { mid[k], MIX_NAMES[8 + k], 0, 1, 0, "", 2, CH_ONOFF };
    PL[MIX0 + k] = a; PL[MIX0 + 8 + k] = b; GR[MIX0 + k] = GR[MIX0 + 8 + k] = "MIX \xC2\xB7 MIXER";
  }
  vibe_param s = { "mix_select", "Selected Part", 1, 8, 3, "", 8, 0 }; PL[MIX_SEL] = s; GR[MIX_SEL] = "MIX \xC2\xB7 MIXER";
  for (int i = 0; i < NPAR; i++) rep[i] = PL[i].def;
}

/* ---------------------------------------------------------------------------------------------- shared between the flows */
typedef struct { int op, a[10]; } cmd_t;
static cmd_t CQ[512];
static volatile int cq_w, cq_r;
static volatile int midi_mode = 1, in_on, cv_tr = 1, a_playing, a_host, run_req, run_want;
static volatile float a_bpm = 84;
static float SR;
static int cmdv(int op, const int *a, int n)
{
  int w = cq_w, nx = (w + 1) & 511; if (nx == cq_r) return 0;        /* full: dropped (never seen at human speed) */
  CQ[w].op = op; for (int i = 0; i < 10; i++) CQ[w].a[i] = i < n ? a[i] : 0;
  VIBE_RELEASE(); cq_w = nx; return 1;
}
static void cmd0(int op) { cmdv(op, 0, 0); }
static void cmd1(int op, int a) { cmdv(op, &a, 1); }
static void cmd2(int op, int a, int b) { int x[2] = { a, b }; cmdv(op, x, 2); }
static void cmd3(int op, int a, int b, int c) { int x[3] = { a, b, c }; cmdv(op, x, 3); }

/* ---------------------------------------------------------------------------------------------- the control flow */
static int page, shift, help, about, rec, sel = 0, seq_lane = 0, seq_view = 0;
static int last_proj = -1, save_due; static uint64_t save_at;
static int pstep(int i) { int n = PL[i].steps; return n > 1 ? (int)(rep[i] * (n - 1) + 0.5f) : 0; }
static int track(void) { return pstep(P_TRACK); }
static void mark_save(void) { save_due = 1; save_at = vibe_frames() + (uint64_t)(SR * 3); }

static void setv(int i, float v)        /* the control flow sets a value: the engine, the host */
{
  v = vd_clamp(v, PL[i].min, PL[i].max);
  if (PL[i].steps > 1) { float st = (PL[i].max - PL[i].min) / (float)(PL[i].steps - 1); v = PL[i].min + (float)(int)((v - PL[i].min) / st + 0.5f) * st; }
  rep[i] = v; vibe_param_set(i, v);
  if (i < P_COUNT) { cmd2(C_PARAM, i, (int)(v * 1000000.0f)); if (i >= P_VOL1 && i <= P_VOL8) { rep[MIX0 + i - P_VOL1] = v; vibe_param_set(MIX0 + i - P_VOL1, v); } if (i == P_TRACK) { rep[MIX_SEL] = (float)(track() + 1); vibe_param_set(MIX_SEL, rep[MIX_SEL]); } }
  else if (i == X_MIDIOUT) midi_mode = (int)v;
  else if (i == X_INPUT) { in_on = v > 0.5f; if (in_on) vibe_request(VIBE_REQ_AUDIO_INPUT); }
  else if (i == X_CVSRC) cv_tr = (int)v;
  else if (i >= MIX0 && i < MIX0 + 8) { rep[P_VOL1 + i - MIX0] = v; vibe_param_set(P_VOL1 + i - MIX0, v); cmd2(C_PARAM, P_VOL1 + i - MIX0, (int)(v * 1000000.0f)); }
  else if (i >= MIX0 + 8 && i < MIX0 + 16) cmd3(C_MUTE, andro_cur_scene(), i - MIX0 - 8, v > 0.5f);
  else if (i == MIX_SEL) { rep[P_TRACK] = ((int)v - 1) / 7.0f; vibe_param_set(P_TRACK, rep[P_TRACK]); cmd2(C_PARAM, P_TRACK, (int)(rep[P_TRACK] * 1000000.0f)); }
  mark_save();
}
static void stepv(int i, int d) { int n = PL[i].steps; if (n > 1) setv(i, PL[i].min + (float)((pstep(i) + d + n * 64) % n) * (PL[i].max - PL[i].min) / (float)(n - 1)); }
static void togglev(int i) { setv(i, rep[i] > 0.5f ? 0 : 1); }
static void sync_from_engine(void)       /* the engine changed values itself (a mood, ALIGN): tell the host – only when every command is in */
{
  if (cq_r != cq_w) return;
  VIBE_ACQUIRE();
  for (int i = 0; i < P_COUNT; i++) { float v = andro_param_get(i); if (vd_absf(v - rep[i]) > 0.0005f) { rep[i] = v; vibe_param_set(i, v); if (i >= P_VOL1 && i <= P_VOL8) { rep[MIX0 + i - P_VOL1] = v; vibe_param_set(MIX0 + i - P_VOL1, v); } } }
  int cs = andro_cur_scene();
  for (int k = 0; k < 8; k++) { float m = (float)andro_mute(cs, k); if (m != rep[MIX0 + 8 + k]) { rep[MIX0 + 8 + k] = m; vibe_param_set(MIX0 + 8 + k, m); } }
  float sp = (float)(track() + 1); if (sp != rep[MIX_SEL]) { rep[MIX_SEL] = sp; vibe_param_set(MIX_SEL, sp); }
}

/* the sequencer, on the selected part */
static void step_edit(int q, int field, int d)   /* field: 0 on/off, 1 deg, 2 vel, 3 prob, 4 gate, 5 oct, 6 rat */
{
  int s = andro_cur_scene(), tr = track(), v[10];
  if (andro_track_kind(tr) == 0) {
    int w[4]; andro_dstep_full(s, seq_lane, q, w);
    if (field == 0) w[0] = !w[0];
    if (field == 2) { w[1] += d * 4; w[0] = 1; } if (field == 3) w[2] += d * 6; if (field == 6) w[3] += d;
    w[1] = w[1] < 1 ? 1 : w[1] > 127 ? 127 : w[1]; w[2] = w[2] < 0 ? 0 : w[2] > 127 ? 127 : w[2]; w[3] = w[3] < 1 ? 1 : w[3] > 4 ? 4 : w[3];
    int a[7] = { s, seq_lane, q, w[0], w[1], w[2], w[3] }; cmdv(C_DSTEP, a, 7);
  } else {
    andro_step_full(s, tr, q, v);
    if (field == 0) v[0] = !v[0];
    if (field == 1) { v[1] += d; v[0] = 1; } if (field == 2) v[2] += d * 4; if (field == 3) v[3] += d * 6; if (field == 4) v[4] += d; if (field == 5) v[5] += d; if (field == 6) v[6] += d;
    v[1] = v[1] < -21 ? -21 : v[1] > 28 ? 28 : v[1]; v[2] = v[2] < 1 ? 1 : v[2] > 127 ? 127 : v[2]; v[3] = v[3] < 0 ? 0 : v[3] > 127 ? 127 : v[3];
    v[4] = v[4] < 1 ? 1 : v[4] > 128 ? 128 : v[4]; v[5] = v[5] < -2 ? -2 : v[5] > 2 ? 2 : v[5]; v[6] = v[6] < 1 ? 1 : v[6] > 4 ? 4 : v[6];
    int a[10] = { s, tr, q, v[0], v[1], v[2], v[3], v[4], v[5], v[6] }; cmdv(C_STEP, a, 10);
  }
  mark_save();
}
static void track_edit(int field, int d)   /* 0 len, 1 rate, 2 dir, 5 oct */
{
  int s = andro_cur_scene(), tr = track(), t[6]; andro_track_full(s, tr, t);
  t[field] += d; t[0] = t[0] < 1 ? 1 : t[0] > 32 ? 32 : t[0]; t[1] = t[1] < 0 ? 0 : t[1] > 4 ? 4 : t[1]; t[2] = (t[2] + 5) % 5; t[5] = t[5] < -2 ? -2 : t[5] > 2 ? 2 : t[5];
  int a[8] = { s, tr, t[0], t[1], t[2], t[3], t[4], t[5] }; cmdv(C_TRACK, a, 8);
  if (sel >= t[0]) sel = t[0] - 1;
  mark_save();
}
static void sound_step(int d)              /* B: the part's sound – a preset, the kit, the texture */
{
  int tr = track(), k = andro_track_kind(tr);
  if (k == 1) { int n = andro_preset_count(); cmd2(C_PRESET, tr, (andro_preset_of(tr) + d + n * 8) % n); }
  else if (k == 0) cmd1(C_KIT, (andro_kit() + d + 70) % 7);
  else if (k == 2) cmd1(C_TEX_TYPE, (andro_tex() + d + 70) % 7);
  mark_save();
}
static void mood_step(int d) { int n = andro_nmoods(); setv(P_MOOD, (float)((pstep(P_MOOD) + d + n * 4) % n) / (float)(n - 1)); }
static void play_toggle(void) { run_want = !a_playing; VIBE_RELEASE(); run_req++; }

/* ---------------------------------------------------------------------------------------------- pages */
enum { PG_PLAY, PG_SOUND, PG_TAPE, PG_FX, PG_MIX, PG_SEQ };
static const char *const PG_NAME[6] = { "PLAY", "SOUND", "TAPE", "FX", "MIX", "SEQ" };
static const uint32_t PG_COL[6] = { C_GOLD, C_ROSE, 0xFF9A5C, C_VIOLET, C_SKY, C_MINT };
/* knobs: >= 0 a parameter; -1.. the selected part's (mix), -10.. the selected step's */
#define K_VOL -1
#define K_ECH -2
#define K_REV -3
#define K_DEG -10
#define K_VEL -11
#define K_PROB -12
#define K_GATE -13
#define K_OCT -14
#define K_RAT -15
#define K_LEN -16
#define K_RATE -17
#define K_DIR -18
#define K_TOCT -19
static const int KNOB[6][8] = {
  { P_DRIFT, P_HAZE, P_BLOOM, P_GRAVITY, P_ENERGY, P_AUTO_AMT, P_CHAOS, P_MASTER },
  { P_S_CUT, P_S_RES, P_S_ATT, P_S_REL, P_S_WARBLE, P_S_DRIVE, P_S_LEVEL, P_S_ENV },
  { P_ST_MODE, P_ST_RATE, P_ST_INT, P_ST_ECHO, P_ST_WOW, P_ST_FLUTTER, P_ST_AGE, P_ST_REVERB },
  { P_FX_TYPE, P_FX_X, P_FX_Y, P_FX_MIX, P_COS_SIZE, P_COS_DAMP, P_COS_PRE, P_COS_VOL },
  { K_VOL, K_ECH, K_REV, P_SWING, P_IN_FILTER, P_IN_RES, P_IN_DRIVE, P_ST_INPUT },
  { K_DEG, K_VEL, K_OCT, K_PROB, K_GATE, K_RAT, K_LEN, K_RATE },
};
static const char *const SOFT[6][6] = {
  { "ALIGN", "SONG", "AUTO", "MOOD <", "MOOD >", "NOVA" },
  { "PART <", "PART >", "SOUND <", "SOUND >", "NEW", "VARY" },
  { "ECHO", "FREEZE", "SPIN >", "SPIN <", "KICK", "SYNC" },
  { "FX ON", "FX <", "FX >", "ECLIPSE", "STOP", "INPUT" },
  { "PART <", "PART >", "MUTE", "KEYS", "MIDI", "SONG" },
  { "PART <", "PART >", "STEP", "VIEW", "NEW", "RETURN" },
};
static int soft_lit(int f)
{
  const float *t = andro_tele();
  switch (page) {
  case PG_PLAY: return f == 1 ? andro_song_on() : f == 2 ? rep[P_AUTO] > 0.5f : 0;
  case PG_TAPE: return f == 0 ? rep[P_ST_ON] > 0.5f : f == 1 ? t[37] > 0.5f : f == 5 ? rep[P_ST_SYNC] > 0.5f : 0;
  case PG_FX: return f == 0 ? rep[P_FX_ON] > 0.5f : f == 3 ? t[38] > 0.5f : f == 5 ? in_on : 0;
  case PG_MIX: return f == 2 ? andro_mute(andro_cur_scene(), track()) : f == 3 ? pstep(P_KEYMODE) > 0 : f == 4 ? midi_mode > 0 : f == 5 ? andro_song_on() : 0;
  case PG_SEQ: { int v[7], w[4], s = andro_cur_scene(), tr = track(); if (f != 2) return 0; if (andro_track_kind(tr) == 0) { andro_dstep_full(s, seq_lane, sel, w); return w[0]; } andro_step_full(s, tr, sel, v); return v[0]; }
  }
  return 0;
}
static void soft_press(int f, int down)
{
  if (page == PG_FX && f == 3) { cmd2(C_PERF, PERF_ECLIPSE, down); return; }     /* held */
  if (page == PG_FX && f == 4) { cmd2(C_PERF, PERF_STOP, down); return; }        /* tape stop: held */
  if (!down) return;
  int tr = track();
  switch (page) {
  case PG_PLAY:
    if (f == 0) cmd2(C_PERF, PERF_ALIGN, 1);
    if (f == 1) { if (shift) cmd1(C_SONG_ON, !andro_song_on()); else cmd2(C_PERF, PERF_ALIGN_SONG, 1); }
    if (f == 2) togglev(P_AUTO);
    if (f == 3) mood_step(-1);
    if (f == 4) mood_step(1);
    if (f == 5) cmd2(C_PERF, PERF_NOVA, 1);
    mark_save(); break;
  case PG_SOUND:
    if (f == 0) stepv(P_TRACK, -1); if (f == 1) stepv(P_TRACK, 1);
    if (f == 2) sound_step(-1); if (f == 3) sound_step(1);
    if (f == 4) cmd1(C_GEN_TRACK, tr);
    if (f == 5) cmd2(C_MUTATE, tr, 70);
    mark_save(); break;
  case PG_TAPE:
    if (f == 0) togglev(P_ST_ON); if (f == 1) cmd2(C_PERF, PERF_FREEZE, 1);
    if (f == 2) cmd2(C_PERF, PERF_SPIN, 1); if (f == 3) cmd2(C_PERF, PERF_SPIN_BACK, 1);
    if (f == 4) cmd2(C_PERF, PERF_KICK, 1); if (f == 5) togglev(P_ST_SYNC);
    break;
  case PG_FX:
    if (f == 0) togglev(P_FX_ON); if (f == 1) stepv(P_FX_TYPE, -1); if (f == 2) stepv(P_FX_TYPE, 1);
    if (f == 5) togglev(X_INPUT);
    break;
  case PG_MIX:
    if (f == 0) stepv(P_TRACK, -1); if (f == 1) stepv(P_TRACK, 1);
    if (f == 2) cmd3(C_MUTE, andro_cur_scene(), tr, !andro_mute(andro_cur_scene(), tr));
    if (f == 3) stepv(P_KEYMODE, 1);
    if (f == 4) setv(X_MIDIOUT, (float)((midi_mode + 1) % 3));
    if (f == 5) cmd1(C_SONG_ON, !andro_song_on());
    mark_save(); break;
  case PG_SEQ:
    if (f == 0) { stepv(P_TRACK, -1); sel = 0; } if (f == 1) { stepv(P_TRACK, 1); sel = 0; }
    if (f == 2) step_edit(sel, 0, 0);
    if (f == 3) { int t[6]; andro_track_full(andro_cur_scene(), tr, t); seq_view = (seq_view + 1) % ((t[0] + 15) / 16); sel = seq_view * 16 + sel % 16; if (sel >= t[0]) sel = t[0] - 1; }
    if (f == 4) cmd1(C_GEN_TRACK, tr);
    if (f == 5) cmd1(C_SEED_RETURN, andro_cur_scene());
    mark_save(); break;
  }
}
static float acc[8];
static int detents(int slot, float v) { acc[slot] += v; int d = (int)acc[slot]; acc[slot] -= (float)d; return d; }
static void knob(int k, float v)
{
  int slot = k + (shift ? 4 : 0), i = KNOB[page][slot], tr = track();
  if (i >= 0) {
    if (PL[i].steps > 1) { int d = detents(slot, v); if (d) stepv(i, d); return; }
    setv(i, rep[i] + v * 0.01f); return;
  }
  if (i == K_VOL) { setv(P_VOL1 + tr, rep[P_VOL1 + tr] + v * 0.01f); return; }
  if (i == K_ECH) { setv(P_ECH1 + tr, rep[P_ECH1 + tr] + v * 0.01f); return; }
  if (i == K_REV) { setv(P_REV1 + tr, rep[P_REV1 + tr] + v * 0.01f); return; }
  int d = detents(slot, v); if (!d) return;
  switch (i) {
  case K_DEG: step_edit(sel, 1, d); break; case K_VEL: step_edit(sel, 2, d); break; case K_PROB: step_edit(sel, 3, d); break;
  case K_GATE: step_edit(sel, 4, d); break; case K_OCT: step_edit(sel, 5, d); break; case K_RAT: step_edit(sel, 6, d); break;
  case K_LEN: track_edit(0, d); break; case K_RATE: track_edit(1, d); break; case K_DIR: track_edit(2, d); break; case K_TOCT: track_edit(5, d); break;
  }
}

/* ---------------------------------------------------------------------------------------------- storage */
static uint8_t PROJ[1 << 16];
#define PROJ_FILE "project.bin"
static void save_now(void)
{
  int n = andro_proj_write(PROJ, (int)sizeof PROJ);
  if (n > 0 && n <= (int)sizeof PROJ) vibe_store_write(PROJ_FILE, PROJ, n);
  static float ex[4]; ex[0] = (float)midi_mode; ex[1] = (float)in_on; ex[2] = (float)cv_tr; ex[3] = (float)page;
  vibe_store_write("vibe.bin", ex, (int)sizeof ex);
  save_due = 0;
}
static int load_saved(void)
{
  int n = vibe_store_read(PROJ_FILE, PROJ, (int)sizeof PROJ);
  if (n <= 0 || !andro_proj_read(PROJ, n)) return 0;
  float ex[4]; if (vibe_store_read("vibe.bin", ex, (int)sizeof ex) == (int)sizeof ex) {
    midi_mode = (int)vd_clamp(ex[0], 0, 2); in_on = ex[1] > 0.5f; cv_tr = (int)vd_clamp(ex[2], 1, 5); page = (int)vd_clamp(ex[3], 0, 5);
    rep[X_MIDIOUT] = (float)midi_mode; rep[X_INPUT] = (float)in_on; rep[X_CVSRC] = (float)cv_tr;
  }
  return 1;
}

/* ---------------------------------------------------------------------------------------------- init */
static uint16_t STAGE[960 * 540];
static int crv_env(const char *tab, const char *card, float *pts, int max)
{
  (void)tab; (void)card; int tr = track(); if (max < 32) return 0;
  float a = andro_patch_val(tr, 11) / 127.0f, d = andro_patch_val(tr, 12) / 127.0f, s = andro_patch_val(tr, 13) / 127.0f, r = andro_patch_val(tr, 14) / 127.0f;
  float tot = a + d + 0.4f + r + 0.001f; int n = 32;
  for (int i = 0; i < n; i++) { float t = (float)i / (n - 1) * tot, y;
    if (t < a) y = t / (a + 1e-4f); else if (t < a + d) y = 1 - (1 - s) * (t - a) / (d + 1e-4f); else if (t < a + d + 0.4f) y = s; else y = s * (1 - (t - a - d - 0.4f) / (r + 1e-4f));
    pts[i] = vd_clamp(y, 0, 1); }
  return n;
}
static const vibe_card CARDS[] = {
  { "SKY", 6, "DRIFT, HAZE, BLOOM, GRAVITY: the whole piece breathes with these four" },
  { "SCENE & MOOD", 6, "13 moods - ALIGN writes a scene, SONG a whole piece, always in key" },
  { "SPACE TAPE", 6, "three-head tape echo with spring: 12 modes, wow, flutter, age, freeze" }, { "COSMOS", 6, "the 8-line hall" },
  { "VOICE", 6, "the selected part's sound" }, { "LIVE FX", 6, "16 filters and effects that enter on the beat" },
  { "INPUT", 6, "IN 1 / IN 2 through its filter, the tape and the hall" }, { "MIXER", 12, 0 },
  { "LEVELS", 4, 0 }, { "ECHO SENDS", 4, 0 }, { "COSMOS SENDS", 4, 0 },
  { "OUT", 12, "DARK FUNK DURCAL DESIGN - POLARIS SOUND LAB, MERIDA - donate: PayPal drophlex@gmail.com" },
};
void vibe_on_init(float sample_rate)
{
  SR = sample_rate;
  andro_init(sample_rate);
  params_build();
  vibe_notes(VIBE_NOTES);
  vibe_params(PL, NPAR);
  vibe_param_groups(GR);
  vibe_editor_cards(CARDS, (int)(sizeof CARDS / sizeof CARDS[0]));
  vibe_editor_accent(C_GOLD);
  vibe_editor_tab_color("PLAY", C_GOLD); vibe_editor_tab_color("TAPE", 0xFF9A5C); vibe_editor_tab_color("SOUND", C_ROSE); vibe_editor_tab_color("FX", C_VIOLET); vibe_editor_tab_color("MIX", C_SKY);
  vibe_editor_control(P_FX_X, VIBE_CTL_XY_X); vibe_editor_control(P_FX_Y, VIBE_CTL_XY_Y);
  vibe_editor_control(P_MOOD, VIBE_CTL_MENU); vibe_editor_control(P_FX_TYPE, VIBE_CTL_MENU); vibe_editor_control(P_ST_MODE, VIBE_CTL_MENU); vibe_editor_control(P_TRACK, VIBE_CTL_MENU);
  vibe_editor_curve("VOICE", crv_env);
  vibe_editor_button("SCENE & MOOD", "ALIGN", 1); vibe_editor_button("SCENE & MOOD", "ALIGN SONG", 2); vibe_editor_button("SPACE TAPE", "FREEZE", 3); vibe_editor_button("SPACE TAPE", "SPIN", 4);
  vibe_param_help(P_DRIFT, "How much everything drifts: pitch wander, tape wow, the slow motion of the sky");
  vibe_param_help(P_HAZE, "A soft veil over the master: tape saturation and a gentle low-pass");
  vibe_param_help(P_BLOOM, "How far every part opens into the Space Tape and the Cosmos");
  vibe_param_help(P_GRAVITY, "Weight: the low end and the master's glue");
  vibe_param_help(P_AUTO, "The MUSE: the music keeps writing itself from YOUR pattern, in key and in time");
  vibe_param_help(X_INPUT, "IN 1 / IN 2 into the INPUT part: its filter, the tape and the hall (browser: asks for the microphone)");
  vibe_param_help(X_MIDIOUT, "Every part on its own channel (drums ch 10, bass 1, pad 2, voice 3, bells 4, lead 5) or all on channel 1");
  vibe_stage(STAGE, 960, 540, C_BG, 0);
  vf_mode(VF_ON_HOLD); vf_clicks(1);
  vibe_clock_out(1);
  if (!load_saved()) page = PG_PLAY;                    /* a first start: the engine already wrote a whole TIDAL piece */
  for (int i = 0; i < P_COUNT; i++) rep[i] = andro_param_get(i);
  for (int k = 0; k < 8; k++) rep[MIX0 + k] = rep[P_VOL1 + k];
  rep[MIX_SEL] = (float)(track() + 1);
  vibe_tempo_set(andro_bpm());
  if (in_on) vibe_request(VIBE_REQ_AUDIO_INPUT);
  vibe_label(VB_PLAY, "PLAY"); vibe_label(VB_STOP, "STOP"); vibe_label(VB_REC, "STEP");
  for (int k = 0; k < 6; k++) vibe_label(VB_K1 + k, PG_NAME[k]);
  last_proj = (int)andro_tele()[40];
}

/* ---------------------------------------------------------------------------------------------- events */
static const int PERF_PAD[8] = { PERF_FREEZE, PERF_STOP, PERF_SPIN, PERF_FILL, PERF_NOVA, PERF_ECLIPSE, PERF_KICK, -2 };
static void pad(int i, int down)
{
  if (page == PG_SEQ) {                         /* the steps of the view (drums: the lane on view) */
    if (!down) return; int t[6]; andro_track_full(andro_cur_scene(), track(), t);
    int q = seq_view * 16 + i; if (q >= t[0]) return;
    if (sel == q || !shift) step_edit(q, 0, 0); sel = q; return;
  }
  if (i < 8) {
    if (!down) return;
    if (page == PG_MIX) { cmd3(C_MUTE, andro_cur_scene(), i, !andro_mute(andro_cur_scene(), i)); mark_save(); return; }
    if (shift) cmd2(C_COPY_SCENE, andro_cur_scene(), i); else cmd1(C_QUEUE_SCENE, i);
    mark_save(); return;
  }
  int id = PERF_PAD[i - 8];
  if (id == -2) { if (down) togglev(P_FX_ON); return; }
  if (id == PERF_STOP || id == PERF_ECLIPSE) cmd2(C_PERF, id, down);
  else if (down) cmd2(C_PERF, id, 1);
}
static void stage_event(const vibe_event *e);
void vibe_on_event(const vibe_event *e)
{
  if (help || about) {
    if (e->type == VIBE_EV_BUTTON && e->down && (e->id == VB_HOME || e->id == VB_RETURN || e->id == VB_MENU)) { help = about = 0; return; }
    if (e->type != VIBE_EV_NOTE && e->type != VIBE_EV_PARAM && e->type != VIBE_EV_SAVE && e->type != VIBE_EV_TRANSPORT && e->type != VIBE_EV_MIDI) return;
  }
  int id, r = vf_event(e, &id);
  if (r != VF_NO) return;
  int tr = track();
  switch (e->type) {
  case VIBE_EV_NOTE: {
    int n = e->id, v = (int)(e->value * 127.0f); if (v < 1) v = 1;
    if (e->down && rec && andro_track_kind(tr) == 1) {      /* STEP: the key's scale degree into the selected step */
      int best = 0, bd = 99; for (int d = -14; d <= 21; d++) { int m = andro_scale_degree_to_midi(tr, d, 0), dd = m - n; if (dd < 0) dd = -dd; if (dd % 12 == 0 && dd < bd) { bd = dd; best = d; } }
      int s = andro_cur_scene(), w[7]; andro_step_full(s, tr, sel, w);
      int a[10] = { s, tr, sel, 1, best, v, w[3] ? w[3] : 127, w[4] ? w[4] : 4, 0, 1 }; cmdv(C_STEP, a, 10);
      int t[6]; andro_track_full(s, tr, t); sel = (sel + 1) % t[0]; seq_view = sel / 16; mark_save();
    }
    cmd3(C_NOTE, tr, n, e->down ? v : 0);
    break;
  }
  case VIBE_EV_PAD: pad(e->id, e->down); break;
  case VIBE_EV_ENCODER:
    if (e->id <= VE_4) knob(e->id, e->value);
    else if (e->id == VE_A) {
      if (page == PG_SEQ) { int t[6]; static float aa; aa += e->value; int dd = (int)aa; aa -= (float)dd; if (dd) { andro_track_full(andro_cur_scene(), tr, t); sel = (sel + dd + t[0] * 8) % t[0]; seq_view = sel / 16; } }
      else { static float aa; aa += e->value; int dd = (int)aa; aa -= (float)dd; if (dd) { if (shift) mood_step(dd); else stepv(P_TRACK, dd); } }
    }
    else if (e->id == VE_B) {
      static float bb; bb += e->value; int dd = (int)bb; bb -= (float)dd; if (!dd) break;
      if (page == PG_SEQ) { if (andro_track_kind(tr) == 0) seq_lane = (seq_lane + dd + 40) % 4; else step_edit(sel, 1, dd); }
      else if (shift) { float b = andro_bpm() + dd; cmd1(C_BPM10, (int)(vd_clamp(b, 30, 220) * 10)); }
      else sound_step(dd);
    }
    else if (e->id == VE_DATA) {
      static float dd0; dd0 += e->value; int dd = (int)dd0; dd0 -= (float)dd; if (!dd) break;
      cmd1(C_QUEUE_SCENE, (andro_cur_scene() + dd + 64) & 7);
    }
    break;
  case VIBE_EV_BUTTON:
    if (e->id == VB_SHIFT) { shift = e->down; break; }
    if (e->id >= VB_F1 && e->id <= VB_F6) { soft_press(e->id - VB_F1, e->down); break; }
    if (!e->down) break;
    if (e->id >= VB_K1 && e->id <= VB_K6) page = e->id - VB_K1;
    else if (e->id == VB_LEFT) page = (page + 5) % 6;
    else if (e->id == VB_RIGHT) page = (page + 1) % 6;
    else if (e->id == VB_PLAY) play_toggle();
    else if (e->id == VB_STOP) { run_want = 0; VIBE_RELEASE(); run_req++; if (shift) cmd1(C_SET_SCENE_NOW, 0); }
    else if (e->id == VB_REC) { rec = !rec; if (rec) page = PG_SEQ; }
    else if (e->id == VB_HOME) help = 1;
    else if (e->id == VB_MENU) about = 1;
    else if (e->id == VB_RETURN) { page = PG_PLAY; rec = 0; }
    else if (e->id == VB_ENTER || e->id == VB_DATA_PUSH) { if (page == PG_SEQ) step_edit(sel, 0, 0); else cmd2(C_PERF, PERF_ALIGN, 1); }
    else if (e->id == VB_OCT_DOWN) { int o = vibe_keys_octave_get(); if (o > 0) vibe_keys_octave(o - 1); }
    else if (e->id == VB_OCT_UP) { int o = vibe_keys_octave_get(); if (o < 7) vibe_keys_octave(o + 1); }
    break;
  case VIBE_EV_PARAM:
    if (e->id < NPAR) {
      int i = e->id; rep[i] = e->value;
      if (i < P_COUNT) { cmd2(C_PARAM, i, (int)(e->value * 1000000.0f)); if (i >= P_VOL1 && i <= P_VOL8) rep[MIX0 + i - P_VOL1] = e->value; }
      else if (i == X_MIDIOUT) midi_mode = (int)e->value;
      else if (i == X_INPUT) { in_on = e->value > 0.5f; if (in_on) vibe_request(VIBE_REQ_AUDIO_INPUT); }
      else if (i == X_CVSRC) cv_tr = (int)e->value;
      else if (i < MIX0 + 8) { rep[P_VOL1 + i - MIX0] = e->value; cmd2(C_PARAM, P_VOL1 + i - MIX0, (int)(e->value * 1000000.0f)); }
      else if (i < MIX0 + 16) cmd3(C_MUTE, andro_cur_scene(), i - MIX0 - 8, e->value > 0.5f);
      else if (i == MIX_SEL) { rep[P_TRACK] = ((int)e->value - 1) / 7.0f; cmd2(C_PARAM, P_TRACK, (int)(rep[P_TRACK] * 1000000.0f)); }
    }
    break;
  case VIBE_EV_MIDI: cmd3(C_MIDI, e->midi[0], e->midi[1], e->midi[2]); break;
  case VIBE_EV_EDITOR:
    if (e->id == 1) cmd2(C_PERF, PERF_ALIGN, 1); if (e->id == 2) cmd2(C_PERF, PERF_ALIGN_SONG, 1);
    if (e->id == 3) cmd2(C_PERF, PERF_FREEZE, 1); if (e->id == 4) cmd2(C_PERF, PERF_SPIN, 1);
    break;
  case VIBE_EV_PEDAL: if (e->id == VIBE_PEDAL_SWITCH && e->down) cmd2(C_PERF, PERF_FREEZE, 1); break;
  case VIBE_EV_TOUCH:
    if (e->id == VIBE_TOUCH_DOWN && VIBE_TOUCH_Y(e) < 34) { int p = VIBE_TOUCH_X(e) / 80; if (p >= 0 && p < 6) page = p; }
    else if (e->id == VIBE_TOUCH_DOWN && page == PG_SEQ && VIBE_TOUCH_Y(e) >= 70 && VIBE_TOUCH_Y(e) < 176) { int i = (VIBE_TOUCH_X(e) - 16) / 28; if (i >= 0 && i < 16) pad(i, 1); }
    break;
  case VIBE_EV_STAGE: stage_event(e); break;
  case VIBE_EV_SAVE: save_now(); break;
  default: break;
  }
}

/* ---------------------------------------------------------------------------------------------- the audio flow */
static int run_done, host_was, gate_note = -1;
static int any_on[16];
void vibe_on_audio(const float *in, float *l, float *r, int n)
{
  /* every command, in order */
  while (cq_r != cq_w) { VIBE_ACQUIRE(); cmd_t c = CQ[cq_r]; cq_r = (cq_r + 1) & 511;
    if (c.op == C_PLAY && andro_playing()) continue;
    andro_cmd(c.op, c.a);
    if (c.op == C_PLAY) vibe_transport_out(1); }
  /* PLAY / STOP: ANDROMEDA's own, as in XO – the DAW's tempo and position, never its start or stop */
  int rq = run_req;
  if (rq != run_done) { VIBE_ACQUIRE(); run_done = rq;
    if (run_want && !andro_playing()) { andro_cmd(C_PLAY, 0); vibe_transport_out(1); }
    else if (!run_want && andro_playing()) { andro_cmd(C_STOP, 0); vibe_transport_out(0);
      for (int ch = 0; ch < 16; ch++) if (any_on[ch]) { vibe_midi_send(0xB0 | ch, 123, 0); any_on[ch] = 0; }
      vibe_gate_out(0); gate_note = -1; } }
  const vibe_transport_info *tp = vibe_transport();
  int hs = tp->has && tp->bpm > 0;
  andro_host(tp->has && tp->playing, tp->bpm, tp->beat, hs);
  if (host_was && !hs) andro_host(0, 0, 0, 0);
  host_was = hs; a_host = hs;
  andro_midi_mode(midi_mode);
  const float *i1 = in_on ? in : 0, *i2 = in_on ? vibe_input(1) : 0;
  andro_process(i1, i2 ? i2 : i1, l, r, n);
  for (int i = 0; i < n; i++) { l[i] = vd_clamp(l[i], -1, 1); r[i] = vd_clamp(r[i], -1, 1); }
  /* MIDI out (sample-exact) and CV / gate from the chosen part */
  int ne = andro_nmo(), ct = cv_tr;
  for (int k = 0; k < ne; k++) {
    int at; uint8_t st, d1, d2; andro_mo(k, &at, &st, &d1, &d2); if (at >= n) at = n - 1; if (at < 0) at = 0;
    vibe_midi_send_at(st, d1, d2, at); if ((st & 0xF0) == 0x90) any_on[st & 15] = 1;
    int ch = st & 15, part = midi_mode == 2 ? -1 : ch == 9 ? 0 : ch + 1;
    if (part == ct || midi_mode == 2) {
      if ((st & 0xF0) == 0x90 && d2) { vibe_cv_out(vd_clamp((d1 - 24) / 12.0f, 0, 5)); vibe_gate_out(1); gate_note = d1; }
      else if ((st & 0xF0) == 0x80 && d1 == gate_note) { vibe_gate_out(0); gate_note = -1; }
    }
  }
  andro_clear_mo();
  const float *t = andro_tele(); a_playing = t[0] > 0.5f; a_bpm = t[1];
}

/* ---------------------------------------------------------------------------------------------- drawing helpers */
static void text_es(const char *u, int x, int y, int font, uint32_t c, int align)   /* É Á Í Ó drawn as the letter + its accent */
{
  char plain[128]; int acc[8], na = 0, j = 0;
  for (int i = 0; u[i] && j < 127; i++) {
    unsigned char a = (unsigned char)u[i], b = (unsigned char)u[i + 1];
    if (a == 0xC3 && (b == 0x89 || b == 0x81 || b == 0x8D || b == 0x93)) { if (na < 8) acc[na++] = j; plain[j++] = b == 0x89 ? 'E' : b == 0x81 ? 'A' : b == 0x8D ? 'I' : 'O'; i++; }
    else plain[j++] = (char)a;
  }
  plain[j] = 0;
  int w = vg_text_width(plain, font), x0 = align == VG_CENTER ? x - w / 2 : align == VG_RIGHT ? x - w : x;
  vg_text(plain, x0, y, font, c, VG_LEFT);
  int big = (font & VG_X2) ? 2 : 1;
  for (int k = 0; k < na; k++) {
    char pre[128]; for (int i = 0; i < acc[k]; i++) pre[i] = plain[i]; pre[acc[k]] = 0;
    char one[2] = { plain[acc[k]], 0 };
    float cx = (float)(x0 + (acc[k] ? vg_text_width(pre, font) : 0)) + vg_text_width(one, font) * 0.55f;
    vg_line(cx - 1.0f * big, (float)y - 0.5f * big, cx + 2.5f * big, (float)y - 3.5f * big, 1.6f * big, c);
  }
}
static void cat(char *b, const char *s) { strcpy(b + strlen(b), s); }
static void pct(float v, char *b) { vg_itoa((int)(v * 100 + 0.5f), b); cat(b, "%"); }
static void fmtp(int i, char *b)
{
  float v = rep[i];
  if (i >= 0 && PL[i].choices && PL[i].steps > 1) { strcpy(b, PL[i].choices[pstep(i)]); return; }
  if (i == X_CVSRC || i == MIX_SEL) { strcpy(b, TRK[(int)v % 8]); return; }
  pct(v, b);
}
static void key_name(char *b) { strcpy(b, NN[andro_key()]); cat(b, " "); cat(b, andro_scale_name(andro_scale())); }
static float sky_t;                         /* the sky's own clock (the drawing's, never the music's) */

/* the sky: a slowly turning rose drawn from the chord, the music's level and its brightness – arte matemático */
static void draw_sky(int cx, int cy, float rad, int big)
{
  const float *t = andro_tele(); float lv = vd_clamp((t[11] + t[12]) * 1.6f, 0, 1), hi = vd_clamp(t[14] * 6, 0, 1);
  int deg = andro_chord_deg(); float k = 2.0f + (float)((deg % 7 + 7) % 7) * 0.5f, kk = 3.0f + (float)andro_scale() * 0.25f;
  uint32_t base = TRK_COL[(andro_mood() + 2) % 8];
  int N = big ? 360 : 200;
  for (int ring = 0; ring < 3; ring++) {
    float rr = rad * (0.55f + 0.22f * ring) * (0.85f + 0.15f * lv), ph = sky_t * (0.02f + 0.013f * ring) * (ring & 1 ? -1 : 1);
    float px = 0, py = 0;
    for (int i = 0; i <= N; i++) {
      float a = (float)i / N, th = a * 6.0f + ph;
      float m = vd_sin(k * th + ph * 3) * 0.6f + vd_sin(kk * th * 0.5f - ph) * 0.4f;
      float x = cx + rr * m * vd_sin(th + 0.25f), y = cy + rr * m * vd_sin(th);
      if (i) vg_line(px, py, x, y, big ? 2.0f : 1.4f, vg_mix(C_BG, ring == 0 ? base : ring == 1 ? C_SKY : C_GOLD, 0.5f + 0.45f * lv - 0.1f * ring));
      px = x; py = y;
    }
  }
  /* the stars: one per part that sounds */
  for (int i = 0; i < 8; i++) { float f = vd_clamp(t[24 + i], 0, 1), a = (float)i / 8 + sky_t * 0.01f;
    float x = cx + rad * 0.95f * vd_sin(a + 0.25f), y = cy + rad * 0.95f * vd_sin(a);
    vg_circle(x, y, (big ? 3.0f : 2.0f) + f * (big ? 7 : 4), vg_mix(C_PANEL, TRK_COL[i], 0.3f + 0.7f * f)); }
  vg_circle((float)cx, (float)cy, (big ? 5.0f : 3.0f) + hi * 6, vg_mix(C_BG, C_TXT, 0.4f + 0.6f * lv));
}
/* the Space Tape: two reels turning with the tape's speed, the loop, three heads that light with their echoes */
static float reel_ph;
static void draw_tape(int x0, int y0, int w, int h, int big)
{
  const float *t = andro_tele(); int frz = t[37] > 0.5f, on = rep[P_ST_ON] > 0.5f;
  vg_round(x0, y0, w, h, 10, 0x1C1430); vg_frame(x0, y0, w, h, 2, 0x3A2C58);
  float rr = h * 0.36f, c1x = x0 + w * 0.22f, c2x = x0 + w * 0.78f, cy = y0 + h * 0.46f;
  for (int k = 0; k < 2; k++) {
    float cx = k ? c2x : c1x;
    vg_circle(cx, cy, rr, 0x2A2140); vg_circle(cx, cy, rr * 0.82f, 0x0F0B1C); vg_circle(cx, cy, rr * (k ? 0.5f : 0.7f), 0x5A3A2A);
    for (int s = 0; s < 3; s++) { float a = reel_ph * (k ? 1.0f : 1.15f) + s / 3.0f;
      vg_line(cx, cy, cx + rr * 0.6f * vd_sin(a + 0.25f), cy + rr * 0.6f * vd_sin(a), big ? 4 : 3, 0xC8B89A); }
    vg_circle(cx, cy, rr * 0.16f, 0xC8B89A); vg_circle(cx, cy, rr * 0.07f, 0x1C1430);
  }
  float ty = y0 + h * 0.86f;
  vg_line(c1x - rr * 0.7f, cy + rr * 0.68f, x0 + w * 0.3f, ty, 2, 0x8A5A3A); vg_line(c2x + rr * 0.6f, cy + rr * 0.74f, x0 + w * 0.7f, ty, 2, 0x8A5A3A);
  vg_line(x0 + w * 0.3f, ty, x0 + w * 0.7f, ty, big ? 3 : 2, 0x8A5A3A);
  int mode = pstep(P_ST_MODE); static const uint8_t HEADS[12] = { 1, 2, 4, 6, 1, 2, 4, 3, 6, 5, 7, 0 };
  for (int hh = 0; hh < 3; hh++) {
    float hx = x0 + w * (0.4f + 0.1f * hh); int used = (HEADS[mode] >> hh) & 1; float lv = vd_clamp(t[32 + hh] * 12, 0, 1);
    vg_rect((int)hx - (big ? 9 : 6), (int)ty - (big ? 14 : 10), big ? 18 : 12, big ? 14 : 10, used ? vg_mix(0x3A3050, C_GOLD, on ? lv : 0) : 0x241C34);
  }
  vg_round((int)(x0 + w * 0.5f) - (big ? 60 : 40), y0 + 6, big ? 120 : 80, big ? 26 : 18, 4, frz ? C_SKY : 0x2A2140);
  { char b[24]; strcpy(b, frz ? "FREEZE" : on ? "MODE " : "ECHO OFF"); if (!frz && on) cat(b, CH_TAPE[mode]); vg_text(b, (int)(x0 + w * 0.5f), y0 + (big ? 11 : 8), big ? VG_BOLD : VG_SMALL, frz ? C_BG : C_GOLD, VG_CENTER); }
  vg_circle(x0 + w - (big ? 22.0f : 14.0f), y0 + (big ? 20.0f : 14.0f), big ? 6.0f : 4.0f, t[35] > 0.7f ? C_RED : vg_mix(0x3A2020, C_RED, vd_clamp(t[35], 0, 1)));
}
static void draw_header(void)
{
  vg_rect(0, 0, 480, 34, C_PANEL);
  for (int p = 0; p < 6; p++) { int x = p * 80; uint32_t c = PG_COL[p];
    if (p == page) { vg_rect(x, 0, 80, 34, c); vg_text(PG_NAME[p], x + 40, 9, VG_BOLD, C_BG, VG_CENTER); }
    else vg_text(PG_NAME[p], x + 40, 9, VG_BOLD, vg_mix(c, C_PANEL, 0.35f), VG_CENTER); }
  const float *t = andro_tele(); char b[48], n[12];
  strcpy(b, andro_mood_name(andro_mood())); vg_text(b, 12, 40, VG_MED, C_GOLD, VG_LEFT);
  key_name(b); vg_text(b, 120, 40, VG_MED, C_TXT, VG_LEFT);
  vg_ftoa(t[1], 1, n); strcpy(b, n); cat(b, a_host ? " BPM DAW" : " BPM"); vg_text(b, 330, 40, VG_MED, a_host ? C_SKY : C_TXT, VG_RIGHT);
  int cs = andro_cur_scene(), q = (int)t[5]; strcpy(b, CH_SCENE[cs]); if (q >= 0 && q != cs) { cat(b, ">"); cat(b, CH_SCENE[q & 7]); }
  vg_text(b, 350, 40, VG_MED, C_MINT, VG_LEFT);
  if (rec) vg_text("STEP", 392, 40, VG_MED, C_RED, VG_RIGHT);
  vg_round(412, 38, 58, 20, 4, a_playing ? C_GOLD : C_LINE);
  vg_text(a_playing ? "PLAY" : "STOP", 441, 40, VG_BOLD, a_playing ? C_BG : C_DIM, VG_CENTER);
}
static void knob_info(int i, char *nm, char *v, float *fr)
{
  int tr = track(), s = andro_cur_scene(), st[7], dl[4], tk[6];
  andro_step_full(s, tr, sel, st); andro_dstep_full(s, seq_lane, sel, dl); andro_track_full(s, tr, tk);
  int drum = andro_track_kind(tr) == 0; *fr = -1;
  if (i >= 0) { strcpy(nm, PL[i].name); fmtp(i, v); *fr = PL[i].steps > 1 ? (float)pstep(i) / (PL[i].steps - 1) : rep[i]; return; }
  switch (i) {
  case K_VOL: strcpy(nm, "LEVEL"); pct(rep[P_VOL1 + tr], v); *fr = rep[P_VOL1 + tr]; return;
  case K_ECH: strcpy(nm, "TAPE SEND"); pct(rep[P_ECH1 + tr], v); *fr = rep[P_ECH1 + tr]; return;
  case K_REV: strcpy(nm, "COSMOS SEND"); pct(rep[P_REV1 + tr], v); *fr = rep[P_REV1 + tr]; return;
  case K_DEG: strcpy(nm, drum ? "LANE" : "NOTE"); if (drum) strcpy(v, andro_drum_name(andro_lane_voice(s, seq_lane)));
    else if (!st[0]) strcpy(v, "--"); else { int m = andro_scale_degree_to_midi(tr, st[1], st[5]); strcpy(v, NN[m % 12]); char o[6]; vg_itoa(m / 12 - 1, o); cat(v, o); } return;
  case K_VEL: strcpy(nm, "VELOCITY"); vg_itoa(drum ? dl[1] : st[2], v); return;
  case K_OCT: strcpy(nm, drum ? "--" : "OCTAVE"); if (drum) v[0] = 0; else { if (st[5] > 0) { strcpy(v, "+"); char o[4]; vg_itoa(st[5], o); cat(v, o); } else vg_itoa(st[5], v); } return;
  case K_PROB: strcpy(nm, "CHANCE"); pct((drum ? dl[2] : st[3]) / 127.0f, v); return;
  case K_GATE: strcpy(nm, drum ? "--" : "LENGTH"); if (drum) v[0] = 0; else { vg_ftoa(st[4] / 4.0f, 2, v); cat(v, " st"); } return;
  case K_RAT: strcpy(nm, "REPEATS"); vg_itoa(drum ? dl[3] : st[6], v); cat(v, "x"); return;
  case K_LEN: strcpy(nm, "STEPS"); vg_itoa(tk[0], v); return;
  case K_RATE: { static const char *const RN[5] = { "1 BAR", "1/2", "1/4", "1/8", "1/16" }; strcpy(nm, "RATE"); strcpy(v, RN[tk[1] % 5]); return; }
  }
  nm[0] = v[0] = 0;
}
static void draw_knobs(void)
{
  uint32_t pc = PG_COL[page];
  for (int k = 0; k < 4; k++) {
    int x = k * 120, a = KNOB[page][k + (shift ? 4 : 0)], bq = KNOB[page][k + (shift ? 0 : 4)];
    char nm[40], v[40], n2[40], v2[40]; float fr, fr2;
    knob_info(a, nm, v, &fr); knob_info(bq, n2, v2, &fr2);
    vg_round(x + 6, 182, 108, 96, 6, C_PANEL);
    vg_text(nm, x + 60, 186, VG_SMALL, shift ? C_TXT : vg_mix(pc, C_TXT, 0.3f), VG_CENTER);
    vg_text(v, x + 60, 204, VG_BIG, C_TXT, VG_CENTER);
    vg_rect(x + 14, 234, 92, 5, C_LINE); if (fr >= 0) vg_rect(x + 14, 234, (int)(92 * vd_clamp(fr, 0, 1)), 5, pc);
    vg_text(n2, x + 60, 246, VG_SMALL, C_DIM, VG_CENTER);
    vg_text(v2, x + 60, 262, VG_SMALL, vg_mix(C_TXT, C_BG, 0.3f), VG_CENTER);
    if (k == 0) vibe_link_page(PG_NAME[page]);
    { char ln[12], lv[12]; int j; for (j = 0; j < 11 && nm[j]; j++) ln[j] = nm[j]; ln[j] = 0; for (j = 0; j < 11 && v[j]; j++) lv[j] = v[j]; lv[j] = 0; vibe_link_encoder(VE_1 + k, ln, lv); }
  }
  for (int f = 0; f < 6; f++) { int x = f * 80, lit = soft_lit(f);
    vg_rect(x + 2, 286, 76, 32, lit ? pc : C_PANEL);
    vg_text(SOFT[page][f], x + 40, 294, VG_BOLD, lit ? C_BG : C_TXT, VG_CENTER); }
}
static void draw_main(void)                  /* y 62..178: what the page is about */
{
  const float *t = andro_tele(); char b[64], n[16]; int tr = track(), cs = andro_cur_scene();
  switch (page) {
  case PG_PLAY: {
    draw_sky(392, 120, 56, 0);
    text_es(andro_mood_name(andro_mood()), 16, 66, VG_BIG, C_GOLD, VG_LEFT);
    vg_text(andro_mood_desc(andro_mood()), 16, 96, VG_SMALL, C_DIM, VG_LEFT);
    static const char *const RN[7] = { "I", "II", "III", "IV", "V", "VI", "VII" };
    strcpy(b, "CHORD "); { int d = andro_chord_deg(); cat(b, d < 0 ? "-" : ""); cat(b, RN[(d % 7 + 7) % 7]); } vg_text(b, 16, 118, VG_MED, C_TXT, VG_LEFT);
    strcpy(b, "BAR "); vg_itoa((int)t[2] + 1, n); cat(b, n); vg_text(b, 120, 118, VG_MED, C_TXT, VG_LEFT);
    if (andro_song_on()) { strcpy(b, "SONG "); vg_itoa((int)t[10] + 1, n); cat(b, n); cat(b, "/"); vg_itoa(andro_song_len(), n); cat(b, n); vg_text(b, 200, 118, VG_MED, C_MINT, VG_LEFT); }
    if (rep[P_AUTO] > 0.5f) vg_text("AUTO  -  the MUSE writes on", 16, 140, VG_SMALL, C_ROSE, VG_LEFT);
    for (int s = 0; s < 8; s++) { int x = 16 + s * 36, on = s == cs, q = (int)t[5] == s;
      vg_round(x, 156, 32, 20, 4, on ? C_MINT : q ? 0x3A6A58 : andro_scene_used(s) ? C_LINE : 0x16142A);
      vg_text(CH_SCENE[s], x + 16, 158, VG_BOLD, on ? C_BG : C_TXT, VG_CENTER); }
    break; }
  case PG_SOUND: {
    int k = andro_track_kind(tr);
    vg_text(TRK[tr], 16, 64, VG_BOLD, TRK_COL[tr], VG_LEFT);
    if (k == 1) { text_es(andro_patch_name(tr), 16, 82, VG_BIG, C_TXT, VG_LEFT); vg_text(andro_preset_cat(andro_preset_of(tr)), 16, 110, VG_SMALL, C_DIM, VG_LEFT);
      float pts[32]; int np = crv_env("", "", pts, 32);
      for (int i = 1; i < np; i++) vg_line(260 + (i - 1) * 6.6f, 170 - pts[i - 1] * 90, 260 + i * 6.6f, 170 - pts[i] * 90, 3, C_ROSE);
      vg_text("ENVELOPE", 362, 64, VG_SMALL, C_DIM, VG_CENTER); }
    else if (k == 0) { strcpy(b, "KIT  "); cat(b, andro_kit_name(andro_kit())); vg_text(b, 16, 84, VG_BIG, C_TXT, VG_LEFT); vg_text("B or SOUND < > chooses the kit", 16, 114, VG_SMALL, C_DIM, VG_LEFT); }
    else if (k == 2) { strcpy(b, andro_tex_name(andro_tex())); vg_text(b, 16, 84, VG_BIG, C_TXT, VG_LEFT); vg_text("B or SOUND < > chooses the texture", 16, 114, VG_SMALL, C_DIM, VG_LEFT); }
    else { vg_text("IN 1 / IN 2", 16, 84, VG_BIG, C_TXT, VG_LEFT); vg_text(in_on ? "listening - FX page: INPUT" : "off - switch it on: FX page, F6 INPUT", 16, 114, VG_SMALL, in_on ? C_MINT : C_DIM, VG_LEFT); }
    vg_text("A part  -  B sound  -  keys play it", 16, 156, VG_SMALL, C_DIM, VG_LEFT);
    break; }
  case PG_TAPE: draw_tape(16, 62, 448, 116, 0); break;
  case PG_FX: {
    int px = 300, py = 64, pw = 164, ph = 112; vg_round(px, py, pw, ph, 6, C_PANEL);
    float fx = px + rep[P_FX_X] * pw, fy = py + (1 - rep[P_FX_Y]) * ph; int on = t[41] > 0.5f;
    vg_line(fx, (float)py, fx, (float)(py + ph), 1, C_LINE); vg_line((float)px, fy, (float)(px + pw), fy, 1, C_LINE);
    vg_circle(fx, fy, on ? 9 : 6, on ? C_VIOLET : C_DIM);
    vg_text(andro_fx_name(pstep(P_FX_TYPE)), 16, 66, VG_BIG, on ? C_VIOLET : C_TXT, VG_LEFT);
    vg_text(on ? "ON - it entered on the beat" : "OFF - FX ON or pad 16", 16, 96, VG_SMALL, on ? C_VIOLET : C_DIM, VG_LEFT);
    vg_text(in_on ? "INPUT ON  -  IN 1 / IN 2 in the INPUT part" : "INPUT OFF  -  F6 switches it on", 16, 124, VG_SMALL, in_on ? C_MINT : C_DIM, VG_LEFT);
    if (in_on) { vg_rect(16, 146, 200, 8, C_LINE); vg_rect(16, 146, (int)(200 * vd_clamp(t[36] * 2, 0, 1)), 8, t[36] > 0.9f ? C_RED : C_MINT); }
    break; }
  case PG_MIX: {
    for (int i = 0; i < 8; i++) { int x = 12 + i * 58, m = andro_mute(cs, i), s = i == tr;
      vg_round(x, 62, 54, 114, 6, s ? 0x241F44 : C_PANEL); if (s) vg_frame(x, 62, 54, 114, 2, TRK_COL[i]);
      int lh = (int)(70 * rep[P_VOL1 + i]); vg_rect(x + 8, 152 - lh, 10, lh, m ? C_LINE : TRK_COL[i]);
      int fh = (int)(70 * vd_clamp(t[24 + i], 0, 1)); vg_rect(x + 22, 152 - fh, 6, fh, m ? C_LINE : vg_mix(TRK_COL[i], C_TXT, 0.4f));
      int eh = (int)(70 * rep[P_ECH1 + i]); vg_rect(x + 32, 152 - eh, 5, eh, 0xFF9A5C); int rh = (int)(70 * rep[P_REV1 + i]); vg_rect(x + 40, 152 - rh, 5, rh, C_VIOLET);
      char nm[4] = { TRK[i][0], TRK[i][1], TRK[i][2], 0 }; vg_text(nm, x + 27, 156, VG_SMALL, m ? C_DIM : C_TXT, VG_CENTER);
      if (m) vg_text("M", x + 27, 66, VG_BOLD, C_RED, VG_CENTER); }
    break; }
  case PG_SEQ: {
    int tk[6]; andro_track_full(cs, tr, tk); int drum = andro_track_kind(tr) == 0, base = seq_view * 16, cur = (int)t[16 + tr];
    strcpy(b, TRK[tr]); if (drum) { cat(b, " - "); cat(b, andro_drum_name(andro_lane_voice(cs, seq_lane))); } vg_text(b, 16, 58, VG_BOLD, TRK_COL[tr], VG_LEFT);
    if (tk[0] > 16) { strcpy(b, "STEPS "); vg_itoa(base + 1, n); cat(b, n); cat(b, "-"); vg_itoa(base + 16 < tk[0] ? base + 16 : tk[0], n); cat(b, n); vg_text(b, 464, 58, VG_SMALL, C_DIM, VG_RIGHT); }
    for (int k = 0; k < 16; k++) { int q = base + k, x = 16 + k * 28;
      if (q >= tk[0]) { vg_rect(x + 1, 74, 26, 102, 0x0C0A18); continue; }
      vg_rect(x + 1, 74, 26, 102, (k / 4) & 1 ? 0x12102A : 0x181534);
      if (a_playing && q == cur) vg_rect(x + 1, 74, 26, 102, 0x2A3A30);
      int v, on, dg = 0, oc = 0;
      if (drum) { on = andro_dstep(cs, seq_lane, q, &v); if (on) { int hh = 20 + v * 70 / 127; vg_round(x + 4, 172 - hh, 20, hh, 3, TRK_COL[0]); }
        for (int l = 0; l < 4; l++) { int vv; if (l != seq_lane && andro_dstep(cs, l, q, &vv)) vg_rect(x + 6 + l * 4, 78, 3, 6, C_DIM); } }
      else { on = andro_step(cs, tr, q, &dg, &v, &oc); if (on) { int y = 160 - (int)vd_clamp((float)(dg + oc * 7 + 7) * 4.0f, 0, 86); vg_round(x + 3, y, 22, 12, 3, vg_mix(C_BG, TRK_COL[tr], 0.4f + 0.6f * v / 127.0f)); } }
      if (q == sel) vg_frame(x + 1, 74, 26, 102, 2, C_TXT);
    }
    break; }
  }
}
static const char *const HELP_ROWS[] = {
  "KEYS", "play the part", "PADS 1-8", "scenes A-H", "SHIFT+PAD", "copy scene here", "PADS 9-16", "live moves",
  "A / B", "part / its sound", "SHIFT + A", "the mood", "DATA", "the scene", "ENTER", "ALIGN new scene",
  "ENC 1-4", "values shown", "SHIFT+ENC", "second row", "F1-F6", "page actions",
  "K1-K6", "the six pages", "PLAY/STOP", "own (DAW tempo)", "REC", "keys write steps",
  "SHIFT + B", "tempo", "SEQ: A / B", "step / note", "MENU", "credits, donate", "RETURN", "PLAY page" };
static void draw_about(void)
{
  vg_clear(C_BG);
  draw_sky(240, 118, 90, 0);
  vg_text("A N D R O M E D A", 240, 22, VG_BIG, C_GOLD, VG_CENTER);
  vg_text("AN AMBIENT INSTRUMENT  -  VERSION " VERSION "  -  BUILT WITH THE VIBE FM SDK", 240, 52, VG_SMALL, C_DIM, VG_CENTER);
  vg_text("DARK FUNK DURCAL DESIGN", 240, 176, VG_MED, C_TXT, VG_CENTER);
  vg_text("CREATED AT POLARIS SOUND LAB", 240, 196, VG_MED, C_TXT, VG_CENTER);
  text_es("M\xC3\x89RIDA, YUCAT\xC3\x81N, M\xC3\x89XICO", 240, 218, VG_MED, C_TXT, VG_CENTER);
  vg_text("Instagram @polaris.sound.lab  -  YouTube PolarisSoundLab", 240, 240, VG_SMALL, C_SKY, VG_CENTER);
  vg_round(110, 258, 260, 30, 8, C_GOLD);
  vg_text("DONATE  -  PayPal: drophlex@gmail.com", 240, 265, VG_BOLD, C_BG, VG_CENTER);
  vg_text("Free and open source (AGPL-3.0)  -  MENU or RETURN closes", 240, 298, VG_SMALL, C_DIM, VG_CENTER);
}
static int leds_ok;
static void leds(void)
{
  static uint32_t pc[16]; static float pl[16];
  const float *t = andro_tele(); int cs = andro_cur_scene(), tr = track();
  int tk[6]; andro_track_full(cs, tr, tk);
  for (int k = 0; k < 16; k++) {
    uint32_t c = 0; float lv = 0;
    if (page == PG_SEQ) { int q = seq_view * 16 + k, v, dg, oc;
      if (q < tk[0]) { int on = andro_track_kind(tr) == 0 ? andro_dstep(cs, seq_lane, q, &v) : andro_step(cs, tr, q, &dg, &v, &oc); if (on) { c = TRK_COL[tr]; lv = 0.6f; }
        if (a_playing && q == (int)t[16 + tr]) { c = 0xFFFFFF; lv = 1; } else if (q == sel) { c = 0xFFFFFF; lv = 0.3f; } } }
    else if (k < 8) { if (page == PG_MIX) { c = TRK_COL[k]; lv = andro_mute(cs, k) ? 0.06f : 0.3f + 0.7f * vd_clamp(t[24 + k], 0, 1); }
      else { c = k == cs ? C_MINT : (int)t[5] == k ? C_GOLD : andro_scene_used(k) ? C_VIOLET : 0x202040; lv = k == cs ? 1 : (int)t[5] == k ? ((vibe_frames() / (uint64_t)(SR * 0.2f)) & 1 ? 0.9f : 0.2f) : 0.25f; } }
    else { static const uint32_t PC[8] = { C_SKY, C_RED, 0xFF9A5C, C_GOLD, 0xFFFFFF, C_VIOLET, C_ROSE, C_VIOLET };
      int k8 = k - 8; c = PC[k8]; lv = k8 == 0 ? (t[37] > 0.5f ? 1 : 0.2f) : k8 == 5 ? (t[38] > 0.5f ? 1 : 0.2f) : k8 == 7 ? (t[41] > 0.5f ? 1 : 0.2f) : 0.2f; }
    if (!leds_ok || c != pc[k] || lv != pl[k]) { vibe_led_pad(k, c, lv); pc[k] = c; pl[k] = lv; }
  }
  static int last[16]; int now[16];
  for (int f = 0; f < 6; f++) now[f] = soft_lit(f); for (int k = 0; k < 6; k++) now[6 + k] = page == k; now[12] = a_playing; now[13] = rec;
  for (int j = 0; j < 14; j++) if (!leds_ok || now[j] != last[j]) { last[j] = now[j];
    if (j < 6) vibe_led_button(VB_F1 + j, PG_COL[page], now[j] ? 1.0f : 0.08f);
    else if (j < 12) vibe_led_button(VB_K1 + j - 6, PG_COL[j - 6], now[j] ? 1.0f : 0.12f);
    else if (j == 12) vibe_led_button(VB_PLAY, C_GOLD, now[j] ? 1.0f : 0.1f);
    else vibe_led_button(VB_REC, C_RED, now[j] ? 1.0f : 0.1f); }
  static int lab = -1; if (lab != page) { lab = page; for (int f = 0; f < 6; f++) vibe_label(VB_F1 + f, SOFT[page][f]); }
  leds_ok = 1;
}
void vibe_on_draw(uint16_t *fb)
{
  (void)fb;
  sky_t += 1.0f; { const float *t = andro_tele(); reel_ph += (a_playing || rep[P_ST_ON] > 0.5f ? 0.012f : 0.002f) * (0.3f / vd_clamp(t[15], 0.05f, 2.0f)) * (t[37] > 0.5f ? 0.2f : 1); if (reel_ph > 1000) reel_ph -= 1000; }
  sync_from_engine();
  { static float tb; float b = andro_bpm(); if (b != tb) { tb = b; vibe_tempo_set(b); } }
  { int pv = (int)andro_tele()[40]; if (pv != last_proj) { last_proj = pv; mark_save(); } }
  if (save_due && vibe_frames() >= save_at) save_now();
  leds();
  if (help) { static char tt[32]; strcpy(tt, "ANDROMEDA - "); cat(tt, PG_NAME[page]); vg_controls(tt, HELP_ROWS, (int)(sizeof HELP_ROWS / sizeof HELP_ROWS[0] / 2)); return; }
  if (about) { draw_about(); return; }
  vg_clear(C_BG);
  draw_header();
  draw_main();
  draw_knobs();
  vf_begin();
  for (int k = 0; k < 4; k++) vf_encoder(VE_1 + k, k * 120 + 6, 182, 108, 96);
  for (int f = 0; f < 6; f++) vf_key(VB_F1 + f, f * 80 + 2, 286, 76, 32);
  vf_end(PG_COL[page]);
}

/* ---------------------------------------------------------------------------------------------- the stage (plugin, browser) */
static int stage_drag = -1;
static const char *const SBTN[8] = { "PLAY", "ALIGN", "SONG", "AUTO", "FREEZE", "SPIN", "NOVA", "FX ON" };
void vibe_on_stage(uint16_t *fb, int w, int h)
{
  (void)fb; (void)w; (void)h;
  const float *t = andro_tele(); char b[64], n[16];
  vg_clear(C_BG);
  draw_sky(250, 270, 190, 1);
  vg_text("ANDROMEDA", 36, 4, VG_HUGE, C_GOLD, VG_LEFT);
  text_es("AN AMBIENT INSTRUMENT  -  DARK FUNK DURCAL DESIGN  -  POLARIS SOUND LAB  -  M\xC3\x89RIDA, YUCAT\xC3\x81N, M\xC3\x89XICO", 40, 70, VG_BOLD, C_DIM, VG_LEFT);
  strcpy(b, andro_mood_name(andro_mood())); cat(b, "  -  "); { char k[32]; key_name(k); cat(b, k); } cat(b, "  -  "); vg_ftoa(t[1], 1, n); cat(b, n); cat(b, a_host ? " BPM DAW" : " BPM");
  vg_text(b, 920, 28, VG_BOLD, C_TXT, VG_RIGHT);
  draw_tape(500, 100, 420, 170, 1);
  /* the XY of the live FX */
  vg_round(500, 286, 200, 150, 8, C_PANEL);
  { float fx = 500 + rep[P_FX_X] * 200, fy = 286 + (1 - rep[P_FX_Y]) * 150; int on = t[41] > 0.5f;
    vg_line(fx, 286, fx, 436, 1, C_LINE); vg_line(500, fy, 700, fy, 1, C_LINE); vg_circle(fx, fy, stage_drag == 1 ? 14 : 10, on ? C_VIOLET : C_DIM);
    vg_text(andro_fx_name(pstep(P_FX_TYPE)), 508, 292, VG_BOLD, on ? C_VIOLET : C_TXT, VG_LEFT); }
  /* the scenes */
  int cs = andro_cur_scene();
  for (int s = 0; s < 8; s++) { int x = 716 + (s % 4) * 52, y = 286 + (s / 4) * 52, on = s == cs, q = (int)t[5] == s;
    vg_round(x, y, 46, 46, 8, on ? C_MINT : q ? 0x3A6A58 : andro_scene_used(s) ? C_LINE : C_PANEL);
    vg_text(CH_SCENE[s], x + 23, y + 8, VG_BIG, on ? C_BG : C_TXT, VG_CENTER); }
  vg_text("SCENES = PADS 1-8", 820, 392, VG_SMALL, C_DIM, VG_CENTER);
  /* the moods */
  for (int m = 0; m < andro_nmoods(); m++) { int x = 40 + (m % 7) * 130, y = 452 + (m / 7) * 30, on = m == andro_mood();
    vg_round(x, y, 124, 26, 5, on ? C_GOLD : C_PANEL); vg_text(andro_mood_name(m), x + 62, y + 5, VG_BOLD, on ? C_BG : vg_mix(C_GOLD, C_TXT, 0.5f), VG_CENTER); }
  /* the big buttons */
  for (int k = 0; k < 8; k++) { int x = 40 + k * 56, y = 90, lit = k == 0 ? a_playing : k == 2 ? andro_song_on() : k == 3 ? rep[P_AUTO] > 0.5f : k == 4 ? t[37] > 0.5f : k == 7 ? t[41] > 0.5f : 0;
    vg_round(x, y, 52, 26, 5, lit ? C_GOLD : C_PANEL); vg_frame(x, y, 52, 26, 1, C_GOLD); vg_text(SBTN[k], x + 26, y + 6, VG_SMALL, lit ? C_BG : C_GOLD, VG_CENTER); }
  vg_text("Instagram @polaris.sound.lab  \xC2\xB7  YouTube PolarisSoundLab  \xC2\xB7  DONATE: PayPal drophlex@gmail.com  \xC2\xB7  free & open source (AGPL-3.0)", 480, 518, VG_SMALL, C_DIM, VG_CENTER);
}
static void stage_event(const vibe_event *e)
{
  int x = VIBE_STAGE_X(e), y = VIBE_STAGE_Y(e);
  if (e->id == VIBE_STAGE_UP) { stage_drag = -1; return; }
  if (e->id == VIBE_STAGE_WHEEL) { if (x >= 500 && x < 920 && y >= 100 && y < 270) setv(P_ST_RATE, rep[P_ST_RATE] + e->value * 0.02f); return; }
  if (e->id == VIBE_STAGE_DOWN) {
    if (x >= 500 && x < 700 && y >= 286 && y < 436) stage_drag = 1;
    for (int s = 0; s < 8; s++) { int bx = 716 + (s % 4) * 52, by = 286 + (s / 4) * 52; if (x >= bx && x < bx + 46 && y >= by && y < by + 46) { cmd1(C_QUEUE_SCENE, s); return; } }
    for (int m = 0; m < andro_nmoods(); m++) { int bx = 40 + (m % 7) * 130, by = 452 + (m / 7) * 30; if (x >= bx && x < bx + 124 && y >= by && y < by + 26) { setv(P_MOOD, (float)m / (float)(andro_nmoods() - 1)); cmd2(C_PERF, PERF_ALIGN_SONG, 1); return; } }
    for (int k = 0; k < 8; k++) { int bx = 40 + k * 56; if (x >= bx && x < bx + 52 && y >= 90 && y < 116) {
      if (k == 0) play_toggle(); if (k == 1) cmd2(C_PERF, PERF_ALIGN, 1); if (k == 2) cmd2(C_PERF, PERF_ALIGN_SONG, 1); if (k == 3) togglev(P_AUTO);
      if (k == 4) cmd2(C_PERF, PERF_FREEZE, 1); if (k == 5) cmd2(C_PERF, PERF_SPIN, 1); if (k == 6) cmd2(C_PERF, PERF_NOVA, 1); if (k == 7) togglev(P_FX_ON); return; } }
  }
  if ((e->id == VIBE_STAGE_DOWN || e->id == VIBE_STAGE_MOVE) && stage_drag == 1) { setv(P_FX_X, vd_clamp((x - 500) / 200.0f, 0, 1)); setv(P_FX_Y, vd_clamp(1 - (y - 286) / 150.0f, 0, 1)); }
}
