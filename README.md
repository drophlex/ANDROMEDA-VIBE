<h1 align="center">A N D R O M E D A · Vibe</h1>
<p align="center"><i>an ambient instrument, a native Vibe for VIBE FM · un instrumento ambient, Vibe nativo para VIBE FM</i><br>
DARK FUNK DURCAL DESIGN · CREATED AT <b>POLARIS SOUND LAB</b> · YUCATÁN, MÉXICO<br>
<a href="https://www.instagram.com/polaris.sound.lab/">Instagram @polaris.sound.lab</a> · <a href="https://www.youtube.com/PolarisSoundLab">YouTube PolarisSoundLab</a></p>

<p align="center">
<a href="https://github.com/drophlex/ANDROMEDA-VIBE/releases/latest"><b>⤓ Download (.zip / .wasm)</b></a> &nbsp;·&nbsp;
<a href="https://cdn.jsdelivr.net/gh/drophlex/ANDROMEDA-VIBE@main/docs/video/ANDROMEDA-VIBE-demo.mp4"><b>▶ Hear it (62 s)</b></a> &nbsp;·&nbsp;
<a href="manual/ANDROMEDA-Vibe-Manual-EN.pdf"><b>📘 Manual (EN)</b></a> &nbsp;·&nbsp;
<a href="manual/ANDROMEDA-Vibe-Manual-ES.pdf"><b>Manual (ES)</b></a> &nbsp;·&nbsp;
<a href="https://www.paypal.com/cgi-bin/webscr?cmd=_xclick&business=drophlex%40gmail.com&item_name=Support%20ANDROMEDA&currency_code=USD&no_shipping=1"><b>♥ Donate</b></a>
</p>

<p align="center"><img src="docs/images/stage.png" width="900" alt="ANDROMEDA: the stage"></p>

