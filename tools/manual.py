# manual.py – builds a Vibe's illustrated manual (English, Spanish, and both in one) as PDF with headless Chrome.
#   python3 tools/manual.py tools/manual_content.py           (writes manual/<NAME>-Vibe-Manual-EN.pdf, -ES.pdf, -EN-ES.pdf)
# The content file defines NAME, COLOR, BG, SHOTS (folder of PNG screenshots, relative to the repo) and build(T) -> pages,
# where T(en, es) picks the language. Polaris Sound Lab · Dark Funk Durcal design.
import os, sys, subprocess, runpy, base64, html as H
ROOT = os.getcwd()
C = runpy.run_path(sys.argv[1])
NAME, COLOR, BG = C['NAME'], C['COLOR'], C.get('BG', '#0B0B12')
def b64(path):
    with open(os.path.join(ROOT, path), 'rb') as f: return 'data:image/png;base64,' + base64.b64encode(f.read()).decode()
CSS = f'''
@page {{ size: A4; margin: 0; }}
* {{ box-sizing: border-box; }}
body {{ margin: 0; font-family: 'Inter', 'Roboto', sans-serif; color: #1c1b22; -webkit-print-color-adjust: exact; print-color-adjust: exact; }}
.page {{ width: 210mm; height: 297mm; padding: 18mm 17mm 16mm; position: relative; page-break-after: always; overflow: hidden; background: #fbfaf7; }}
.page:last-child {{ page-break-after: auto; }}
.cover {{ background: {BG}; color: #f2f0ff; display: flex; flex-direction: column; justify-content: space-between; }}
.cover h1 {{ font-size: 64pt; margin: 0; color: {COLOR}; letter-spacing: 1px; line-height: 1; }}
.cover .tag {{ font-size: 17pt; margin-top: 6mm; color: #d8d4f0; }}
.cover .ed {{ font-size: 11pt; margin-top: 3mm; color: #9a96c0; letter-spacing: 2px; text-transform: uppercase; }}
.cover img {{ width: 100%; border-radius: 4mm; border: 1.2mm solid #2a2840; }}
.cover .credit {{ font-size: 10pt; color: #aaa6cc; line-height: 1.6; }}
.cover .credit b {{ color: #fff; }}
.donate {{ display: inline-block; background: {COLOR}; color: #111; font-weight: 800; padding: 2.4mm 6mm; border-radius: 10mm; text-decoration: none; font-size: 11pt; }}
h2 {{ font-size: 22pt; margin: 0 0 2mm; color: #15141c; }}
h2 .n {{ color: {COLOR}; filter: brightness(0.75); margin-right: 3mm; }}
h3 {{ font-size: 12.5pt; margin: 6mm 0 2mm; color: #15141c; }}
p, li {{ font-size: 10.5pt; line-height: 1.55; margin: 0 0 2.5mm; }}
ul {{ margin: 0 0 3mm; padding-left: 5mm; }}
.lead {{ font-size: 12pt; color: #44424f; margin-bottom: 5mm; }}
.shot {{ width: 100%; border-radius: 3mm; border: 1mm solid #23222d; display: block; margin: 3mm 0 1.5mm; }}
.shot.half {{ width: 49%; display: inline-block; margin-right: 1%; }}
.cap {{ font-size: 8.5pt; color: #77758a; margin-bottom: 4mm; }}
table {{ width: 100%; border-collapse: collapse; margin: 2mm 0 4mm; font-size: 9.5pt; }}
th {{ text-align: left; background: #1d1c26; color: #fff; padding: 1.8mm 2.4mm; font-weight: 700; }}
td {{ padding: 1.6mm 2.4mm; border-bottom: 0.3mm solid #e3e0d8; vertical-align: top; }}
td:first-child {{ font-weight: 700; white-space: nowrap; width: 30%; }}
.k {{ display: inline-block; background: #1d1c26; color: #fff; border-radius: 1.2mm; padding: 0 1.6mm; font-size: 8.5pt; font-weight: 700; }}
.tip {{ background: #fff6dc; border-left: 1.4mm solid {COLOR}; padding: 3mm 4mm; border-radius: 1mm; font-size: 10pt; margin: 3mm 0; }}
.foot {{ position: absolute; bottom: 7mm; left: 17mm; right: 17mm; font-size: 7.5pt; color: #9a98a8; display: flex; justify-content: space-between; }}
.cols {{ display: flex; gap: 6mm; }} .cols > div {{ flex: 1; }}
'''
def render(lang):
    T = (lambda en, es: en) if lang == 'en' else (lambda en, es: es)
    def shot(name, cap='', half=False): return f'<img class="shot{" half" if half else ""}" src="{b64(os.path.join(C["SHOTS"], name + ".png"))}">' + (f'<div class="cap">{cap}</div>' if cap else '')
    def table(head, rows): return '<table><tr>' + ''.join(f'<th>{h}</th>' for h in head) + '</tr>' + ''.join('<tr>' + ''.join(f'<td>{c}</td>' for c in r) + '</tr>' for r in rows) + '</table>'
    pages = C['build'](T, shot, table)
    out = []
    for i, (cls, body) in enumerate(pages):
        foot = '' if cls == 'cover' else f'<div class="foot"><span>{NAME} · {T("a Vibe for VIBE FM", "un Vibe para VIBE FM")} · Dark Funk Durcal design · Polaris Sound Lab, Yucatán</span><span>{i + 1}</span></div>'
        out.append(f'<section class="page {cls}">{body}{foot}</section>')
    return ''.join(out)
os.makedirs(os.path.join(ROOT, 'manual'), exist_ok=True)
tmp = os.path.join(ROOT, 'build', 'manual'); os.makedirs(tmp, exist_ok=True)
for tag, langs in (('EN', ['en']), ('ES', ['es']), ('EN-ES', ['en', 'es'])):
    doc = f'<!doctype html><html><head><meta charset="utf-8"><style>{CSS}</style></head><body>' + ''.join(render(l) for l in langs) + '</body></html>'
    hp = os.path.join(tmp, f'{tag}.html'); open(hp, 'w').write(doc)
    pdf = os.path.join(ROOT, 'manual', f'{NAME.replace(" ", "-")}-Vibe-Manual-{tag}.pdf')
    subprocess.run(['google-chrome', '--headless', '--no-sandbox', '--disable-gpu', '--no-pdf-header-footer', f'--print-to-pdf={pdf}', 'file://' + hp], check=True, capture_output=True)
    print('manual:', pdf)
