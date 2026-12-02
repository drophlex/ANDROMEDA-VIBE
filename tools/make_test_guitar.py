"""Writes tests/guitar.wav: a plucked-string riff made here with Karplus-Strong synthesis
(24 s, 48 kHz, mono, 16-bit). Our own test signal for the audio-input demos; free to share (CC0)."""
import wave, struct, random, math, sys
SR = 48000; DUR = 24.0; N = int(SR * DUR)
random.seed(7)
out = [0.0] * N
riff = [(40, 0.0), (47, 0.5), (52, 1.0), (55, 1.5), (52, 2.0), (47, 2.5), (45, 3.0), (52, 3.5)]  # midi note, beat
bpm = 120.0; beat = 60.0 / bpm
def pluck(start, midi, length=1.6, amp=0.5):
    f = 440.0 * 2 ** ((midi - 69) / 12); n = max(2, int(SR / f))
    buf = [random.uniform(-1, 1) for _ in range(n)]; i0 = int(start * SR)
    for k in range(int(length * SR)):
        j = k % n; nxt = (j + 1) % n
        v = buf[j]; buf[j] = 0.996 * 0.5 * (buf[j] + buf[nxt])
        if i0 + k < N: out[i0 + k] += amp * v
t = 0.0
while t < DUR - 2:
    for m, b in riff:
        s = t + b * beat
        if s < DUR - 1.6: pluck(s, m)
    t += 4 * beat
peak = max(abs(x) for x in out) or 1.0
w = wave.open(sys.argv[1], "wb"); w.setnchannels(1); w.setsampwidth(2); w.setframerate(SR)
w.writeframes(b"".join(struct.pack("<h", int(32767 * 0.8 * x / peak)) for x in out)); w.close()