**English** · [Español](#español)

Sixty handmade ambient sounds laid out as a **star map**: touch a star and a part takes its sound while the music keeps playing. Old tape, soft choirs, glass, struck metal, rooms with nobody in them – always in key. Press **PLAY** and a whole piece is already there: drums, bass, pad, voice, bells, lead and texture, in one of **13 moods**. Turn on **AUTO** and the MUSE keeps writing from *your* pattern. Watch the **Space Tape** turn while your guitar runs through it.

It runs in your DAW through VIBE FM VST, in the browser (the Playground) and on the VIBE FM hardware – the same `.wasm`. The engine is the one of the [web version, the Mac app / VST3 / AU and the FM-1 firmware](https://github.com/drophlex/ANDROMEDA).

> **🏆 ANDROMEDA is in the VIBE Box Challenge.** Voting on The Firmware Hub runs **28 December 2026 – 10 January 2027**: [vote for it here](https://thefirmwarehub.com/lab/#contest) – one hub account, one vote (a link by mail, no password). Like it already? Give it a ♡ on [its card](https://thefirmwarehub.com/platform/#instruments) and tell a friend who makes music.
>
> **🏆 ANDROMEDA participa en el VIBE Box Challenge.** La votación en The Firmware Hub es del **28 de diciembre de 2026 al 10 de enero de 2027**: [vota aquí](https://thefirmwarehub.com/lab/#contest) – una cuenta del hub, un voto (un enlace por correo, sin contraseña).

## ⚡ Quick start

1. Download `andromeda.zip` from the [latest release](https://github.com/drophlex/ANDROMEDA-VIBE/releases/latest).
2. **DAW:** drop the `.zip` onto the VIBE FM VST window. **Browser:** drop `andromeda.wasm` onto the device in the Playground.
3. **PLAY.** MOOD < > (F4 / F5) for another world, SONG (F2) for a whole new piece, AUTO (F3) and let it grow.
4. Play the keys over it: the selected part (A) plays along, in key.

## What it uses that the FM-1 can't

| VIBE feature | in ANDROMEDA |
|---|---|
| **480 × 320 screen** | six pages (PLAY · SOUND · TAPE · FX · MIX · SEQ) in the original ANDROMEDA look; the VISION – sand on a Chladni plate that gathers on the nodal lines of each chord (cymatics), a harmonograph, an attractor – drawn from the music; the Space Tape as on the FM-1 |
| **16 pads** | scenes A–H and eight live moves (freeze, tape stop, spin, fill, NOVA, eclipse, spring kick, FX) – or the 16 steps on SEQ, or the mutes on MIX |
| **4 knobs + A / B / DATA** | the page's values · A the part, B its sound, DATA the scene – as on every Vibe |
| **Audio inputs (IN 1 / IN 2)** | the INPUT part: your guitar, voice or synth through its own filter, the Space Tape and the Cosmos hall (the sidechain in the plug-in) |
| **MIDI out** | every note of every part, sample-exact – a channel a part (drums 10, bass 1, pad 2, voice 3, bells 4, lead 5) or all on channel 1 – and MIDI clock |
| **CV / Gate** | 1 V/oct and gate from the part you choose |
| **The DAW's song position** | the DAW's tempo; PLAY / STOP stay ANDROMEDA's own, as in XO, and line up with the DAW when both play |
| **The stage** | the map of sounds – dark on the left, light on the right, struck below, standing above; the five parts are the red constellation, drag one to another star – or the vision (cymatics, harmonograph, attractor), PICK A MOOD, ALIGN SCENE / SONG, the scenes, DRIFT · HAZE · BLOOM · GRAVITY, the nebula pad and the live moves – click anything |
| **The Editor** | 77 automatable parameters on 12 cards, the mixer (SDK 11), the envelope as a curve, ALIGN / SONG / FREEZE / SPIN buttons |
| **Extra memory** | 8 scenes × 8 parts × 32 steps, a 32-entry song, 60 sounds, the tape's 5 s of loop |

## Controls

| | |
|---|---|
| **KEYS** | the selected part, in key (KEYS: RAW / SNAP / SHIFT – a note outside the scale moves the music to a scale that has it) |
| **PADS 1–8** | scenes A–H on the next bar (SHIFT: copy this scene there) |
| **PADS 9–16** | FREEZE · tape STOP · SPIN · FILL · NOVA · ECLIPSE · KICK · FX |
| **A / B / DATA** | the part / its sound / the scene · SHIFT + A: the mood · SHIFT + B: tempo · **SEQ page:** A the step, B its note, SHIFT + A the part, ENTER the step on / off – the whole sequencer works without pads |
| **Encoders 1–4** | the four values shown (SHIFT: the second row) |
| **F1–F6** | the page's actions, shown on the screen |
| **K1–K6, ◀ ▶** | PLAY · SOUND · TAPE · FX · MIX · SEQ |
| **PLAY / STOP · REC** | ANDROMEDA's own transport · STEP: keys write the selected steps |
| **ENTER** | ALIGN a new scene (SEQ: the step on / off) · held: FOCUS |
| **HOME · MENU · RETURN** | what every control does · credits and donate · the PLAY page |

The full manual: [`manual/`](manual/), in English and Spanish.

## Build it

You need Zig 0.13.0, Node 18+ and the [VIBE FM SDK](https://github.com/Vibe-FM-SDK/vibe-fm-sdk):

```sh
git clone https://github.com/Vibe-FM-SDK/vibe-fm-sdk.git ../vibe-fm-sdk
SDK=../vibe-fm-sdk sh build.sh                       # -> build/andromeda.wasm + .zip
node ../vibe-fm-sdk/tools/vibe-check.mjs build/andromeda.wasm
```

GitHub Actions builds and checks every push, and publishes a release when `andromeda/firmware.json`'s version is new.
**Layout:** `andromeda/main.c` is the Vibe (pages, pads, the tape, the sky, the stage, the two flows); `andromeda/andro_engine.cpp` wraps the engine; `engine/` is the engine shared with the web, the plug-in and the FM-1 (with a MIDI-out tap). `tools/video.mjs` renders the demo video straight from the `.wasm`; `tools/manual.py` the manuals.

Built with the VIBE FM SDK (Apache-2.0, © Sven Trogus). All sound is synthesized: no samples, no artist's or manufacturer's material.

---

## Español

**Sesenta sonidos ambient hechos a mano sobre un mapa de estrellas:** toca una estrella y la parte cambia de sonido sin que pare la música. Cinta vieja, coros suaves, vidrio, metal golpeado, cuartos vacíos – siempre en tono. Presiona **PLAY** y ya hay una pieza completa: batería, bajo, pad, voz, campanas, lead y textura, en uno de **13 moods**. Enciende **AUTO** y la MUSA sigue escribiendo a partir de *tu* patrón. Mira girar la **Space Tape** mientras tu guitarra pasa por ella.

- **Descarga** `andromeda.zip` del [último release](https://github.com/drophlex/ANDROMEDA-VIBE/releases/latest) y arrástralo a VIBE FM VST (o el `.wasm` al Playground).
- **PLAY**, MOOD < > (F4 / F5), SONG (F2) para una pieza nueva, AUTO (F3) para que crezca sola.
- **Pads 1–8:** escenas A–H · **pads 9–16:** freeze, stop de cinta, spin, fill, NOVA, eclipse, kick de resorte, FX.
- **Mapa de sonidos** en el stage: arrastra una estrella roja a otra. **Siete afinaciones** (Editor: Tuning).
- **A** la parte · **B** su sonido · **DATA** la escena · **SHIFT + A** el mood · **ENTER** una escena nueva.
- **IN 1 / IN 2:** tu guitarra o voz por la Space Tape y la sala Cosmos. **MIDI out** de cada parte, **CV / gate**, sincronía con el DAW, **stage** y **Editor**.

El manual completo en español está en [`manual/`](manual/). El programa está en inglés.

**DARK FUNK DURCAL DESIGN · CREADO EN POLARIS SOUND LAB · YUCATÁN, MÉXICO** — Gratis y de código abierto (AGPL-3.0). [Dona con PayPal](https://www.paypal.com/cgi-bin/webscr?cmd=_xclick&business=drophlex%40gmail.com&item_name=Support%20ANDROMEDA&currency_code=USD&no_shipping=1).
