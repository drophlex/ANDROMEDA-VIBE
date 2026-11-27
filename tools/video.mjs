// video.mjs – renders a Vibe's demo video (1920 x 1080, 30 fps, the firmware's own sound) straight from its .wasm:
// the device's display (2x), the stage, the 16 pads with their lights, and captions. Polaris Sound Lab, 2026.
// The host side (imports, event and audio calls) follows the VIBE FM SDK's tools/wasmtest.mjs (Apache-2.0, © Sven Trogus).
//   node tools/video.mjs build/x.wasm tests/video.json out.mp4
// script: {"seconds": 60, "title": "NAME", "subtitle": "…", "accent": "#FFC76A", "bg": "#07060F",
//          "steps": [{"t":0.3,"ev":[type,id,down,value]}, {"t":1,"caption":"text","dur":4}, …], "daw": {"bpm":120,"at":0}}
import fs from 'fs';
import { spawn } from 'child_process';
const [, , wasmFile, scriptFile, outFile = 'demo.mp4'] = process.argv;
const S = JSON.parse(fs.readFileSync(scriptFile, 'utf8'));
const sr = 48000, block = 128, FPS = 30, W = 1920, H = 1080;
const hex = (s, d) => { const v = parseInt((s || d).replace('#', ''), 16); return [(v >> 16) & 255, (v >> 8) & 255, v & 255]; };
const ACC = hex(S.accent, '#FFC76A'), BG = hex(S.bg, '#07060F');
const files = new Map();
let inst;
inst = new WebAssembly.Instance(new WebAssembly.Module(fs.readFileSync(wasmFile)), { env: {
  vibe_host_log: () => {}, vibe_host_request: () => {},
  vibe_host_store: (op, np, nl, dp, len) => {
    const m = inst.exports.memory.buffer, name = Buffer.from(m, np, nl).toString(), f = files.get(name);
    if (op === 0) { if (!f) return -1; const n = Math.min(len, f.length); new Uint8Array(m, dp, n).set(f.subarray(0, n)); return n; }
    if (op === 1) { files.set(name, Buffer.from(new Uint8Array(m, dp, len))); return 0; }
    if (op === 2) return f ? f.length : -1;
    if (op === 3) { files.delete(name); return 0; }
    return -1;
  } } });
