// Runs the real Vibe (.wasm) against score.json: its sound (WAV), its display and stage (two lossless-ish videos), its pads (JSON)
import fs from 'fs'; import { spawn } from 'child_process';
const [, , wasmFile, scoreFile] = process.argv;
const S = JSON.parse(fs.readFileSync(scoreFile, 'utf8'));
const sr = 48000, block = 128, FPS = 30;
const files = new Map(); let inst;
inst = new WebAssembly.Instance(new WebAssembly.Module(fs.readFileSync(wasmFile)), { env: {
  vibe_host_log: () => {}, vibe_host_request: () => {},
  vibe_host_store: (op, np, nl, dp, len) => { const m = inst.exports.memory.buffer, name = Buffer.from(m, np, nl).toString(), f = files.get(name);
    if (op === 0) { if (!f) return -1; const n = Math.min(len, f.length); new Uint8Array(m, dp, n).set(f.subarray(0, n)); return n; }
    if (op === 1) { files.set(name, Buffer.from(new Uint8Array(m, dp, len))); return 0; } if (op === 2) return f ? f.length : -1; if (op === 3) { files.delete(name); return 0; } return -1; } } });
const e = inst.exports; e.vibe_wasm_init(sr);
const steps = S.steps.slice();
function readWav(file) { const b = fs.readFileSync(file); const n = (b.length - 44) / 2, a = new Float32Array(n); for (let i = 0; i < n; i++) a[i] = b.readInt16LE(44 + i * 2) / 32768; return a; }
const kin = S.input ? readWav(S.input) : new Float32Array(0);
function dawWrite(b) { if (S.nodaw) { new DataView(e.memory.buffer).setInt32(e.vibe_wasm_transport(), 0, true); return; } const t = b * block / sr, beat = t * S.bpm / 60, p = e.vibe_wasm_transport(), dv = new DataView(e.memory.buffer);
  dv.setInt32(p, 1, true); dv.setInt32(p + 4, t < S.end - 0.005 ? 1 : 0, true); dv.setFloat32(p + 8, S.bpm, true); dv.setInt32(p + 12, 4, true); dv.setInt32(p + 16, 4, true);
  dv.setFloat64(p + 24, beat, true); dv.setFloat64(p + 32, Math.floor(beat / 4) * 4, true); dv.setInt32(p + 40, 0, true); }
const enc = (name, w, h) => spawn('ffmpeg', ['-y', '-loglevel', 'error', '-f', 'rawvideo', '-pix_fmt', 'rgb24', '-s', `${w}x${h}`, '-r', '30', '-i', '-', '-c:v', 'libx264', '-preset', 'veryfast', '-crf', '10', '-pix_fmt', 'yuv444p', name], { stdio: ['pipe', 'inherit', 'inherit'] });
const scr = enc('screen.mkv', 480, 320); let stg = null, SW = 0, SH = 0;
const sbuf = Buffer.alloc(480 * 320 * 3); let tbuf = null;
async function w(p, buf) { if (!p.stdin.write(buf)) await new Promise((r) => p.stdin.once('drain', r)); }
const pads = [];
function conv(src, dst, n) { for (let i = 0; i < n; i++) { const v = src[i]; dst[i * 3] = (v >> 11) << 3; dst[i * 3 + 1] = ((v >> 5) & 63) << 2; dst[i * 3 + 2] = (v & 31) << 3; } }
const total = Math.ceil(S.seconds * sr / block), L = new Float32Array(total * block), R = new Float32Array(total * block);
let nf = 0;
for (let b = 0; b < total; b++) {
  const t = b * block / sr;
  while (steps.length && steps[0].t <= t) { const s = steps.shift(); e.vibe_wasm_event(s.ev[0], s.ev[1], s.ev[2], s.ev[0] === 3 ? 0 : s.ev[3] ?? 0, s.ev[4] ?? 0); }
  { const io = new Float32Array(e.memory.buffer, e.vibe_wasm_io(), 256 * 4), s = new Float32Array(block), o = b * block; if (o < kin.length) s.set(kin.subarray(o, Math.min(kin.length, o + block))); io.set(s, 0); io.set(s, 768); }
  dawWrite(b); e.vibe_wasm_audio(block, S.input ? 3 : 0);
  const io = new Float32Array(e.memory.buffer, e.vibe_wasm_io(), 256 * 3);
  L.set(io.subarray(256, 256 + block), b * block); R.set(io.subarray(512, 512 + block), b * block);
  if (e.vibe_wasm_midi_out) { const base = e.vibe_wasm_midi_out(), dv = new DataView(e.memory.buffer); dv.setUint32(base + 4, dv.getUint32(base, true), true); }
  while ((b + 1) * block / sr >= nf / FPS) {
    conv(new Uint16Array(e.memory.buffer, e.vibe_wasm_draw(), 480 * 320), sbuf, 480 * 320); await w(scr, sbuf);
    const sp = e.vibe_wasm_stage_draw();
    if (sp) { const info = new DataView(e.memory.buffer, e.vibe_wasm_stage_info(), 8); if (!stg) { SW = info.getUint16(0, true); SH = info.getUint16(2, true); tbuf = Buffer.alloc(SW * SH * 3); stg = enc('stage.mkv', SW, SH); }
      conv(new Uint16Array(e.memory.buffer, sp, SW * SH), tbuf, SW * SH); await w(stg, tbuf); }
    const pl = e.vibe_wasm_pad_leds(), dv = new DataView(e.memory.buffer), row = [];
    for (let k = 0; k < 16; k++) { const rgb = dv.getUint32(pl + 4 + k * 4, true), lv = Math.max(0, Math.min(1, dv.getFloat32(pl + 4 + 128 * 4 + k * 4, true))); row.push([(rgb >> 16) & 255, (rgb >> 8) & 255, rgb & 255, +lv.toFixed(2)]); }
    pads.push(row); nf++;
  }
}
scr.stdin.end(); stg.stdin.end(); await Promise.all([new Promise((r) => scr.on('close', r)), new Promise((r) => stg.on('close', r))]);
fs.writeFileSync('pads.json', JSON.stringify(pads));
const n = L.length, bf = Buffer.alloc(44 + n * 8); bf.write('RIFF', 0); bf.writeUInt32LE(36 + n * 8, 4); bf.write('WAVEfmt ', 8); bf.writeUInt32LE(16, 16); bf.writeUInt16LE(3, 20); bf.writeUInt16LE(2, 22); bf.writeUInt32LE(sr, 24); bf.writeUInt32LE(sr * 8, 28); bf.writeUInt16LE(8, 32); bf.writeUInt16LE(32, 34); bf.write('data', 36); bf.writeUInt32LE(n * 8, 40);
for (let i = 0; i < n; i++) { bf.writeFloatLE(L[i], 44 + i * 8); bf.writeFloatLE(R[i], 48 + i * 8); }
fs.writeFileSync('vibe.wav', bf); console.log('frames', nf, 'stage', SW, SH);
