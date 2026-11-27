# icon.py – a Vibe's face (960 x 540): one motif from its stage, its name. python3 icon.py stage.png x0 y0 x1 y1 NAME #RRGGBB #BG out.png
import sys; from PIL import Image, ImageDraw, ImageFont, ImageFilter
st, x0, y0, x1, y1, name, col, bg, out = sys.argv[1], *map(int, sys.argv[2:6]), sys.argv[6], sys.argv[7], sys.argv[8], sys.argv[9]
W, H = 960, 540; img = Image.new('RGB', (W, H), bg)
m = Image.open(st).convert('RGB').crop((x0, y0, x1, y1)); s = min(500 / m.height, 470 / m.width); m = m.resize((int(m.width * s), int(m.height * s)), Image.LANCZOS)
glow = m.filter(ImageFilter.GaussianBlur(18)); px, py = W - m.width - 30, (H - m.height) // 2
img.paste(glow, (px, py)); img = Image.blend(Image.new('RGB', (W, H), bg), img, 0.6); img.paste(m, (px, py), Image.eval(m.convert('L'), lambda v: 255 if v > 18 else int(v * 14)))
d = ImageDraw.Draw(img); f = ImageFont.truetype('/usr/share/fonts/opentype/inter/InterDisplay-Black.otf', 96 if len(name) < 8 else 64); g = ImageFont.truetype('/usr/share/fonts/opentype/inter/Inter-SemiBold.otf', 26)
words = name.split(' '); y = H // 2 - (len(words) * 100) // 2
for w in words: d.text((48, y), w, font=f, fill=col); y += 100 if len(name) < 8 else 72
d.text((52, H - 58), 'POLARIS SOUND LAB', font=g, fill='#8a86a8')
img.save(out); print('icon:', out)
