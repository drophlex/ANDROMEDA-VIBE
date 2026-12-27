// ANDROMEDA engine · voices.h — synth voices, drum voices, textures (click-free: every start and steal is enveloped)
#pragma once
#include "data.h"

namespace andro {

// ---- partials of struck things: ratio, level, how much faster than the lowest one they die away
struct Struck { float r[6], a[6], k[6]; };
static const Struck STRUCK[10] = {
  {{1.f, 2.f, 3.01f, 4.1f, 5.43f, 6.8f}, {1.f, .32f, .10f, .05f, .02f, .01f}, {1, 1.7f, 2.6f, 3.6f, 5, 7}},             // felt: soft tine, almost a sine
  {{1.f, 2.756f, 5.404f, 8.93f, 13.34f, 18.6f}, {1.f, .42f, .22f, .10f, .05f, .02f}, {1, 1.9f, 3.4f, 5, 8, 11}},        // glass rod
  {{.5f, 1.f, 1.183f, 1.506f, 2.f, 2.662f}, {.45f, 1.f, .55f, .32f, .5f, .2f}, {.7f, 1, 1.25f, 1.7f, 2.1f, 3}},          // church bell (hum, prime, minor third, fifth, nominal)
  {{1.f, 2.71f, 5.15f, 8.2f, 11.8f, 15.9f}, {1.f, .5f, .28f, .14f, .07f, .03f}, {1, 1.05f, 1.2f, 1.5f, 2, 3}},            // bowl: everything rings
  {{1.f, 3.98f, 9.9f, 16.f, 22.f, 28.f}, {1.f, .22f, .05f, .02f, .01f, 0}, {1, 3.2f, 7, 11, 15, 20}},                     // wood bar
  {{1.f, 1.52f, 2.41f, 3.17f, 4.63f, 6.06f}, {1.f, .6f, .42f, .34f, .2f, .12f}, {1, 1.2f, 1.6f, 2, 2.7f, 3.5f}},         // gong metal
  {{1.f, 2.f, 4.f, 6.01f, 8.02f, 10.f}, {1.f, .55f, .26f, .1f, .06f, .03f}, {1, 1.4f, 2.4f, 3.4f, 4.6f, 6}},              // music box comb
  {{1.f, 2.002f, 3.006f, 4.014f, 5.026f, 6.044f}, {1.f, .5f, .3f, .17f, .1f, .06f}, {1, 1.3f, 1.7f, 2.2f, 2.8f, 3.5f}},   // felt piano string
  {{1.f, 1.41f, 2.24f, 2.83f, 3.87f, 5.2f}, {.9f, .7f, .5f, .35f, .25f, .15f}, {1, 1.4f, 1.9f, 2.6f, 3.4f, 4.4f}},        // broken bell
  {{1.f, 2.f, 3.f, 7.f, 9.f, 11.f}, {1.f, .28f, .18f, .16f, .08f, .05f}, {1, 1.5f, 2, 3.5f, 4.5f, 6}}};                     // seventh glass
// ---- partials of standing tones: the glass engine breathes each one on its own
static const float STAND[6][7] = {{1, 2, 3, 4, 5, 6, 8}, {1, 3, 5, 7, 9, 11, 13}, {1, 1.5f, 2, 3, 4, 4.5f, 6}, {1, 1.75f, 2, 3.5f, 4, 5.25f, 7}, {.5f, 1, 2.01f, 3.02f, 4.05f, 5.1f, 6.2f}, {1, 1.25f, 2, 2.5f, 3.75f, 5, 7.5f}};
static const float CLOUD_R[8] = {1, 2, 1, .5f, 3, 2, 4, 1.5f};

struct SynthVoice {
  static constexpr int NO = 6;
  bool on = false; int note = 0, age = 0; float freq = 440, f0 = 440, glideK = 1, vel = 1, gain = 0.2f; bool chordTop = false;
  Env amp, fenv; Osc o[NO], subO; SVF fl[2], fr[2], nf[2]; SVF rs[2][3]; float dr[NO], drT[NO], pan[NO]; float mv = 0, mvR = .1f;
  float ph[12], am[7], amT[7], pe[6], pk[6]; struct Grain { float ph, inc, t, dt, l, r; } g[9]; float air = 0;
  uint32_t ns = 1; const uint8_t* P = nullptr; float sr = 48000; int nIdx = 0;
  inline float noise() { ns ^= ns << 13; ns ^= ns >> 17; ns ^= ns << 5; return (float)(ns >> 8) * (1.f / 16777216.f) * 2.f - 1.f; }
  inline float uni() { return noise() * .5f + .5f; }
  void grain(Grain& x, float f, bool first) {
    const float len = (0.09f + u127(P[PF_IDEC]) * 1.4f) * (0.6f + uni() * .8f); int k = (int)(uni() * (2.99f + u127(P[PF_INDEX]) * 5.f)); if (k > 7) k = 7;
    x.inc = f * CLOUD_R[k] * exp2f_((noise() * u127(P[PF_DET]) * 14.f) / 1200.f) / sr; x.dt = 1.f / (len * sr); x.t = first ? uni() : 0; const float p = noise() * .85f, a = (.55f + .45f * uni()) / (1.f + .55f * (CLOUD_R[k] > 1 ? CLOUD_R[k] - 1 : 0)); x.l = a * sqrtf_(.5f - .5f * p); x.r = a * sqrtf_(.5f + .5f * p);
  }
  void start(const uint8_t* patch, float midi, float velocity, float rate, int noteIdx, float glideFrom, uint32_t seed) {
    P = patch; sr = rate; nIdx = noteIdx; note = (int)(midi + .5f); vel = velocity; age = 0; ns = seed | 1; for (int i = 0; i < 4; i++) noise();
    int oct = (int)P[PF_OCT] - 64; f0 = mtof(midi + 12.f * oct);
    freq = glideFrom > 0 ? glideFrom : f0; glideK = onem(1.f / maxf(1.f, (0.004f + tSec(P[PF_GLIDE]) * 0.12f) * sr));
    const int eng = P[PF_ENG]; const bool struck = eng == E_FM;
    amp.setSR(sr); fenv.setSR(sr);
    amp.set(tSec(P[PF_A]), struck ? 1.f : tSec(P[PF_D]), struck ? 1.f : u127(P[PF_S]), tSec(P[PF_R])); amp.v = 0; amp.on();
    fenv.set(0.002f + tSec(P[PF_FA]) * 0.6f, tSec(P[PF_FD]), u127(P[PF_S]) * 0.4f, tSec(P[PF_R])); fenv.v = 0; fenv.on();
    const float sp = eng == E_BASS ? 0.f : u127(P[PF_SPREAD]);
    for (int i = 0; i < NO; i++) { o[i].ph = uni(); o[i].tri = 0; dr[i] = noise(); drT[i] = noise(); pan[i] = ((i & 1) ? 1.f : -1.f) * (.35f + .65f * (float)(i / 2) / 2.f) * sp; }
    subO.ph = 0; subO.tri = 0; for (auto& x : ph) x = struck ? 0.f : uni();
    for (int i = 0; i < 2; i++) { fl[i].reset(); fr[i].reset(); nf[i].reset(); for (auto& r : rs[i]) r.reset(); }
    mv = uni(); mvR = .035f + .10f * uni(); air = 0; for (int k = 0; k < 7; k++) { am[k] = 0; amT[k] = uni(); }
    for (auto& x : g) grain(x, freq, true);
    if (struck) { const Struck& S = STRUCK[mini(9, P[PF_RATIO] * 10 / 128)]; const float T = tSec(P[PF_D]) * .55f * powf_(261.6f / f0, .35f), damp = .35f + 1.9f * (1.f - u127(P[PF_IDEC])), br = powf_(u127(P[PF_INDEX]), 1.2f) * (.45f + .75f * vel);
      for (int k = 0; k < 6; k++) { float a = S.a[k]; if (k) a *= powf_(maxf(br * 1.7f, .001f), .5f + .28f * k); pe[k] = f0 * S.r[k] < sr * .42f ? a : 0.f; pk[k] = 1.f - onem((1.f + (S.k[k] - 1.f) * damp) / maxf(1.f, T * sr)); } }
    gain = eng == E_FM ? .30f : eng == E_BOWED ? .55f : eng == E_CHOIR ? .075f : eng == E_GLASS ? .16f : eng == E_CLOUD ? .16f : eng == E_BASS ? .42f : .26f;
    gain *= .25f + 1.5f * u127(P[PF_LVL]); on = true;
  }
  void release() { amp.off(); fenv.off(); }
  void kill() { amp.kill(); }
  // adds stereo; cents = the part's shared wow for this block, every oscillator drifts a little on its own on top
  void render(float* oL, float* oR, int n, float cents, float cutMul) {
    if (!on) return; const uint8_t* p = P; const int eng = p[PF_ENG]; const float isr = 1.f / sr;
    const float war = u127(p[PF_WARBLE]), det = u127(p[PF_DET]); const float vibD = eng == E_LEAD ? 0.f : 0.f; (void)vibD;
    mv += mvR * n * isr; mv -= floorf_(mv); const float slow = sinp(mv);
    if ((age & ~255) != ((age - n) & ~255) || age == 0) for (int i = 0; i < NO; i++) if (uni() < .05f) drT[i] = noise();
    for (int i = 0; i < NO; i++) dr[i] += (drT[i] - dr[i]) * n * .9f * isr;
    const float pr = exp2f_(cents * (1.f / 1200.f));
    const float fc0 = expMap(p[PF_CUT], 60.f, 15000.f) * powf_(f0 / 261.6f, 0.4f) * cutMul * exp2f_(slow * war * .8f + (vel - .8f) * .9f), envOct = u127(p[PF_ENV]) * 4.5f;
    const float res = u127(p[PF_RES]), q2 = 1.31f + res * res * 7.f, nz = u127(p[PF_NOISE]);
    const int w1 = p[PF_W1], w2 = p[PF_W2];
    if (eng == E_FM) {                                     // ---- struck: six partials, each a slowly beating pair, one left and one right
      const Struck& S = STRUCK[mini(9, p[PF_RATIO] * 10 / 128)]; float inc[12]; for (int k = 0; k < 6; k++) { const float f = freq * pr * S.r[k], b = (.10f + .55f * det) * (1.f + .35f * k) * .5f; inc[k * 2] = (f - b) * isr; inc[k * 2 + 1] = (f + b) * isr; }
      const float w = .5f + .5f * u127(p[PF_SPREAD]), wc = 1.f - w; const float mal = 1.f - onem(1.f / (.0022f * sr)); if (age == 0) { air = (.10f + .5f * nz) * (.4f + .6f * vel); nf[0].set(minf(f0 * 3.2f, 5200.f), .8f, sr); }
      for (int i = 0; i < n; i++) { const float a = amp.tick(); if (!amp.active()) { on = false; return; } float l = 0, r = 0;
        for (int k = 0; k < 6; k++) if (pe[k] > 1e-5f) { const float x = sinp(ph[k * 2]) * pe[k], y = sinp(ph[k * 2 + 1]) * pe[k]; if (k & 1) { l += y; r += x; } else { l += x; r += y; } ph[k * 2] += inc[k * 2]; ph[k * 2 + 1] += inc[k * 2 + 1]; if (ph[k * 2] >= 1) ph[k * 2] -= 1; if (ph[k * 2 + 1] >= 1) ph[k * 2 + 1] -= 1; pe[k] *= pk[k]; }
        const float m = air > 1e-5f ? nf[0].bp(noise()) * air : 0.f; air *= mal; const float gg = a * gain * vel; oL[i] += (l * w + r * wc + m) * gg; oR[i] += (r * w + l * wc + m) * gg; age++; }
      if (pe[0] < 2e-5f && age > 400) on = false; return;
    }
    if (eng == E_GLASS) {                                  // ---- standing glass: seven partials that breathe on their own
      const int set = mini(5, p[PF_RATIO] * 6 / 128); const float tilt = .30f + .62f * u127(p[PF_INDEX]); float inc[7], dA[7], lv = 1; const float fc = fc0 * exp2f_(envOct * fenv.v);
      for (int k = 0; k < 7; k++) { const float f = freq * pr * STAND[set][k] * exp2f_(dr[k % NO] * (1.5f + det * 9.f) / 1200.f); inc[k] = f * isr; const float x = f / fc; float t = lv / (1.f + x * x * x * x); lv *= tilt; if (f > sr * .42f) t = 0; ph[7 + (k % 5)] += 0; amT[k] += (.03f + .045f * ((k * 5) % 7)) * n * isr * (.5f + war * 1.8f); if (amT[k] >= 1) amT[k] -= 1; const float br = k == 0 ? .8f + .2f * sinp(amT[k]) : .5f + .5f * sinp(amT[k]); dA[k] = (t * br - am[k]) / n; }
      const float sp = u127(p[PF_SPREAD]) * .8f, ng = nz * .5f; if ((age & 63) == 0 || age < n) for (int c = 0; c < 2; c++) nf[c].set(minf(f0 * 2.f, 6000.f), 2.2f, sr);
      for (int i = 0; i < n; i++) { const float a = amp.tick(); fenv.tick(); if (!amp.active()) { on = false; return; } freq += (f0 - freq) * glideK; float l = 0, r = 0;
        for (int k = 0; k < 7; k++) { am[k] += dA[k]; const float x = sinp(ph[k]) * am[k], pn = k ? ((k & 1) ? sp : -sp) : 0.f; l += x * (1.f - pn); r += x * (1.f + pn); ph[k] += inc[k]; if (ph[k] >= 1) ph[k] -= 1; }
        if (ng > .002f) { l += nf[0].bp(noise()) * ng; r += nf[1].bp(noise()) * ng; } const float gg = a * gain * vel; oL[i] += l * gg; oR[i] += r * gg; age++; }
      return;
    }
    if (eng == E_CLOUD) {                                  // ---- a cloud of short sine grains round the note
      for (int c = 0; c < 2; c++) { fl[c].set(fc0, .7f, sr); fr[c].set(fc0, .7f, sr); }
      for (int i = 0; i < n; i++) { const float a = amp.tick(); if (!amp.active()) { on = false; return; } float l = 0, r = 0;
        for (auto& x : g) { const float w = x.t * (1.f - x.t) * 4.f, s = sinp(x.ph) * w * w; l += s * x.l; r += s * x.r; x.ph += x.inc * pr; if (x.ph >= 1) x.ph -= 1; x.t += x.dt; if (x.t >= 1.f) grain(x, f0, false); }
        const float gg = a * gain * vel; oL[i] += fl[0].lp(l) * gg; oR[i] += fr[0].lp(r) * gg; age++; }
      return;
    }
    if (eng == E_BOWED) {                                  // ---- bowed metal: two noises, one a side, through three resonances each
      const int set = mini(3, p[PF_RATIO] * 4 / 128); const float rq = 30.f + res * 190.f, f = freq * pr, ex = .9f / sqrtf_(rq) * (.35f + .65f * nz) * 2.2f, sn = .16f * (1.f - nz * .5f);
      for (int c = 0; c < 2; c++) { for (int k = 0; k < 3; k++) rs[c][k].set(minf(f * BOW_SETS[set][k] * (1.f + (c ? .0011f : -.0011f) * (1 + k) + dr[k] * .0016f), sr * .44f), rq / (1.f + .6f * k), sr); fl[c].set(fc0, .6f, sr); }
      const float i0 = f * isr, b1 = .72f + .28f * sinp(mv * 2.f), b2 = .5f + .3f * slow;
      for (int i = 0; i < n; i++) { const float a = amp.tick(); if (!amp.active()) { on = false; return; } const float x = noise() * ex, y = noise() * ex, s = sinp(ph[0]) * sn; ph[0] += i0; if (ph[0] >= 1) ph[0] -= 1;
        const float l = rs[0][0].bp(x) * b1 + rs[0][1].bp(x) * b2 * .7f + rs[0][2].bp(x) * .32f + s, r = rs[1][0].bp(y) * b1 + rs[1][1].bp(y) * b2 * .7f + rs[1][2].bp(y) * .32f + s, gg = a * gain * vel; oL[i] += fl[0].lp(l) * gg; oR[i] += fl[1].lp(r) * gg; age++; }
      return;
    }
    // ---- oscillators into a stereo 24 dB filter: pads, voices, leads, basses
    const int uni_ = eng == E_BASS ? 1 : eng == E_LEAD ? 2 : (p[PF_UNI] >= 2 ? 6 : 4); static const float OFF[6] = {-.22f, .25f, -.62f, .66f, -1.f, .94f};
    float m2 = u127(p[PF_MIX]) * .8f; const float norm = 1.f / sqrtf_((float)uni_), sub = nIdx == 0 ? u127(p[PF_SUB]) : 0.f, pwm = u127(p[PF_PWM]) * .42f; float rt[6], gl[6], gr_[6];
    for (int k = 0; k < uni_; k++) { rt[k] = exp2f_((OFF[k] * det * 22.f + dr[k] * (1.2f + war * 6.f)) / 1200.f); const float amp2 = (k & 1) ? m2 * 1.0f + (1.f - m2) * .0f + (eng == E_BASS ? 0 : .25f) : 1.f; gl[k] = norm * amp2 * sqrtf_(.5f - .5f * pan[k]) * 1.41f; gr_[k] = norm * amp2 * sqrtf_(.5f + .5f * pan[k]) * 1.41f; }
    const float pw = .5f + pwm * sinp(mv * 3.f); const float vb = eng == E_LEAD ? minf(1.f, age * isr * .9f) * u127(p[PF_VIB]) * 16.f : 0.f; air += 5.1f * n * isr; air -= floorf_(air); const float vr = vb > .01f ? exp2f_(vb * sinp(air) / 1200.f) : 1.f;
    const float ng = nIdx == 0 ? nz * (eng == E_CHOIR ? .55f : .30f) : 0.f; if (ng > 0.f) for (int c = 0; c < 2; c++) nf[c].set(minf((eng == E_CHOIR ? 2600.f : f0 * 2.2f), 7000.f), .9f, sr);
    for (int i = 0; i < n; i++) {
      freq += (f0 - freq) * glideK; const float dt = minf(freq * pr * vr * isr, .24f), a = amp.tick(); if (!amp.active()) { on = false; return; } const float fe = fenv.tick(); float l = 0, r = 0;
      for (int k = 0; k < uni_; k++) { const float x = o[k].tick((k & 1) ? w2 : w1, dt * rt[k], (k & 1) ? 1.f - pw : pw); l += x * gl[k]; r += x * gr_[k]; }
      if (sub > .01f) { const float s = subO.tick(W_SINE, dt * (eng == E_BASS ? 1.f : .5f)) * sub * (eng == E_BASS ? 1.5f : .7f); l += s; r += s; }
      if (ng > .001f) { l += nf[0].bp(noise()) * ng; r += nf[1].bp(noise()) * ng; }
      if ((age & 15) == 0) { const float fc = fc0 * exp2f_(envOct * fe); fl[0].set(fc * 1.02f, .541f, sr); fr[0].set(fc * .98f, .541f, sr); fl[1].set(fc * 1.02f, q2, sr); fr[1].set(fc * .98f, q2, sr); }
      l = fl[1].lp(fl[0].lp(l)); r = fr[1].lp(fr[0].lp(r)); if (eng == E_BASS) { l = tanhf_(l * 1.15f) * .92f; r = l; }
      const float gg = a * gain * vel; oL[i] += l * gg; oR[i] += r * gg; age++;
    }
  }
};

// ------------------------------------------------------------------ drums
struct DrumVoice {
  bool on = false; int v = 0; float t = 0, sr = 48000, vel = 1, len = 0.5f; uint32_t ns = 7; const Kit* k = nullptr;
  float ph = 0, ph2 = 0, mph[6] = {0, 0, 0, 0, 0, 0}; SVF f1, f2; float pitch = 0;
  inline float noise() { ns ^= ns << 13; ns ^= ns >> 17; ns ^= ns << 5; return (float)(ns >> 8) * (1.f / 16777216.f) * 2.f - 1.f; }
  void start(int voice, const Kit* kit, float velocity, float rate, uint32_t seed) {
    v = voice; k = kit; vel = velocity; sr = rate; t = 0; ns = seed | 1; ph = ph2 = 0; for (auto& m : mph) m = 0; f1.reset(); f2.reset(); on = true;
    float tone = u127(k->tone), ht = u127(k->ht);
    switch (v) {
      case 1: f1.set(1800 + tone * 3500, 1.2f, sr); len = 0.12f + u127(k->sn) * 0.25f; break;
      case 2: f1.set(7000 + ht * 3000, 0.9f, sr); len = 0.05f + ht * 0.04f; break;
      case 3: f1.set(6500 + ht * 2500, 0.9f, sr); len = 0.35f + ht * 0.2f; break;
      case 4: f1.set(1300, 2.5f, sr); len = 0.25f; break;
      case 5: f1.set(1700, 6, sr); len = 0.05f; break;
      case 7: f1.set(2400, 3, sr); len = 0.3f; break;
      case 8: f1.set(7000, 1.6f, sr); len = 0.09f; break;
      case 10: f1.set(800, 3, sr); len = 0.25f; break;
      default: len = 0.5f;
    }
    if (v == 9) pitch = 900 + velocity * 1600;
  }
  // adds into out; returns false when finished
  void render(float* out, int n) {
    if (!on) return; const float isr = 1.f / sr; float kp = u127(k->kp), kd = u127(k->kd), kc = u127(k->kc), st = u127(k->st), metal = u127(k->metal);
    for (int i = 0; i < n; i++) {
      float y = 0, e;
      switch (v) {
        case 0: { float lo = 38 + kp * 26, d = 0.16f + kd * 0.95f; float f = lo + lo * 2.6f * expf_(-t / (0.035f + kd * 0.04f)); ph += f * isr; ph -= floorf_(ph);
          e = expf_(-t / (d * 0.32f)); y = sinp(ph) * e * 0.95f; if (t < 0.012f) y += noise() * kc * 0.45f * (1.f - t / 0.012f); if (t > d * 1.8f) on = false; break; }
        case 1: { float tf = 150 + st * 120; float f = tf + tf * 0.6f * expf_(-t / 0.03f); ph += f * isr; ph -= floorf_(ph);
          y = (2.f * absf(2.f * ph - 1.f) - 1.f) * 0.45f * expf_(-t / 0.04f) + f1.bp(noise()) * 1.4f * expf_(-t / (len * 0.3f)); if (t > len * 2.f) on = false; break; }
        case 2: case 3: { float m = 0; static const float MF[6] = {205.3f, 304.4f, 369.6f, 522.7f, 540.f, 800.f};
          for (int q = 0; q < 6; q++) { mph[q] += MF[q] * 1.7f * isr; mph[q] -= floorf_(mph[q]); m += mph[q] < 0.5f ? 1.f : -1.f; }
          float src = noise() * (1.f - metal * 0.6f) + m * 0.16f * metal; y = f1.hp(src) * 0.55f * expf_(-t / (len * 0.3f)) * (t < 0.002f ? t / 0.002f : 1.f); if (t > len * 2.f) on = false; break; }
        case 4: { float g = 0; const float o[3] = {0, 0.011f, 0.023f}; for (int q = 0; q < 3; q++) if (t >= o[q]) g += (q == 2 ? 0.9f : 0.6f) * expf_(-(t - o[q]) / (q == 2 ? 0.06f : 0.005f));
          y = f1.bp(noise()) * g * 1.6f; if (t > 0.4f) on = false; break; }
        case 5: { ph += 1700 * isr; ph2 += 480 * isr; ph -= floorf_(ph); ph2 -= floorf_(ph2); y = f1.bp((2 * absf(2 * ph - 1) - 1) * 0.6f + (ph2 < .5f ? .3f : -.3f)) * 3.f * expf_(-t / 0.012f); if (t > 0.08f) on = false; break; }
        case 6: { float tf = 80 + st * 60; float f = tf + tf * 1.2f * expf_(-t / 0.05f); ph += f * isr; ph -= floorf_(ph); y = sinp(ph) * 0.8f * expf_(-t / 0.1f); if (t > 0.5f) on = false; break; }
        case 7: { float cf = 240 + u127(k->tone) * 200; mph[0] += cf * 3.14f * isr; mph[0] -= floorf_(mph[0]); ph += (cf + sinp(mph[0]) * 900) * isr; ph -= floorf_(ph);
          y = f1.bp(ph < 0.5f ? 1.f : -1.f) * 1.2f * expf_(-t / 0.06f) + noise() * 0.1f * expf_(-t / 0.03f); if (t > 0.35f) on = false; break; }
        case 8: { float a = t < 0.012f ? t / 0.012f : expf_(-(t - 0.012f) / 0.03f); y = f1.bp(noise()) * a * 0.9f; if (t > 0.15f) on = false; break; }
        case 9: { float f = pitch * (1.f + 1.2f * minf(1.f, t / 0.04f)); ph += f * isr; ph -= floorf_(ph); y = sinp(ph) * 0.4f * expf_(-t / 0.015f); if (t > 0.1f) on = false; break; }
        case 10: { ph += 540 * isr; ph2 += 800 * isr; ph -= floorf_(ph); ph2 -= floorf_(ph2); y = f1.bp((ph < .5f ? 1.f : -1.f) + (ph2 < .5f ? 1.f : -1.f)) * 0.35f * expf_(-t / 0.08f); if (t > 0.4f) on = false; break; }
      }
      out[i] += y * vel * 0.5f; t += isr;
      if (!on) return;
    }
  }
};

// ------------------------------------------------------------------ textures (continuous beds + events)
struct Texture {
  int type = 0; float sr = 48000, t = 0, swell = 1, swellT = 1, mot = 0.5f; uint32_t ns = 99; SVF f1, f2; OnePole lp, lp2; float ph[4] = {0, 0, 0, 0};
  float drops[8][3]; int key = 2;
  inline float noise() { ns ^= ns << 13; ns ^= ns >> 17; ns ^= ns << 5; return (float)(ns >> 8) * (1.f / 16777216.f) * 2.f - 1.f; }
  Texture() { for (auto& d : drops) d[0] = d[1] = d[2] = 0; }
  void event(float vel) { swellT = 1.4f + vel; if (type == 1 || type == 2) for (int i = 0; i < 4; i++) addDrop(); }
  void addDrop() { for (auto& d : drops) if (d[1] <= 0) { d[0] = 1800 + (noise() * 0.5f + 0.5f) * 2400; d[1] = 0.02f + (noise() * .5f + .5f) * 0.05f; d[2] = 0; return; } }
  void render(float* out, int n, float level, float tone) {
    const float isr = 1.f / sr;
    for (int i = 0; i < n; i++) {
      swell += (swellT - swell) * 0.00005f; swellT += (1.f - swellT) * 0.00002f;
      float y = 0; t += isr;
      switch (type) {
        case 0: { float s = 0.05f + mot * 0.1f; ph[0] += s * isr; ph[1] += 0.031f * isr; if ((i & 15) == 0) f1.set(600 + 400 * sinp(ph[0]) + 250 * sinp(ph[1]), 1.6f, sr); y = f1.bp(noise()) * (0.55f + 0.45f * sinp(ph[0] * 1.7f)); break; }
        case 1: { if ((i & 15) == 0) f1.set(3000, 0.6f, sr); y = f1.lp(noise() - lp.lp(noise())) * 0.18f; if (((ns >> 3) & 4095) < 2) addDrop(); break; }
        case 2: { float c = 0; if (((ns >> 5) & 8191) < 2) c = noise() * 0.5f; ph[2] = ph[2] * 0.6f + c; ph[3] += (ph[2] - ph[3]) * 0.35f; y = ph[3] * 0.05f + lp.lp(noise()) * 0.22f; if (t < isr * 2) lp.setLP(90, sr); break; }   // soft dust, never sharp
        case 3: { if (t < isr * 2) { lp.setLP(11000, sr); lp2.setLP(2500, sr); } float x = noise(); y = (lp.lp(x) - lp2.lp(x)) * 0.16f * (0.96f + 0.04f * sinp(t * 0.4f)); break; }
        case 4: { float w = 0.06f + mot * 0.1f; ph[0] += w * isr; float s = 0.5f + 0.5f * sinp(ph[0]); if ((i & 15) == 0) f1.set(300 + 1100 * s, 0.6f, sr); y = f1.lp(noise()) * (0.15f + 0.6f * s); break; }
        case 5: { ph[0] += (0.07f + mot * 0.2f) * isr; if ((i & 15) == 0) f1.set(1400 + 900 * sinp(ph[0]), 7, sr); ph[1] += (1100 + 700 * sinp(ph[0] * 0.7f)) * isr; ph[1] -= floorf_(ph[1]);
          y = f1.bp(noise()) * 0.8f + sinp(ph[1]) * 0.035f * (0.6f + 0.4f * sinp(t * 7)); break; }
        case 6: { float r = mtof(33.f + key); float s = 0; for (int k = 0; k < 3; k++) { ph[k] += r * (k == 0 ? 1 : k == 1 ? 1.5f : 2.f) * (1.f + 0.003f * k) * isr; ph[k] -= floorf_(ph[k]); s += (2 * ph[k] - 1) * 0.12f / (k + 1); }
          ph[3] += (0.04f + mot * 0.08f) * isr; if ((i & 15) == 0) f1.set(260 + 140 * sinp(ph[3]), 2, sr); y = f1.lp(s); break; }
      }
      for (auto& d : drops) if (d[1] > 0) { d[2] += d[0] * isr; d[0] *= 0.99997f; y += sinp(d[2]) * d[1]; d[1] *= 0.9985f; if (d[1] < 1e-4f) d[1] = 0; }
      if ((i & 15) == 0) f2.set(400 * powf_(45.f, tone), 0.5f, sr);
      out[i] += f2.lp(y) * level * swell;
    }
  }
};

} // namespace andro
