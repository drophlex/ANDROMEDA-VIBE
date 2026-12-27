/* ANDROMEDA · VIBE FM: the C side of the engine (andro_engine.cpp wraps engine/andromeda.h). AGPL-3.0-or-later
 * an ambient instrument · Dark Funk Durcal design · Polaris Sound Lab · Yucatán, México */
#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
/* the engine's parameter ids (engine/data.h, enum Param) – permanent, all 0..1 */
enum {
  P_DRIFT, P_HAZE, P_BLOOM, P_GRAVITY, P_AUTO, P_AUTO_AMT, P_ENERGY, P_FX_MIX,
  P_ST_MODE, P_ST_RATE, P_ST_INT, P_ST_ECHO, P_ST_REVERB, P_ST_BASS, P_ST_TREBLE, P_ST_INPUT,
  P_ST_WOW, P_ST_FLUTTER, P_ST_AGE, P_ST_ON, P_COS_SIZE, P_COS_DAMP, P_COS_PRE, P_COS_VOL,
  P_VOL1, P_VOL2, P_VOL3, P_VOL4, P_VOL5, P_VOL6, P_VOL7, P_VOL8,
  P_ECH1, P_ECH2, P_ECH3, P_ECH4, P_ECH5, P_ECH6, P_ECH7, P_ECH8,
  P_REV1, P_REV2, P_REV3, P_REV4, P_REV5, P_REV6, P_REV7, P_REV8,
  P_S_CUT, P_S_RES, P_S_ATT, P_S_REL, P_S_WARBLE, P_S_DRIVE, P_S_LEVEL, P_S_ENV,
  P_FX_TYPE, P_FX_X, P_FX_Y, P_FX_ON, P_SCENE, P_MOOD, P_CHAOS, P_SWING,
  P_MASTER, P_ST_SYNC, P_ST_DIV, P_ST_FREEZE, P_IN_FILTER, P_IN_RES, P_IN_DRIVE, P_IN_MOTION, P_TRACK, P_KEYMODE, P_TUNING,
  P_COUNT
};
/* the engine's commands (engine/api.h, enum Cmd) */
enum {
  C_PLAY = 1, C_STOP, C_BPM10, C_KEY, C_SCALE, C_SWING, C_QUEUE_SCENE, C_SET_SCENE_NOW, C_QUANT,
  C_STEP = 20, C_DSTEP, C_TRACK, C_LANE_VOICE, C_MUTE, C_PROG, C_CB, C_CLEAR_TRACK, C_COPY_SCENE, C_CLEAR_SCENE,
  C_PATCH_VAL = 40, C_PRESET, C_KIT, C_TEX_TYPE, C_TEX_LVL, C_TEX_TONE, C_TEX_MOTION,
  C_ALIGN = 60, C_GEN_TRACK, C_MUTATE, C_SEED_RETURN, C_MOOD, C_CHAOS,
  C_SONG_LEN = 70, C_SONG_ENTRY, C_SONG_ON,
  C_NOTE = 80, C_MIDI, C_PERF, C_LEARN, C_PAD_CHANNEL, C_FILE_PLAY, C_NEW_PROJECT,
  C_PARAM = 200   /* (the Vibe's own) a[0] = id, a[1] = value x 1e6 */
};
enum { PERF_FREEZE = 0, PERF_STOP, PERF_SPIN, PERF_FILL, PERF_NOVA, PERF_ECLIPSE, PERF_KICK, PERF_ALIGN, PERF_AUTO, PERF_ALIGN_SONG, PERF_SPIN_BACK };

void  andro_init(float sr);
void  andro_process(const float *inl, const float *inr, float *l, float *r, int n);
void  andro_cmd(int op, const int *args);
float andro_param_get(int id);
const char *andro_param_name(int id);
float andro_param_def(int id);
int   andro_param_steps(int id);
void  andro_host(int playing, float bpm, double ppq, int sync);
const float *andro_tele(void);
const float *andro_scope(void);
int   andro_scope_w(void);
void  andro_midi_mode(int mode);
int   andro_nmo(void);
void  andro_mo(int i, int *at, uint8_t *st, uint8_t *d1, uint8_t *d2);
void  andro_clear_mo(void);
int   andro_playing(void);
/* the project (read by the screen; written only by the audio flow through commands) */
int   andro_proj_write(uint8_t *out, int cap);
int   andro_proj_read(const uint8_t *in, int len);
int   andro_cur_scene(void);
int   andro_scene_used(int s);
int   andro_mute(int s, int tr);
int   andro_track_len(int s, int tr);
int   andro_track_rate(int s, int tr);
int   andro_step(int s, int tr, int q, int *deg, int *vel, int *oct);        /* returns on */
int   andro_dstep(int s, int lane, int q, int *vel);                          /* returns on (drums) */
void  andro_step_full(int s, int tr, int q, int *v7);    /* on, deg, vel, prob, gate4, oct, rat */
void  andro_dstep_full(int s, int lane, int q, int *v4); /* on, vel, prob, rat */
void  andro_track_full(int s, int tr, int *v6);          /* len, rate, dir, follow, chord, oct */
int   andro_prog(int s, int k);
int   andro_cb(int s);
int   andro_lane_voice(int s, int lane);
int   andro_patch_val(int tr, int field);
const char *andro_patch_name(int tr);
int   andro_preset_count(void);
const char *andro_preset_name(int i);
const char *andro_preset_cat(int i);
int   andro_preset_of(int tr);
int   andro_kit(void);
int   andro_tex(void);
int   andro_mood(void);
int   andro_nmoods(void);
const char *andro_mood_name(int i);
const char *andro_mood_desc(int i);
const char *andro_kit_name(int i);
const char *andro_tex_name(int i);
const char *andro_fx_name(int i);
const char *andro_scale_name(int i);
const char *andro_drum_name(int i);
int   andro_key(void);
int   andro_scale(void);
float andro_bpm(void);
int   andro_song_on(void);
int   andro_song_len(void);
int   andro_song_entry(int i, int *bars);
int   andro_chaos(void);
int   andro_track_kind(int tr);   /* 0 drum, 1 synth, 2 texture, 3 input */
int   andro_chord_deg(void);
int   andro_scale_degree_to_midi(int tr, int deg, int oct);
#ifdef __cplusplus
}
#endif