const e = inst.exports;
e.vibe_wasm_init(sr);
const steps = (S.steps || []).filter((s) => s.ev).sort((a, b) => a.t - b.t);
const caps = (S.steps || []).filter((s) => s.caption);
const daw = S.daw;
function dawWrite(b) {
  if (!daw || !e.vibe_wasm_transport) return;
  const bpm = daw.bpm || 120, t = b * block / sr - (daw.at || 0), beat = Math.max(0, t) * bpm / 60, p = e.vibe_wasm_transport(), dv = new DataView(e.memory.buffer);
  dv.setInt32(p, 1, true); dv.setInt32(p + 4, t >= 0 ? 1 : 0, true); dv.setFloat32(p + 8, bpm, true); dv.setInt32(p + 12, 4, true); dv.setInt32(p + 16, 4, true);
  dv.setFloat64(p + 24, beat, true); dv.setFloat64(p + 32, Math.floor(beat / 4) * 4, true); dv.setInt32(p + 40, 0, true);
}
const inWav = S.input ? readWav(scriptFile.replace(/[^/]*$/, '') + S.input) : null;
// ---- the picture: a background drawn once, then per frame the display, the stage and the pads
const bgFrame = Buffer.alloc(W * H * 3);
for (let y = 0; y < H; y++) for (let x = 0; x < W; x++) {
  const o = (y * W + x) * 3, g = 1 - y / H * 0.5, r = Math.hypot(x - W * 0.3, y - H * 0.45) / W;
  for (let c = 0; c < 3; c++) bgFrame[o + c] = Math.min(255, BG[c] * g + ACC[c] * Math.max(0, 0.07 - r * 0.09));
}
const DX = 60, DY = 170, SX = 1080, SY = 170, SW = 800, SH = 450, PX = 1080, PY = 660, PC = 88;
function rect(f, x, y, w, h, c) { for (let j = y; j < y + h; j++) { if (j < 0 || j >= H) continue; for (let i = x; i < x + w; i++) { if (i < 0 || i >= W) continue; const o = (j * W + i) * 3; f[o] = c[0]; f[o + 1] = c[1]; f[o + 2] = c[2]; } } }
rect(bgFrame, DX - 8, DY - 8, 976, 656, [30, 28, 44]); rect(bgFrame, SX - 6, SY - 6, SW + 12, SH + 12, [30, 28, 44]);
const frame = Buffer.alloc(W * H * 3);
function drawFrame() {
  bgFrame.copy(frame);
  const fb = new Uint16Array(e.memory.buffer, e.vibe_wasm_draw(), 480 * 320);
  for (let y = 0; y < 640; y++) { const sy = y >> 1, ro = ((DY + y) * W + DX) * 3; for (let x = 0; x < 960; x++) { const v = fb[sy * 480 + (x >> 1)], o = ro + x * 3; frame[o] = (v >> 11) << 3; frame[o + 1] = ((v >> 5) & 63) << 2; frame[o + 2] = (v & 31) << 3; } }
  const sp = e.vibe_wasm_stage_draw ? e.vibe_wasm_stage_draw() : 0;
  if (sp) { const info = new DataView(e.memory.buffer, e.vibe_wasm_stage_info(), 8), sw = info.getUint16(0, true), sh = info.getUint16(2, true), st = new Uint16Array(e.memory.buffer, sp, sw * sh);
    for (let y = 0; y < SH; y++) { const sy = Math.floor(y * sh / SH), ro = ((SY + y) * W + SX) * 3; for (let x = 0; x < SW; x++) { const v = st[sy * sw + Math.floor(x * sw / SW)], o = ro + x * 3; frame[o] = (v >> 11) << 3; frame[o + 1] = ((v >> 5) & 63) << 2; frame[o + 2] = (v & 31) << 3; } } }
  const pl = e.vibe_wasm_pad_leds(), dv = new DataView(e.memory.buffer);
  for (let k = 0; k < 16; k++) {
    const rgb = dv.getUint32(pl + 4 + k * 4, true), lv = Math.max(0, Math.min(1, dv.getFloat32(pl + 4 + 128 * 4 + k * 4, true)));
    const c = [(rgb >> 16) & 255, (rgb >> 8) & 255, rgb & 255].map((v) => Math.round(26 + (v - 26) * lv));
    const x = PX + (k % 4) * (PC + 12), y = PY + Math.floor(k / 4) * (PC + 12);
    rect(frame, x, y, PC, PC, [20, 18, 30]); rect(frame, x + 4, y + 4, PC - 8, PC - 8, c);
  }
}
// ---- run: audio to a WAV, frames into ffmpeg
const total = Math.ceil(S.seconds * sr / block);
const L = new Float32Array(total * block), R = new Float32Array(total * block);
const raw = outFile + '.video.mkv';
const ff = spawn('ffmpeg', ['-y', '-loglevel', 'error', '-f', 'rawvideo', '-pix_fmt', 'rgb24', '-s', `${W}x${H}`, '-r', String(FPS), '-i', '-', '-c:v', 'libx264', '-preset', 'veryfast', '-crf', '18', '-pix_fmt', 'yuv420p', raw], { stdio: ['pipe', 'inherit', 'inherit'] });
let nextFrame = 0;
async function write(buf) { if (!ff.stdin.write(buf)) await new Promise((r) => ff.stdin.once('drain', r)); }
for (let b = 0; b < total; b++) {
  const t = b * block / sr;
  while (steps.length && steps[0].t <= t) { const s = steps.shift(); e.vibe_wasm_event(s.ev[0], s.ev[1], s.ev[2], s.ev[0] === 3 ? 0 : s.ev[3] ?? 0, s.ev[4] ?? 0); }
  if (inWav) { const io = new Float32Array(e.memory.buffer, e.vibe_wasm_io(), 256 * 4); const o = b * block - Math.round((S.input_at || 0) * sr); const s = new Float32Array(block); if (o >= 0 && o < inWav.length) s.set(inWav.subarray(o, Math.min(inWav.length, o + block))); io.set(s, 0); io.set(s, 768); }
  dawWrite(b);
  e.vibe_wasm_audio(block, inWav ? 3 : 0);
  const io = new Float32Array(e.memory.buffer, e.vibe_wasm_io(), 256 * 3);
  L.set(io.subarray(256, 256 + block), b * block); R.set(io.subarray(512, 512 + block), b * block);
  if (e.vibe_wasm_midi_out) { const base = e.vibe_wasm_midi_out(), dv = new DataView(e.memory.buffer); dv.setUint32(base + 4, dv.getUint32(base, true), true); }
  while ((b + 1) * block / sr >= nextFrame / FPS) { drawFrame(); await write(frame); nextFrame++; }
}
ff.stdin.end(); await new Promise((r) => ff.on('close', r));
// the sound
const wavFile = outFile + '.audio.wav'; { const n = L.length, bf = Buffer.alloc(44 + n * 4);
  bf.write('RIFF', 0); bf.writeUInt32LE(36 + n * 4, 4); bf.write('WAVEfmt ', 8); bf.writeUInt32LE(16, 16); bf.writeUInt16LE(1, 20); bf.writeUInt16LE(2, 22); bf.writeUInt32LE(sr, 24); bf.writeUInt32LE(sr * 4, 28); bf.writeUInt16LE(4, 32); bf.writeUInt16LE(16, 34); bf.write('data', 36); bf.writeUInt32LE(n * 4, 40);
  for (let i = 0; i < n; i++) { bf.writeInt16LE(Math.round(Math.max(-1, Math.min(1, L[i])) * 32767), 44 + i * 4); bf.writeInt16LE(Math.round(Math.max(-1, Math.min(1, R[i])) * 32767), 46 + i * 4); }
  fs.writeFileSync(wavFile, bf); }
