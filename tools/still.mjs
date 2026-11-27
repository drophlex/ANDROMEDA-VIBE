// still.mjs – the stage (or the display) after a scripted run, as a PNG: node still.mjs x.wasm script.json out.png [display]
import fs from 'fs'; import zlib from 'zlib';
const [, , wasmFile, scriptFile, outFile, which] = process.argv;
const S = JSON.parse(fs.readFileSync(scriptFile, 'utf8')); const sr = 48000, block = 128; const files = new Map(); let inst;
inst = new WebAssembly.Instance(new WebAssembly.Module(fs.readFileSync(wasmFile)), { env: { vibe_host_log: () => {}, vibe_host_request: () => {},
  vibe_host_store: (op, np, nl, dp, len) => { const m = inst.exports.memory.buffer, name = Buffer.from(m, np, nl).toString(), f = files.get(name);
    if (op === 0) { if (!f) return -1; const n = Math.min(len, f.length); new Uint8Array(m, dp, n).set(f.subarray(0, n)); return n; }
    if (op === 1) { files.set(name, Buffer.from(new Uint8Array(m, dp, len))); return 0; } if (op === 2) return f ? f.length : -1; return -1; } } });
const e = inst.exports; e.vibe_wasm_init(sr);
const steps = (S.steps || []).filter((s) => s.ev).sort((a, b) => a.t - b.t);
for (let b = 0; b < Math.ceil(S.seconds * sr / block); b++) { const t = b * block / sr;
  while (steps.length && steps[0].t <= t) { const s = steps.shift(); e.vibe_wasm_event(s.ev[0], s.ev[1], s.ev[2], s.ev[0] === 3 ? 0 : s.ev[3] ?? 0, 0); }
  e.vibe_wasm_audio(block, 0); if (b % 12 === 0) e.vibe_wasm_draw();
  if (e.vibe_wasm_midi_out) { const base = e.vibe_wasm_midi_out(), dv = new DataView(e.memory.buffer); dv.setUint32(base + 4, dv.getUint32(base, true), true); } }
let w = 480, h = 320, px;
if (which === 'display') px = new Uint16Array(e.memory.buffer, e.vibe_wasm_draw(), w * h);
else { e.vibe_wasm_draw(); const p = e.vibe_wasm_stage_draw(), info = new DataView(e.memory.buffer, e.vibe_wasm_stage_info(), 8); w = info.getUint16(0, true); h = info.getUint16(2, true); px = new Uint16Array(e.memory.buffer, p, w * h); }
const raw = Buffer.alloc(h * (w * 3 + 1));
for (let y = 0; y < h; y++) for (let x = 0; x < w; x++) { const v = px[y * w + x], o = y * (w * 3 + 1) + 1 + x * 3; raw[o] = (v >> 11) << 3; raw[o + 1] = ((v >> 5) & 63) << 2; raw[o + 2] = (v & 31) << 3; }
const tab = []; for (let n = 0; n < 256; n++) { let c = n; for (let k = 0; k < 8; k++) c = c & 1 ? 0xedb88320 ^ (c >>> 1) : c >>> 1; tab[n] = c >>> 0; }
const crc = (b) => { let r = -1; for (const x of b) r = tab[(r ^ x) & 255] ^ (r >>> 8); return (r ^ -1) >>> 0; };
const chunk = (ty, d) => { const l = Buffer.alloc(4); l.writeUInt32BE(d.length); const td = Buffer.concat([Buffer.from(ty), d]); const c = Buffer.alloc(4); c.writeUInt32BE(crc(td)); return Buffer.concat([l, td, c]); };
const ih = Buffer.alloc(13); ih.writeUInt32BE(w, 0); ih.writeUInt32BE(h, 4); ih[8] = 8; ih[9] = 2;
fs.writeFileSync(outFile, Buffer.concat([Buffer.from([137, 80, 78, 71, 13, 10, 26, 10]), chunk('IHDR', ih), chunk('IDAT', zlib.deflateSync(raw)), chunk('IEND', Buffer.alloc(0))]));
