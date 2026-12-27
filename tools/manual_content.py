# ANDROMEDA · Vibe – the manual's content (English / Spanish). Built by tools/manual.py.
NAME = 'ANDROMEDA'
COLOR = '#FFC76A'
BG = '#07060F'
SHOTS = 'docs/images'
REPO = 'https://github.com/drophlex/ANDROMEDA-VIBE'
DON = 'https://www.paypal.com/cgi-bin/webscr?cmd=_xclick&business=drophlex%40gmail.com&item_name=Support%20ANDROMEDA&currency_code=USD&no_shipping=1'

def build(T, shot, table):
    k = lambda s: f'<span class="k">{s}</span>'
    P = []
    P.append(('cover', f'''
<div><h1>ANDROMEDA</h1><div class="tag">{T('an ambient instrument for VIBE FM', 'un instrumento ambient para VIBE FM')}</div>
<div class="ed">{T('Vibe edition · manual', 'edición Vibe · manual')} · v2.0</div></div>
{shot('stage')}
<div class="credit"><b>DARK FUNK DURCAL DESIGN · {T('CREATED AT', 'CREADO EN')} POLARIS SOUND LAB</b><br>Yucatán, México<br>
Instagram @polaris.sound.lab · YouTube PolarisSoundLab · {REPO}<br><br>
{T('Free and open source (AGPL-3.0). If it makes your music better, a donation keeps the lab running.', 'Gratis y de código abierto (AGPL-3.0). Si mejora tu música, un donativo mantiene vivo el laboratorio.')}<br><br>
<a class="donate" href="{DON}">♥ {T('DONATE', 'DONAR')} · PayPal drophlex@gmail.com</a></div>'''))
    P.append(('', f'''
<h2><span class="n">1</span>{T('What it is', 'Qué es')}</h2>
<p class="lead">{T('Warm, drifting, nostalgic ambient music that writes itself – always in key. Press PLAY and a whole piece is already there: drums, bass, pad, voice, bells, lead and texture, in one of 13 moods. Turn on AUTO and the MUSE keeps writing from your pattern.',
 'Música ambient cálida, flotante y nostálgica que se escribe sola – siempre en tono. Presiona PLAY y ya hay una pieza completa: batería, bajo, pad, voz, campanas, lead y textura, en uno de 13 moods. Enciende AUTO y la MUSA sigue escribiendo a partir de tu patrón.')}</p>
<h3>{T('Install', 'Instalar')}</h3>
<ul>
<li><b>VIBE FM VST</b> ({T('Ableton, any DAW', 'Ableton, cualquier DAW')}): {T('drop', 'arrastra')} <code>andromeda.zip</code> {T('onto the plug-in window.', 'a la ventana del plug-in.')}</li>
<li><b>{T('Browser', 'Navegador')}</b> (VIBE FM Playground): {T('drop', 'arrastra')} <code>andromeda.wasm</code> {T('onto the device.', 'sobre el aparato.')}</li>
<li><b>VIBE Box / VIBE FM</b>: {T('install it from The Firmware Hub, or copy the .zip to the card.', 'instálalo desde The Firmware Hub, o copia el .zip a la tarjeta.')}</li>
</ul>
<p>{T('Downloads', 'Descargas')}: {REPO}/releases/latest</p>
<h3>{T('First minute', 'El primer minuto')}</h3>
<ul>
<li>{k('PLAY')} – {T('the piece starts (TIDAL, a six-part song).', 'empieza la pieza (TIDAL, una canción de seis partes).')}</li>
<li>{k('F4')} / {k('F5')} {T('on PLAY: another mood.', 'en PLAY: otro mood.')} {k('F2')} SONG {T('writes a whole new song in it.', 'escribe una canción nueva en él.')}</li>
<li>{k('F3')} AUTO – {T('the MUSE takes over: parts come and go, melodies grow from yours.', 'la MUSA toma el control: las partes van y vienen, las melodías crecen de las tuyas.')}</li>
<li>{T('Play the keys: the selected part (A) plays along, in key.', 'Toca las teclas: la parte elegida (A) suena encima, en tono.')}</li>
<li>{T('Pads 9-16: FREEZE, tape STOP, SPIN, FILL, NOVA, ECLIPSE, spring KICK, FX.', 'Pads 9-16: FREEZE, STOP de cinta, SPIN, FILL, NOVA, ECLIPSE, KICK de resorte, FX.')}</li>
</ul>
{shot('play_running', T('The PLAY page: the figure – sand on a Chladni plate gathering on the chord’s nodal lines (a harmonograph or an attractor in other scenes) – the mood, the chord, the scenes A–H.', 'La página PLAY: la figura – arena en una placa de Chladni que se junta en las líneas nodales del acorde (un armonógrafo o un atractor en otras escenas) – el mood, el acorde, las escenas A–H.'))}
'''))
    P.append(('', f'''
<h2><span class="n">2</span>{T('The controls', 'Los controles')}</h2>
<p class="lead">{T('The same on every page – and every function works without pads and keys (the VIBE Box has neither).', 'Iguales en todas las páginas – y todo funciona sin pads ni teclas (la VIBE Box no tiene).')}</p>
{table([T('Control', 'Control'), T('What it does', 'Qué hace')], [
 [T('Keys', 'Teclas'), T('play the selected part, in key (KEYS: RAW / SNAP / SHIFT)', 'tocan la parte elegida, en tono (KEYS: RAW / SNAP / SHIFT)')],
 ['Pads 1–8', T('scenes A–H, switched on the bar · SHIFT + pad: copy this scene there', 'escenas A–H, cambian en el compás · SHIFT + pad: copia esta escena ahí')],
 ['Pads 9–16', T('FREEZE · tape STOP (held) · SPIN · FILL · NOVA · ECLIPSE (held) · spring KICK · FX on', 'FREEZE · STOP de cinta (sostenido) · SPIN · FILL · NOVA · ECLIPSE (sostenido) · KICK · FX')],
 ['A', T('the part: DRUMS, BASS, PAD, VOICE, BELLS, LEAD, TEXTURE, INPUT · SHIFT + A: the mood · SEQ: A the step, B its note, SHIFT + A the part, ENTER on / off – no pads needed', 'la parte · SHIFT + A: el mood · SEQ: A el paso, B su nota, SHIFT + A la parte, ENTER on / off – sin necesidad de pads')],
 ['B', T('its sound: 60 sounds, 7 drum kits, 7 textures · SHIFT + B: tempo', 'su sonido: 60 sonidos, 7 kits, 7 texturas · SHIFT + B: tempo')],
 ['DATA', T('the scene (queued for the next bar) · ENTER: ALIGN a new scene', 'la escena (en el siguiente compás) · ENTER: ALIGN una escena nueva')],
 [T('Encoders 1–4', 'Perillas 1–4'), T('the four values on the screen · SHIFT: the second row', 'los cuatro valores en pantalla · SHIFT: la segunda fila')],
 ['F1–F6', T('the page’s actions, written above them', 'las acciones de la página, escritas encima')],
 ['K1–K6', 'PLAY · SOUND · TAPE · FX · MIX · SEQ'],
 ['PLAY / STOP', T('ANDROMEDA’s own, as in XO: the DAW gives the tempo, never starts or stops it', 'propios, como en XO: el DAW da el tempo, nunca lo arranca ni lo detiene')],
 ['REC', T('STEP: the keys write the selected steps (SEQ page)', 'STEP: las teclas escriben los pasos (página SEQ)')],
 ['HOME · MENU · RETURN', T('what every control does · credits and donate · back to PLAY', 'qué hace cada control · créditos y donativo · volver a PLAY')],
 [T('ENTER held', 'ENTER sostenido'), T('FOCUS: walk every control with DATA', 'FOCUS: recorre cada control con DATA')],
])}
{shot('help', T('HOME shows this on the device.', 'HOME lo muestra en el aparato.'), half=True)}
<h3>{T('The map of sounds (the stage)', 'El mapa de sonidos (el stage)')}</h3>
<p>{T('Sixty stars, sixty sounds: dark on the left, light on the right, struck below, standing above. The red constellation is your five parts. Touch a red star to choose that part, drag it to another star and the part takes that sound while the music plays. SHOW THE VISION switches to the figures.', 'Sesenta estrellas, sesenta sonidos: oscuro a la izquierda, claro a la derecha, golpeado abajo, sostenido arriba. La constelación roja son tus cinco partes. Toca una estrella roja para elegir esa parte, arrástrala a otra y la parte toma ese sonido mientras suena la música. SHOW THE VISION cambia a las figuras.')}</p>
<p>{T('Tuning (the Editor, VOICE): the usual piano, pure chords that stand still, sweet sevenths, five wide steps, an old piano, dust, narrow octaves.', 'Tuning (el Editor, VOICE): el piano de siempre, acordes puros que se quedan quietos, séptimas dulces, cinco pasos anchos, un piano viejo, polvo, octavas angostas.')}</p>
'''))
    P.append(('', f'''
<h2><span class="n">3</span>SPACE TAPE</h2>
<p class="lead">{T('A three-head tape echo with a spring, drawn as on the FM-1: the loop of tape runs with its speed, the heads and the spring light with their echoes.', 'Un eco de cinta de tres cabezas con resorte, dibujado como en el FM-1: el loop de cinta corre con su velocidad, las cabezas y el resorte se encienden con sus ecos.')}</p>
{shot('tape', '', half=True)}{shot('tape_freeze', '', half=True)}
<div class="cap">{T('The Space Tape running, and frozen.', 'La Space Tape corriendo, y congelada.')}</div>
{table([T('Knob / key', 'Perilla / tecla'), T('What it does', 'Qué hace')], [
 ['TAPE MODE', T('12 head and spring combinations, like the classic three-head echoes', '12 combinaciones de cabezas y resorte')],
 ['REPEAT RATE · INTENSITY · ECHO VOLUME', T('the tape speed (pitch swoops as it changes), the feedback, the level', 'la velocidad (con su barrido de tono), la realimentación, el nivel')],
 ['SHIFT: WOW · FLUTTER · TAPE AGE · REVERB', T('the tape’s motion, its age (darker, dropouts), the spring', 'el movimiento de la cinta, su edad (más oscura, cortes), el resorte')],
 ['F1 ECHO · F2 FREEZE', T('on / off · hold the loop forever', 'encendido · congela el loop')],
 ['F3 SPIN > · F4 SPIN <', T('the motor rushes up or down', 'el motor acelera o frena')],
 ['F5 KICK · F6 SYNC', T('kick the spring · lock the repeats to the tempo', 'golpea el resorte · repeticiones al tempo')],
])}
{shot('fx', T('FX: 16 live filters and effects, an XY pad.', 'FX: 16 filtros y efectos en vivo, un pad XY.'), half=True)}
'''))
    P.append(('', f'''
<h2><span class="n">4</span>{T('Sound, FX, mix', 'Sonido, FX, mezcla')}</h2>
<h3>SOUND (K2)</h3>
<p>{T('The selected part’s sound: CUTOFF, RESONANCE, ATTACK, RELEASE; SHIFT: WARBLE, DRIVE, LEVEL, FILTER ENV. F1/F2 the part, F3/F4 the sound, F5 NEW writes a new pattern for this part, F6 VARY varies it.', 'El sonido de la parte elegida: CUTOFF, RESONANCE, ATTACK, RELEASE; SHIFT: WARBLE, DRIVE, LEVEL, FILTER ENV. F1/F2 la parte, F3/F4 el sonido, F5 NEW escribe un patrón nuevo para esta parte, F6 VARY lo varía.')}</p>
{shot('sound', '', half=True)}{shot('mix', '', half=True)}
<h3>FX (K4)</h3>
<p>{T('16 effects that enter on the beat and leave with a fade: LADDER, ACID, MS, HIGH SWEEP, BAND, VOWEL, ENVELOPE, NOTCH, PHASER, JET, ENSEMBLE, REPEAT, DUST, HALF-SPEED, GATE, METAL. Encoders: type, X, Y, mix; SHIFT: the COSMOS hall. F4 ECLIPSE and F5 tape STOP are held. F6 INPUT switches IN 1 / IN 2 on.', '16 efectos que entran en el tiempo y salen con un fade. Perillas: tipo, X, Y, mezcla; SHIFT: la sala COSMOS. F4 ECLIPSE y F5 STOP se sostienen. F6 INPUT enciende IN 1 / IN 2.')}</p>
<h3>{T('Audio in', 'Entrada de audio')}</h3>
<p>{T('Your guitar, voice or synth in IN 1 / IN 2 becomes the INPUT part: its own filter, drive and motion (MIX page, SHIFT), then the Space Tape and the Cosmos. In the plug-in it is the sidechain input.', 'Tu guitarra, voz o sinte en IN 1 / IN 2 se vuelve la parte INPUT: su filtro, drive y movimiento (MIX, SHIFT), luego la Space Tape y el Cosmos. En el plug-in es la entrada sidechain.')}</p>
<h3>MIX (K5)</h3>
<p>{T('Level, tape send and Cosmos send of the selected part, swing; pads 1–8 mute the parts. F5 MIDI: every part on its own channel (drums 10, bass 1, pad 2, voice 3, bells 4, lead 5) or all on channel 1. CV / gate follow one part (Editor: CV / Gate Part).', 'Nivel, envío a la cinta y al Cosmos de la parte elegida, swing; los pads 1–8 silencian las partes. F5 MIDI: cada parte en su canal (batería 10, bajo 1, pad 2, voz 3, campanas 4, lead 5) o todo en el canal 1. CV / gate siguen una parte.')}</p>
'''))
    P.append(('', f'''
<h2><span class="n">5</span>SEQ</h2>
<p class="lead">{T('Every step of the selected part, playable without pads: A chooses the step, B its note (drums: the lane), ENTER switches it on or off. Notes are scale degrees – whatever you write stays in key when the key changes.', 'Cada paso de la parte elegida, sin pads: A elige el paso, B su nota (batería: el carril), ENTER lo enciende o apaga. Las notas son grados de la escala – lo que escribas sigue en tono cuando cambia la tonalidad.')}</p>
{shot('seq', '')}
{table([T('Knob / key', 'Perilla / tecla'), T('What it does', 'Qué hace')], [
 ['NOTE · VELOCITY · OCTAVE · CHANCE', T('the step’s values', 'los valores del paso')],
 ['SHIFT: LENGTH · REPEATS · STEPS · RATE', T('the note’s length, its ratchet; the part’s length and rate', 'la duración, su ratchet; el largo y la velocidad de la parte')],
 [T('Pads', 'Pads'), T('the 16 steps on view (F4 VIEW: the next 16)', 'los 16 pasos a la vista (F4 VIEW: los siguientes)')],
 ['REC + ' + T('keys', 'teclas'), T('write notes into the steps, one after the other', 'escriben notas en los pasos, uno tras otro')],
 ['F5 NEW · F6 RETURN', T('a new pattern · back to your own pattern', 'un patrón nuevo · volver a tu patrón')],
])}
<div class="tip">{T('AUTO writes from what you wrote here: your intervals, your rhythms. Write a few notes in BELLS or LEAD, turn AUTO on, and listen to them grow.', 'AUTO escribe a partir de lo que escribiste aquí: tus intervalos, tus ritmos. Escribe unas notas en BELLS o LEAD, enciende AUTO y escúchalas crecer.')}</div>
<h3>{T('In your DAW', 'En tu DAW')}</h3>
<p>{T('Every value is automatable (77 parameters + the mixer). The Editor shows them on cards, with ALIGN, SONG, FREEZE and SPIN buttons. The stage (plug-in, browser) has the map of sounds, the XY pad, the scenes and the moods: click anything.', 'Cada valor se puede automatizar (77 parámetros + el mezclador). El Editor los muestra en tarjetas, con botones ALIGN, SONG, FREEZE y SPIN. El stage (plug-in, navegador) tiene el mapa de sonidos, el pad XY, las escenas y los moods: haz clic en todo.')}</p>
'''))
    P.append(('', f'''
<h2><span class="n">6</span>{T('Credits', 'Créditos')}</h2>
{shot('about', '')}
<p>{T('ANDROMEDA is free and open source (AGPL-3.0): the same engine runs on the web, as a Mac app and VST3 / AU, on the M-VAVE FM-1 and now as a Vibe.', 'ANDROMEDA es gratis y de código abierto (AGPL-3.0): el mismo motor corre en la web, como app de Mac y VST3 / AU, en el M-VAVE FM-1 y ahora como Vibe.')}</p>
<ul><li>{T('Vibe', 'Vibe')}: {REPO}</li><li>{T('Web, plug-in, FM-1', 'Web, plug-in, FM-1')}: https://github.com/drophlex/ANDROMEDA</li><li>Instagram @polaris.sound.lab · YouTube PolarisSoundLab</li></ul>
<p>{T('Built with the VIBE FM SDK (Apache-2.0, © Sven Trogus). All sound is synthesized – no samples, no artist’s material.', 'Hecho con el VIBE FM SDK (Apache-2.0, © Sven Trogus). Todo el sonido es sintetizado – sin samples ni material de ningún artista.')}</p>
<p><a class="donate" href="{DON}">♥ {T('DONATE', 'DONAR')} · PayPal drophlex@gmail.com</a></p>
'''))
    return P
