// ANDROMEDA · VIBE FM: the engine of the web version, the plug-in and the FM-1 (engine/, the same code with a MIDI-out tap)
// behind a small C API for the Vibe (main.c). Built freestanding (no libc, no heap, no exceptions); memset / memcpy come
// from the VIBE FM SDK. an ambient instrument · Dark Funk Durcal design · Polaris Sound Lab · Yucatán · AGPL-3.0-or-later
#include "../engine/api.h"
#include "andro_engine.h"

inline void *operator new(decltype(sizeof(0)), void *p) noexcept { return p; }   // placement new (no <new> without libc)
// The engine lives in zeroed memory (.bss: nothing in the .wasm, no constructor at load time) and is built in andro_init.
alignas(andro::Engine) static unsigned char Emem[sizeof(andro::Engine)];
static andro::Engine &E = *reinterpret_cast<andro::Engine *>(Emem);
static int sceneOf(int s) { return s & 7; }

extern "C" {
void andro_init(float sr) {
  andro::sintab(); andro::presets();                  // the tables, built now (never later in the audio flow)
  new (Emem) andro::Engine(); E.init(sr); E.syncSoundParams();
}
void andro_process(const float *inl, const float *inr, float *l, float *r, int n) { E.process(l, r, inl, inr, n); }
void andro_cmd(int op, const int *a) {
  if (op == C_PARAM) { E.setParam(a[0], a[1] / 1000000.f); return; }
  andro::command(E, op, a);
}
float andro_param_get(int id) { return id >= 0 && id < andro::P_COUNT ? E.params[id] : 0.f; }
const char *andro_param_name(int id) { return andro::PARAMS[id].name; }
float andro_param_def(int id) { return andro::PARAMS[id].def; }
int andro_param_steps(int id) { return andro::PARAMS[id].steps; }
void andro_host(int playing, float bpm, double ppq, int sync) { E.hostSync = sync != 0; E.hostPlaying = playing != 0; if (bpm > 0) E.hostBpm = bpm; if (sync) E.hostPpq = ppq; }
const float *andro_tele(void) { return E.tele; }
const float *andro_scope(void) { return E.scope; }
int andro_scope_w(void) { return E.scopeW; }
void andro_midi_mode(int mode) { E.midiMode = mode; }
int andro_nmo(void) { return E.nmo; }
void andro_mo(int i, int *at, uint8_t *st, uint8_t *d1, uint8_t *d2) { *at = E.mo[i].at; *st = E.mo[i].st; *d1 = E.mo[i].d1; *d2 = E.mo[i].d2; }
void andro_clear_mo(void) { E.nmo = 0; }
int andro_playing(void) { return E.playing ? 1 : 0; }
int andro_proj_write(uint8_t *out, int cap) { return andro::writeProject(E.PJ, E.params, out, cap); }
int andro_proj_read(const uint8_t *in, int len) {
  static andro::Project P;                             // (big: not on the stack)
  if (!andro::readProject(P, E.params, in, len)) return 0;
  E.PJ = P; E.snapshotSeeds(); E.syncSoundParams(); E.projVersion++; return 1;
}
int andro_cur_scene(void) { return E.PJ.cur & 7; }
int andro_scene_used(int s) { return E.PJ.scenes[sceneOf(s)].used; }
int andro_mute(int s, int tr) { return E.PJ.scenes[sceneOf(s)].mutes[tr & 7]; }
int andro_track_len(int s, int tr) { return E.PJ.scenes[sceneOf(s)].t[tr & 7].len; }
int andro_track_rate(int s, int tr) { return E.PJ.scenes[sceneOf(s)].t[tr & 7].rate; }
int andro_step(int s, int tr, int q, int *deg, int *vel, int *oct) {
  const andro::Step &x = E.PJ.scenes[sceneOf(s)].t[tr & 7].s[q & 31]; *deg = x.deg; *vel = x.vel; *oct = x.oct; return x.on;
}
int andro_dstep(int s, int lane, int q, int *vel) { const andro::DStep &d = E.PJ.scenes[sceneOf(s)].t[0].lanes[lane & 3].s[q & 31]; *vel = d.vel; return d.on; }
void andro_step_full(int s, int tr, int q, int *v) { const andro::Step &x = E.PJ.scenes[sceneOf(s)].t[tr & 7].s[q & 31]; v[0] = x.on; v[1] = x.deg; v[2] = x.vel; v[3] = x.prob; v[4] = x.gate4; v[5] = x.oct; v[6] = x.rat; }
void andro_dstep_full(int s, int lane, int q, int *v) { const andro::DStep &d = E.PJ.scenes[sceneOf(s)].t[0].lanes[lane & 3].s[q & 31]; v[0] = d.on; v[1] = d.vel; v[2] = d.prob; v[3] = d.rat; }
void andro_track_full(int s, int tr, int *v) { const andro::TrackPat &t = E.PJ.scenes[sceneOf(s)].t[tr & 7]; v[0] = t.len; v[1] = t.rate; v[2] = t.dir; v[3] = t.follow; v[4] = t.chord; v[5] = t.oct; }
int andro_prog(int s, int k) { return E.PJ.scenes[sceneOf(s)].prog[k & 3]; }
int andro_cb(int s) { return E.PJ.scenes[sceneOf(s)].cb; }
int andro_lane_voice(int s, int lane) { return E.PJ.scenes[sceneOf(s)].t[0].lanes[lane & 3].v; }
int andro_patch_val(int tr, int f) { return E.PJ.patches[tr & 7].v[andro::clampi(f, 0, andro::PF_COUNT - 1)]; }
const char *andro_patch_name(int tr) { return E.PJ.patches[tr & 7].name; }
int andro_preset_count(void) { return andro::presets().n; }
const char *andro_preset_name(int i) { return andro::presets().p[andro::clampi(i, 0, andro::presets().n - 1)].name; }
const char *andro_preset_cat(int i) { return andro::presets().p[andro::clampi(i, 0, andro::presets().n - 1)].cat; }
int andro_preset_of(int tr) { return andro::presets().find(E.PJ.patches[tr & 7].name); }
int andro_kit(void) { return E.PJ.kit % andro::NKITS; }
int andro_tex(void) { return E.PJ.texType % 7; }
int andro_mood(void) { return E.PJ.mood % andro::NMOODS; }
int andro_nmoods(void) { return andro::NMOODS; }
const char *andro_mood_name(int i) { return andro::MOODS[andro::clampi(i, 0, andro::NMOODS - 1)].name; }
const char *andro_mood_desc(int i) { return andro::MOODS[andro::clampi(i, 0, andro::NMOODS - 1)].desc; }
const char *andro_kit_name(int i) { return andro::KITS[andro::clampi(i, 0, andro::NKITS - 1)].name; }
const char *andro_tex_name(int i) { return andro::TEX_NAMES[andro::clampi(i, 0, 6)]; }
const char *andro_fx_name(int i) { return andro::FX_NAMES[andro::clampi(i, 0, andro::NFX - 1)]; }
const char *andro_scale_name(int i) { return andro::SCALES[andro::clampi(i, 0, andro::NSCALES - 1)].name; }
const char *andro_drum_name(int i) { return andro::DRUM_NAMES[andro::clampi(i, 0, 10)]; }
int andro_key(void) { return E.PJ.key % 12; }
int andro_scale(void) { return E.PJ.scale % andro::NSCALES; }
float andro_bpm(void) { return E.PJ.bpm; }
int andro_song_on(void) { return E.PJ.songOn; }
int andro_song_len(void) { return E.PJ.songLen; }
int andro_song_entry(int i, int *bars) { *bars = E.PJ.song[i & 31].b; return E.PJ.song[i & 31].s; }
int andro_chaos(void) { return E.PJ.chaos; }
int andro_track_kind(int tr) { return (int)andro::TRACKS[tr & 7].kind; }
int andro_chord_deg(void) { return E.chordDeg; }
int andro_scale_degree_to_midi(int tr, int deg, int oct) { return E.degToMidi(tr & 7, deg, oct); }
}
