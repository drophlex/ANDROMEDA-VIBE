# card.py – the hub card and the icon: the star map with the default constellation (Playwright; fonts: Cardo, Fira Sans, OFL)
import json, sys, asyncio
from playwright.async_api import async_playwright
import re
src = open('andromeda/main.c').read(); P = [tuple(map(float, x)) for x in re.findall(r'\{ ([\d.]+)f, ([\d.]+)f \}', src[src.index('SKYP[60]'):src.index('FAMS[8]')])]
OWN = [(3, 'Celestun'), (10, 'Night Chapel'), (31, 'Old Piano'), (53, 'Thin Voice'), (47, 'Bare Foot')]
def page(w, h, x0, y0, mw, mh, size, tx, ty, extra, names=True):
    X = lambda i: x0 + P[i][0] * mw; Y = lambda i: y0 + P[i][1] * mh; s = ''
    for r in range(1, 14): s += f'<circle cx="{w*.5}" cy="{-h*.9}" r="{h*(.8+r*.13)}" fill="none" stroke="#a9b2af" stroke-width="1.4"/>'
    for a in range(-9, 10): s += f'<line x1="{w*.5+a*w*.055}" y1="0" x2="{w*.5+a*w*.105}" y2="{h}" stroke="#a9b2af" stroke-width="1.4"/>'
    for i in range(60): s += f'<circle cx="{X(i):.1f}" cy="{Y(i):.1f}" r="{(3.4 + (i*7) % 5 * .9) * w/1024:.1f}" fill="#16191b"/>'
    pts = ' '.join(f'{X(i):.1f},{Y(i):.1f}' for i, _ in OWN); s += f'<polyline points="{pts}" fill="none" stroke="#b0350c" stroke-width="4"/>'
    for i, n in OWN:
        s += f'<circle cx="{X(i):.1f}" cy="{Y(i):.1f}" r="19" fill="#d3d8d5" stroke="#b0350c" stroke-width="4"/><circle cx="{X(i):.1f}" cy="{Y(i):.1f}" r="9" fill="#b0350c"/>'
        if names:
            r = P[i][0] > .7; s += f'<text x="{X(i) + (-28 if r else 28):.1f}" y="{Y(i)+11:.1f}" text-anchor="{"end" if r else "start"}" font-family="Cardo" font-style="italic" font-size="35" fill="#16191b" stroke="#d3d8d5" stroke-width="9" paint-order="stroke">{n}</text>'
    return f'<body style="margin:0"><svg width="{w}" height="{h}" style="display:block;background:#d3d8d5">{s}<text x="{tx}" y="{ty}" font-family="Cardo" font-size="{size}" letter-spacing="-2" fill="#16191b" stroke="#d3d8d5" stroke-width="16" paint-order="stroke">Andromeda</text>{extra}</svg></body>'
T = lambda x, y, t, sz, a='start', c='#16191b': f'<text x="{x}" y="{y}" font-family="Fira Sans" font-weight="500" font-size="{sz}" text-anchor="{a}" fill="{c}" stroke="#d3d8d5" stroke-width="8" paint-order="stroke">{t}</text>'
async def main():
    async with async_playwright() as p:
        b = await p.chromium.launch()
        for f, w, h, html in [('docs/images/fmhub-card.png', 1024, 1024, page(1024, 1024, 24, 268, 976, 620, 186, 46, 180, T(52, 236, 'Sixty sounds, one sky', 34, c='#b0350c') + T(52, 966, 'Polaris Sound Lab', 34) + T(972, 966, 'A native Vibe for VIBE FM', 34, 'end'))),
                              ('andromeda/icon.png', 960, 540, page(960, 540, 0, 0, 960, 380, 128, 36, 492, T(924, 490, 'Polaris Sound Lab', 27, 'end'), False))]:
            g = await b.new_page(viewport={'width': w, 'height': h}); await g.set_content(html); await g.evaluate('document.fonts.ready'); await g.wait_for_timeout(300); await g.screenshot(path=f)
        await b.close()
asyncio.run(main())
