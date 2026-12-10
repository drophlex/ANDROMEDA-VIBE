# ANDROMEDA trailer score: dark, slow, beatless-leaning (Selected Ambient Works II territory) – every sound ANDROMEDA's own
import json
END = 59.6; TOTAL = 63.4
EV = []
def ev(t, *e): EV.append({'t': round(t, 4), 'ev': list(e)})
def btn(t, i, hold=0.04): ev(t, 3, i, 1, 0); ev(t + hold, 3, i, 0, 0)
def hold(t0, t1, i): ev(t0, 3, i, 1, 0); ev(t1, 3, i, 0, 0)
def par(t, i, v): ev(t, 10, i, 0, v)
KP = lambda k: 9 + k; F = lambda k: k - 1
PLAY, STOP = 23, 22
P = dict(drift=0, haze=1, energy=6, wow=16, flutter=17, age=18, cos_size=20, cos_vol=23, drums=24, texture=30, pad_echo=34, voice_echo=35, mood=61, chaos=62)
MOOD = lambda i: i / 12
def mood(t, i): par(t, P['mood'], MOOD(i)); btn(t + 0.05, F(1))          # the mood, then ALIGN: a new scene in it
# the room: slower, darker, more tape
for k, v in dict(energy=0.28, wow=0.5, flutter=0.32, age=0.72, cos_size=0.93, cos_vol=0.82, drums=0.5, texture=0.32, haze=0.3, drift=0.5, pad_echo=0.4, voice_echo=0.45, chaos=0.22).items(): par(0.02, P[k], v)
mood(0.05, 9); btn(0.3, PLAY)                               # ABYSS
mood(15.5, 10); btn(16.2, KP(3))                            # CHROME, the tape machine on screen
btn(23.5, F(3)); btn(27.0, F(2)); btn(29.2, F(2))           # SPIN, FREEZE on and off
btn(31.0, KP(1)); mood(31.0, 6)                             # BREATH

mood(46.0, 0)                                               # DRIFT
btn(51.5, KP(4)); hold(52.0, 55.5, F(4))                    # ECLIPSE held
hold(57.3, END, F(5)); btn(END, STOP)                       # tape stop, then STOP
EV.sort(key=lambda s: s['t'])
json.dump({'seconds': TOTAL, 'bpm': 72, 'end': END + 30, 'steps': EV}, open('score.json', 'w'))
