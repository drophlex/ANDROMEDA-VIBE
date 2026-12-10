# ANDROMEDA · the trailer's picture, in ANDROMEDA's own world: night ink, umber, amber; its sand / harmonograph art big,
# its display beside it; slow fades, no glitch.        python3 compose_andro.py [stills t1 t2 …]
import sys, json, subprocess, math
import numpy as np, cv2, cairocffi as cairo, soundfile as sf

W, H, FPS = 1920, 1080, 30
S = json.load(open('score.json')); TOTAL = S['seconds']; END = 59.6; NF = int(TOTAL * FPS)
audio, SR = sf.read('mix.wav'); mono = audio.mean(1)
BG = (0x0D, 0x0B, 0x0A); GOLD = (0xC9, 0x8A, 0x55); AMBER = (0xFF, 0xC7, 0x6A); TXT = (0xE8, 0xDF, 0xD2); TXT2 = (0xAC, 0xA2, 0x95); DIM = (0x77, 0x6C, 0x62); LINE = (0x47, 0x3C, 0x34)
SECT = [(0.0, 'ABYSS', 'DEEP, DARK, VERY SLOW', '13 MOODS WRITE A WHOLE PIECE — ALWAYS IN KEY'),
        (15.5, 'CHROME', 'COLD METAL, BOWED AND GREY', 'THE SPACE TAPE: A THREE-HEAD ECHO WITH A SPRING'),
        (31.0, 'BREATH', 'CHOIRS AND LONG SIGHS', 'THE SAND DRAWS THE CHORD, THE SKY DRAWS THE MUSIC'),
        (46.0, 'DRIFT', 'BEATLESS, FLOATING CLOUDS', 'MIDI + CV OUT · DAW SYNC · VST · BROWSER · VIBE FM')]
def rgb(c, a=1.0): return (c[0] / 255, c[1] / 255, c[2] / 255, a)
def sm(x): x = min(1, max(0, x)); return x * x * (3 - 2 * x)
def level(t):
    i = int(t * SR); s = mono[max(0, i - 4800):i + 1]
    return float(np.sqrt((s ** 2).mean())) if len(s) else 0.0
def text(cr, s, x, y, size, col, font='DM Sans', weight=cairo.FONT_WEIGHT_NORMAL, anchor='l', spacing=0.0, alpha=1.0):
    cr.select_font_face(font, cairo.FONT_SLANT_NORMAL, weight); cr.set_font_size(size)
    ws = [cr.text_extents(ch)[4] + spacing for ch in s]; tw = sum(ws) - (spacing if s else 0)
    x0 = x - (tw if anchor == 'r' else tw / 2 if anchor == 'c' else 0); cr.set_source_rgba(*rgb(col, alpha)); cx = x0
    for ch, w in zip(s, ws): cr.move_to(cx, y); cr.show_text(ch); cx += w
    return tw
AX, AY, AS = 90, 70, 940                 # the art
DX, DY, DW, DH = 1110, 150, 720, 480      # the display (1.5x)
# a still background: ink, a warm glow behind the art, fine star dust, a vignette
yy, xx = np.mgrid[0:H, 0:W].astype(np.float32)
glow = np.exp(-(((xx - (AX + AS / 2)) / 900) ** 2 + ((yy - H / 2) / 700) ** 2))
vig = 1 - 0.55 * np.clip((np.hypot(xx - W / 2, yy - H / 2) / (W * 0.62)) ** 2, 0, 1)
base = np.zeros((H, W, 4), np.float32)
for c, v in enumerate((BG[2], BG[1], BG[0])): base[:, :, c] = v
base[:, :, 0] += glow * 6; base[:, :, 1] += glow * 12; base[:, :, 2] += glow * 20
base[:, :, :3] *= vig[:, :, None]
rs = np.random.default_rng(3)
for _ in range(500):
    x, y = rs.integers(0, W), rs.integers(0, H); b = rs.uniform(25, 90); base[y, x, :3] = (b * 0.85, b * 0.92, b)