// titles and captions (drawtext), the sound, a fade in and out
const font = '/usr/share/fonts/opentype/inter/InterDisplay-Bold.otf', fontR = '/usr/share/fonts/opentype/inter/Inter-Medium.otf';
const esc = (s) => s.replace(/\\/g, '\\\\').replace(/:/g, '\\:').replace(/'/g, '\u2019').replace(/%/g, '\\%').replace(/,/g, '\\,');
const accHex = '0x' + ACC.map((v) => v.toString(16).padStart(2, '0')).join('');
let vf = [`drawtext=fontfile=${font}:text='${esc(S.title)}':x=60:y=52:fontsize=64:fontcolor=${accHex}`];
if (S.subtitle) vf.push(`drawtext=fontfile=${fontR}:text='${esc(S.subtitle)}':x=60:y=124:fontsize=28:fontcolor=0xB8B4D8`);
vf.push(`drawtext=fontfile=${fontR}:text='${esc(S.footer || 'A Vibe for VIBE FM  ·  Polaris Sound Lab  ·  free & open source')}':x=w-tw-60:y=60:fontsize=24:fontcolor=0x8A86B0`);
for (const c of caps) { const a = c.t, b = c.t + (c.dur || 4);
  vf.push(`drawbox=x=60:y=850:w=960:h=110:color=0x000000@0.55:t=fill:enable='between(t,${a},${b})'`);
  vf.push(`drawtext=fontfile=${font}:text='${esc(c.caption)}':x=90:y=872:fontsize=40:fontcolor=white:enable='between(t,${a},${b})'`);
  if (c.sub) vf.push(`drawtext=fontfile=${fontR}:text='${esc(c.sub)}':x=90:y=920:fontsize=26:fontcolor=0xC8C4E8:enable='between(t,${a},${b})'`); }
vf.push(`fade=t=in:st=0:d=0.8`, `fade=t=out:st=${S.seconds - 1.2}:d=1.2`);
const af = `afade=t=in:st=0:d=0.3,afade=t=out:st=${S.seconds - 1.5}:d=1.5,loudnorm=I=-15:TP=-1.2:LRA=11`;
await new Promise((res, rej) => { const p = spawn('ffmpeg', ['-y', '-loglevel', 'error', '-i', raw, '-i', wavFile, '-vf', vf.join(','), '-af', af, '-c:v', 'libx264', '-preset', 'medium', '-crf', '19', '-pix_fmt', 'yuv420p', '-c:a', 'aac', '-b:a', '256k', '-ar', '48000', '-shortest', '-movflags', '+faststart', outFile], { stdio: 'inherit' }); p.on('close', (c) => c ? rej(new Error('ffmpeg ' + c)) : res()); });
fs.rmSync(raw); if (!S.keep_wav) fs.rmSync(wavFile);
console.log('video:', outFile);
function readWav(file) {
  const b = fs.readFileSync(file); let o = 12, fmt = null;
  while (o + 8 <= b.length) { const id = b.toString('ascii', o, o + 4), len = b.readUInt32LE(o + 4), d = o + 8;
    if (id === 'fmt ') fmt = { tag: b.readUInt16LE(d), ch: b.readUInt16LE(d + 2), bits: b.readUInt16LE(d + 14) };
    if (id === 'data') { const by = fmt.bits / 8, n = Math.floor(len / (by * fmt.ch)), a = new Float32Array(n); for (let i = 0; i < n; i++) { const p = d + i * by * fmt.ch; a[i] = fmt.tag === 3 ? b.readFloatLE(p) : b.readInt16LE(p) / 32768; } return a; }
    o = d + len + (len & 1); }
  return null;
}