base[:, :, 3] = 255; BASE = np.clip(base, 0, 255).astype(np.uint8)
GRAIN = [np.random.default_rng(k).normal(0, 4.5, (H // 2, W // 2)).astype(np.float32) for k in range(8)]
capS = cv2.VideoCapture('screen.mkv'); capT = cv2.VideoCapture('stage.mkv')

def draw(fi, scr, stg):
    t = fi / FPS; f = BASE.copy()
    show = sm((t - 3.6) / 1.6) * (1 - sm((t - END) / 1.2))          # the instrument fades in after the title, out at the end
    if show > 0.001:
        art = cv2.resize(stg[16:516, 16:516], (AS, AS), interpolation=cv2.INTER_CUBIC)
        reg = f[AY:AY + AS, AX:AX + AS, :3]; f[AY:AY + AS, AX:AX + AS, :3] = cv2.addWeighted(reg, 1 - show, art, show, 0)
        d = cv2.resize(scr, (DW, DH), interpolation=cv2.INTER_AREA)
        reg = f[DY:DY + DH, DX:DX + DW, :3]; f[DY:DY + DH, DX:DX + DW, :3] = cv2.addWeighted(reg, 1 - show, d, show, 0)
    surf = cairo.ImageSurface.create_for_data(memoryview(f.reshape(-1)), cairo.FORMAT_ARGB32, W, H); cr = cairo.Context(surf)
    if show > 0.001:
        cr.set_line_width(1); cr.set_source_rgba(*rgb(LINE, show)); cr.rectangle(AX - 12.5, AY - 12.5, AS + 25, AS + 25); cr.stroke()
        cr.rectangle(DX - 10.5, DY - 10.5, DW + 21, DH + 21); cr.stroke()
        text(cr, 'fig. 1 — the sky, drawn from the music', AX - 12, AY + AS + 40, 17, DIM, alpha=show, spacing=0.6)
        text(cr, 'fig. 2 — the display, 480 × 320', DX - 10, DY + DH + 38, 17, DIM, alpha=show, spacing=0.6)
        # the mood: its name spaced wide, its line, what it shows
        cur = SECT[0]
        for s in SECT:
            if t >= s[0]: cur = s
        k = t - cur[0]; a = show * sm((k - 0.4) / 1.4) * (1 - sm((k - 13.6) / 1.0) if cur is not SECT[-1] else 1)
        text(cr, 'MOOD', DX - 10, 760, 16, GOLD, weight=cairo.FONT_WEIGHT_BOLD, spacing=4, alpha=a)
        text(cr, cur[1], DX - 12, 850, 92, AMBER, weight=cairo.FONT_WEIGHT_BOLD, spacing=26, alpha=a)
        text(cr, cur[2], DX - 8, 892, 20, TXT2, spacing=3, alpha=a)
        a2 = show * sm((k - 1.6) / 1.6) * (1 - sm((k - 13.6) / 1.0) if cur is not SECT[-1] else 1)
        cr.set_source_rgba(*rgb(GOLD, a2)); cr.rectangle(DX - 10, 932, 36, 2); cr.fill()
        text(cr, cur[3], DX - 10, 968, 19, TXT, weight=cairo.FONT_WEIGHT_BOLD, spacing=1.6, alpha=a2)
        text(cr, 'A N D R O M E D A', W - 90, 70, 22, GOLD, weight=cairo.FONT_WEIGHT_BOLD, anchor='r', spacing=2, alpha=show)
        text(cr, 'an ambient instrument  ·  a Vibe for VIBE FM', W - 90, 100, 17, TXT2, anchor='r', spacing=0.8, alpha=show)
        # a breathing level line under the header
        lv = min(1, level(t) * 6); cr.set_source_rgba(*rgb(AMBER, 0.6 * show)); cr.rectangle(DX - 10, 118, (DW + 20) * lv, 1.5); cr.fill()
    # the opening title
    if t < 5.5:
        a = sm(t / 1.2) * (1 - sm((t - 3.8) / 1.2))
        text(cr, 'POLARIS SOUND LAB PRESENTS', W / 2, 430, 18, TXT2, weight=cairo.FONT_WEIGHT_BOLD, anchor='c', spacing=6, alpha=a)
        a = sm((t - 0.8) / 1.6) * (1 - sm((t - 3.9) / 1.2))
        text(cr, 'ANDROMEDA', W / 2, 590, 150, AMBER, weight=cairo.FONT_WEIGHT_BOLD, anchor='c', spacing=34 + 14 * sm(t / 5), alpha=a)
        a = sm((t - 1.8) / 1.4) * (1 - sm((t - 3.9) / 1.2))
        text(cr, 'an ambient instrument that writes a whole piece, always in key', W / 2, 660, 24, TXT2, anchor='c', spacing=1, alpha=a)
    # the end card
    if t >= END:
        d = t - END; a = sm((d - 0.6) / 1.2)
        text(cr, 'ANDROMEDA', W / 2, 470, 140, AMBER, weight=cairo.FONT_WEIGHT_BOLD, anchor='c', spacing=34, alpha=a)
        text(cr, 'FREE  ·  OPEN SOURCE  ·  VIBE FM  ·  VST  ·  BROWSER  ·  FM-1', W / 2, 540, 22, TXT, weight=cairo.FONT_WEIGHT_BOLD, anchor='c', spacing=4, alpha=sm((d - 1.0) / 1.2))
        for i, ln in enumerate(['github.com/drophlex/ANDROMEDA-VIBE', 'www.polarissoundlab.com', 'instagram  @polaris.sound.lab']):
            text(cr, ln, W / 2, 660 + i * 50, 30, GOLD if i == 0 else TXT2, anchor='c', spacing=1, alpha=sm((d - 1.4 - i * 0.3) / 1.0))
        text(cr, 'DARK FUNK DURCAL DESIGN  ·  POLARIS SOUND LAB  ·  YUCATÁN, MÉXICO', W / 2, 1010, 16, DIM, weight=cairo.FONT_WEIGHT_BOLD, anchor='c', spacing=4, alpha=a)
    surf.flush(); del cr, surf
    g = cv2.resize(GRAIN[fi % 8], (W, H), interpolation=cv2.INTER_LINEAR)
    out = cv2.add(f[:, :, :3].astype(np.float32), cv2.merge([g, g, g])).clip(0, 255).astype(np.uint8)
    return out

if __name__ == '__main__':
    if len(sys.argv) > 1:
        for tt in sys.argv[1:]:
            fi = int(float(tt) * FPS); capS.set(cv2.CAP_PROP_POS_FRAMES, fi); capT.set(cv2.CAP_PROP_POS_FRAMES, fi)
            _, a = capS.read(); _, b = capT.read(); cv2.imwrite(f'still_{tt}.jpg', draw(fi, a, b), [cv2.IMWRITE_JPEG_QUALITY, 90])
        sys.exit()
    ff = subprocess.Popen(['ffmpeg', '-y', '-loglevel', 'error', '-f', 'rawvideo', '-pix_fmt', 'bgr24', '-s', f'{W}x{H}', '-r', str(FPS), '-i', '-',
                           '-c:v', 'libx264', '-preset', 'veryfast', '-crf', '17', '-pix_fmt', 'yuv420p', 'picture.tmp.mkv'], stdin=subprocess.PIPE)
    blank = np.zeros((320, 480, 3), np.uint8); blankT = np.zeros((540, 960, 3), np.uint8); a, b = blank, blankT
    for fi in range(NF):
        ok, x = capS.read(); ok2, y = capT.read()
        if ok: a = x
        if ok2: b = y
        ff.stdin.write(draw(fi, a, b).tobytes())
    ff.stdin.close(); ff.wait()
    import os; os.rename('picture.tmp.mkv', 'picture.mkv'); print('done')
