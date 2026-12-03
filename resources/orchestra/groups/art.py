# The instrument groups' artwork for PR7-O's INSTRUMENT page (0.19.0; resources/orchestra/groups/README.md): seven
# wide neon banners, our own scenes drawn as SVG, each group's name in its own lettering (Google Fonts, SIL Open Font
# Licence: Cinzel, Russo One, Michroma, Bebas Neue, Audiowide, Cormorant Garamond, Orbitron; baked into the pictures).
# 0.23.0: STRINGS is "Grid + Lasers" (the owner chose it from four mock-ups), lettered in Orbitron; BRASS and WOODWINDS
# follow it (the owner: "in the same style now so they all match", with STRINGS' bright circuits inside the instruments),
# then PERCUSSION, KEYS & HARP, CHOIR and FX & HITS ("Build it all"): all seven in Orbitron now.
# python3 art.py <google-fonts ofl folder> <out folder>: writes <group>.html and solo_<instrument>.html; render.js shoots
# them, then the JPEGs.
import random, math, sys, os, pathlib
F = "file://" + os.path.abspath(sys.argv[1] if len(sys.argv) > 1 else "gfonts/ofl")
REPO = pathlib.Path(__file__).resolve().parents[3]
fonts = f"""
@font-face {{ font-family: Cinzel; src: url('{F}/cinzel/Cinzel[wght].ttf'); font-weight: 100 900; }}
@font-face {{ font-family: RussoOne; src: url('{F}/russoone/RussoOne-Regular.ttf'); }}
@font-face {{ font-family: Michroma; src: url('{F}/michroma/Michroma-Regular.ttf'); }}
@font-face {{ font-family: Bebas; src: url('{F}/bebasneue/BebasNeue-Regular.ttf'); }}
@font-face {{ font-family: Audiowide; src: url('{F}/audiowide/Audiowide-Regular.ttf'); }}
@font-face {{ font-family: Cormorant; src: url('{F}/cormorantgaramond/CormorantGaramond[wght].ttf'); font-weight: 300 700; }}
@font-face {{ font-family: Orbitron; src: url('{F}/orbitron/Orbitron[wght].ttf'); font-weight: 400 900; }}
@font-face {{ font-family: InterL; src: url('file://{REPO}/resources/fonts/Inter-Regular.ttf'); }}
@font-face {{ font-family: InterS; src: url('file://{REPO}/resources/fonts/Inter-SemiBold.ttf'); }}
@font-face {{ font-family: InterBI; src: url('file://{REPO}/resources/fonts/InterDisplay-BlackItalic.ttf'); }}
"""
PINK, RED, ORANGE, GOLD, PEARL = "#ff2d6e", "#ff2a2e", "#ff6a24", "#ffb347", "#ffe9ec"

def stars(seed, w, h, n=90):
    r = random.Random(seed)
    out = []
    for _ in range(n):
        x, y = r.uniform(0, w), r.uniform(0, h * 0.9)
        s = r.choice([0.6, 0.8, 1.0, 1.0, 1.4, 1.8])
        o = r.uniform(0.25, 0.9)
        out.append(f'<circle cx="{x:.1f}" cy="{y:.1f}" r="{s}" fill="{PEARL}" opacity="{o:.2f}"/>')
    return "".join(out)

def neon(paths, color, width=2.2, glow=6):
    # a bright core over a wide soft glow
    return (f'<g filter="url(#glow{glow})" stroke="{color}" stroke-width="{width*2.4}" fill="none" opacity="0.55" stroke-linecap="round" stroke-linejoin="round">{paths}</g>'
            f'<g stroke="{color}" stroke-width="{width}" fill="none" stroke-linecap="round" stroke-linejoin="round">{paths}</g>')

def grid(x0, x1, y, h, color, n=14):
    # a perspective floor grid towards a vanishing point
    cx = (x0 + x1) / 2
    lines = []
    for i in range(n + 1):
        x = x0 + (x1 - x0) * i / n
        lines.append(f'<line x1="{cx + (x - cx) * 0.18:.1f}" y1="{y}" x2="{x:.1f}" y2="{y + h}"/>')
    for j in range(1, 6):
        t = (j / 6) ** 1.8
        yy = y + h * t
        lines.append(f'<line x1="{x0}" y1="{yy:.1f}" x2="{x1}" y2="{yy:.1f}"/>')
    return f'<g stroke="{color}" stroke-width="0.8" opacity="0.35">{"".join(lines)}</g>'

# ---- the violin family, for STRINGS (0.23.0, the owner's pick of the mock-ups: "Grid + Lasers") ----
# art.py's first cello outline, normalised (height 1) so any of the four can be drawn at its real size.
BODY = [("M", 1090, 95), ("C", 1060, 95, 1052, 118, 1062, 140), ("C", 1048, 150, 1046, 168, 1062, 178),
        ("C", 1046, 192, 1048, 225, 1090, 228), ("C", 1132, 225, 1134, 192, 1118, 178), ("C", 1134, 168, 1132, 150, 1118, 140),
        ("C", 1128, 118, 1120, 95, 1090, 95)]

def mirrored (left):
    """A whole outline from its left half (from the top's middle down to the bottom's), mirrored about x 1090."""
    m = lambda x: 2180 - x
    out = list (left)
    for i in range (len (left) - 1, 0, -1):
        _, c1x, c1y, c2x, c2y, _x, _y = left[i]
        px, py = left[i - 1][-2], left[i - 1][-1]
        out.append (("C", m (c2x), c2y, m (c1x), c1y, m (px), py))
    return out

# 0.24.0 (the owner: "improve the bass and cello"): the solo pictures' own outlines. The cello: broader lower bouts and
# a deeper waist than the violin's; the double bass: its sloping shoulders (the viol family's), the bass's tell-tale.
CELLO_BODY = mirrored ([("M", 1090, 95), ("C", 1056, 95, 1046, 121, 1059, 143), ("C", 1043, 152, 1044, 169, 1062, 178),
                        ("C", 1038, 190, 1038, 227, 1090, 229)])
BASS_BODY = mirrored ([("M", 1090, 95), ("C", 1081, 95, 1073, 101, 1067, 113), ("C", 1060, 126, 1049, 135, 1051, 151),
                       ("C", 1052, 162, 1065, 168, 1061, 178), ("C", 1041, 192, 1041, 228, 1090, 229)])

def body(cx, top, h, inset=0.0, shape=None):
    k = h / 133.0
    s = ""
    for cmd, *pts in (shape or BODY):
        xy = []
        for i in range(0, len(pts), 2):
            x = cx + (pts[i] - 1090) * k * (1 - inset)
            y = top + h * inset * 0.5 + (pts[i + 1] - 95) * k * (1 - inset)
            xy.append(f"{x:.1f},{y:.1f}")
        s += cmd + " ".join(xy) + " "
    return s + "Z"

def instrument(cx, top, h, color, neck=0.45, inner=True, shape=None):
    """A neon wireframe of the violin family: body (and an inner Tron line), neck, scroll, f-holes, strings."""
    k = h / 133.0
    nt = top - h * neck
    p = f'<path d="{body(cx, top, h, shape=shape)}"/>'
    if inner:
        p += f'<path d="{body(cx, top, h, 0.12, shape)}" opacity="0.6"/>'
    w = 7 * k
    p += f'<path d="M{cx-w:.1f},{top:.1f} L{cx-w*0.8:.1f},{nt:.1f} M{cx+w:.1f},{top:.1f} L{cx+w*0.8:.1f},{nt:.1f}"/>'
    p += (f'<path d="M{cx-w*0.8:.1f},{nt:.1f} C{cx-w*1.2:.1f},{nt-14*k:.1f} {cx+w*1.6:.1f},{nt-18*k:.1f} {cx+w*0.9:.1f},{nt-6*k:.1f} '
          f'C{cx+w*0.5:.1f},{nt-1*k:.1f} {cx-w*0.2:.1f},{nt-4*k:.1f} {cx+w*0.1:.1f},{nt-9*k:.1f}"/>')
    fy = top + 70 * k
    p += (f'<path d="M{cx-20*k:.1f},{fy:.1f} C{cx-24*k:.1f},{fy+15*k:.1f} {cx-14*k:.1f},{fy+25*k:.1f} {cx-18*k:.1f},{fy+35*k:.1f} '
          f'M{cx+20*k:.1f},{fy:.1f} C{cx+24*k:.1f},{fy+15*k:.1f} {cx+14*k:.1f},{fy+25*k:.1f} {cx+18*k:.1f},{fy+35*k:.1f}"/>')
    strs = "".join(f'<line x1="{cx-4.5*k+i*3*k:.1f}" y1="{nt:.1f}" x2="{cx-4.5*k+i*3*k:.1f}" y2="{top+119*k:.1f}"/>' for i in range(4))
    return neon(p, color, 1.8) + f'<g stroke="{PEARL}" stroke-width="0.7" opacity="0.85">{strs}</g>'

def floor(x0, x1, y, h, color, n=24, rows=9, vp=None):
    # a Tron floor: lines to a vanishing point, rows closing up towards the horizon
    cx = vp if vp is not None else (x0 + x1) / 2
    lines = [f'<line x1="{cx + (x0 + (x1 - x0) * i / n - cx) * 0.06:.1f}" y1="{y}" x2="{x0 + (x1 - x0) * i / n:.1f}" y2="{y + h}"/>' for i in range(n + 1)]
    lines += [f'<line x1="{x0}" y1="{y + h * (j / rows) ** 2.2:.1f}" x2="{x1}" y2="{y + h * (j / rows) ** 2.2:.1f}"/>' for j in range(1, rows + 1)]
    return f'<g stroke="{color}" stroke-width="0.9" opacity="0.5">{"".join(lines)}</g>'

HZ = 212

def fade_defs(tag):
    return (f'<defs><linearGradient id="{tag}Horizon" x1="0" x2="0" y1="0" y2="1"><stop offset="0" stop-color="{RED}" stop-opacity="0"/>'
            f'<stop offset="1" stop-color="{ORANGE}" stop-opacity="0.35"/></linearGradient>'
            f'<linearGradient id="{tag}FadeG" gradientUnits="userSpaceOnUse" x1="640" x2="820" y1="0" y2="0"><stop offset="0" stop-color="black"/>'
            f'<stop offset="1" stop-color="white"/></linearGradient>'
            f'<mask id="{tag}Fade" maskUnits="userSpaceOnUse" x="0" y="0" width="1424" height="285"><rect width="1424" height="285" fill="url(#{tag}FadeG)"/></mask></defs>')

def stage(tag):
    s = f'<rect x="640" y="{HZ-60}" width="784" height="60" fill="url(#{tag}Horizon)"/>'
    s += floor(640, 1424, HZ, 85, PINK, vp=1060)
    s += f'<line x1="640" y1="{HZ}" x2="1424" y2="{HZ}" stroke="{ORANGE}" stroke-width="1.6" opacity="0.9"/>'
    return s

def beams(xs, top, color):
    """Laser beams up from `top` through the frame, and from the floor away towards the viewer as trails."""
    up = "".join(f'<line x1="{x:.1f}" y1="-10" x2="{x:.1f}" y2="{top:.1f}"/>' for x in xs)
    trail = "".join(f'<path d="M{x:.1f},{HZ:.1f} C{x:.1f},{HZ+20:.1f} {x + (x - 1060) * 0.9:.1f},{HZ+45:.1f} {x + (x - 1060) * 1.6:.1f},295"/>' for x in xs)
    return (f'<g filter="url(#glow6)" stroke="{color}" stroke-width="2.2" fill="none" opacity="0.24">{up}{trail}</g>'
            f'<g stroke="{PEARL}" stroke-width="0.6" opacity="0.36">{up}</g><g stroke="{color}" stroke-width="0.8" fill="none" opacity="0.55">{trail}</g>')

def gold(paths, dots):
    """Gold circuitry: traces with a glow, and contact dots (valves, keys)."""
    d = "".join(f'<circle cx="{x:.1f}" cy="{y:.1f}" r="{r}" fill="{GOLD}"/>' for x, y, r in dots)
    return (f'<g filter="url(#glow6)" stroke="{GOLD}" stroke-width="2.2" fill="none" opacity="0.55">{paths}</g>'
            f'<g stroke="{GOLD}" stroke-width="1.2" fill="none" opacity="0.95">{paths}</g>{d}')

def placed(drawing, color):
    """An instrument and its reflection in the floor."""
    return neon(drawing, color, 1.8) + f'<g transform="translate(0,{2*HZ}) scale(1,-1)" opacity="0.16">{neon(drawing, color, 1.8)}</g>'


_cid = [0]
def circuit(clip_d, x0, x1, y0, y1, n, seed, sx, sy):
    """STRINGS' bright gold circuits, clipped inside a body: random right-angled traces ending in contact dots."""
    _cid[0] += 1
    r = random.Random(seed)
    traces = []
    for _ in range(n):
        x, y = r.uniform(x0, x1), r.uniform(y0, y1)
        d = f"M{x:.1f},{y:.1f}"
        for _ in range(r.randint(2, 3)):
            if r.random() < 0.5: x += r.choice([-1, 1]) * r.uniform(sx * 0.3, sx)
            else: y += r.choice([-1, 1]) * r.uniform(sy * 0.3, sy)
            d += f" L{x:.1f},{y:.1f}"
        traces.append(f'<path d="{d}"/><circle cx="{x:.1f}" cy="{y:.1f}" r="2.1" fill="{GOLD}" stroke="none"/>')
    t = "".join(traces)
    cid = f"circ{_cid[0]}"
    return (f'<defs><clipPath id="{cid}"><path d="{clip_d}"/></clipPath></defs><g clip-path="url(#{cid})">'
            f'<g filter="url(#glow6)" stroke="{GOLD}" stroke-width="2.2" fill="none" opacity="0.55">{t}</g>'
            f'<g stroke="{GOLD}" stroke-width="1.2" fill="none" opacity="0.95">{t}</g></g>')

# ---- BRASS (0.23.0): trumpet, horn, trombone, tuba, bells up, by size; circuits inside each ----
TRUMPET_SCALE = 1.3   # drawn bigger than the others' scale (at true scale it was too small to read)

def trumpet(cx, b):
    t = b - 62
    p = (f'<path d="M{cx-12},{t} Q{cx-3},{t+6} {cx-3},{t+22} L{cx-3},{b-4} M{cx+12},{t} Q{cx+3},{t+6} {cx+3},{t+22} L{cx+3},{b-24}"/>'
         f'<path d="M{cx+3},{b-24} L{cx+14},{b-24} L{cx+14},{b-6} C{cx+14},{b} {cx+6},{b} {cx+6},{b-6} L{cx+6},{b-14}"/>'
         f'<ellipse cx="{cx}" cy="{t}" rx="12" ry="2.5"/><path d="M{cx-2},{b-4} L{cx-3},{b} L{cx+3},{b} L{cx+2},{b-4}"/>')
    g = gold(f'<path d="M{cx+5},{b-38} L{cx+5},{b-28} M{cx+9},{b-40} L{cx+9},{b-28} M{cx+13},{b-38} L{cx+13},{b-28} M{cx+5},{b-33} L{cx+13},{b-33}"/>',
             [(cx+5, b-39, 1.8), (cx+9, b-41, 1.8), (cx+13, b-39, 1.8)])
    pipe = (f"M{cx-11},{t+1} Q{cx-2.5},{t+6} {cx-2.5},{t+22} L{cx-2.5},{b-4} L{cx+2.5},{b-4} L{cx+2.5},{t+22} Q{cx+2.5},{t+6} {cx+11},{t+1} Z "
            f"M{cx+3.5},{b-23} L{cx+13.5},{b-23} L{cx+13.5},{b-7} L{cx+3.5},{b-7} Z")
    c = circuit(pipe, cx - 10, cx + 13, t + 2, b - 5, 14, 20, 5, 12)
    k = TRUMPET_SCALE
    scaled = f'<g transform="translate({cx},{b}) scale({k}) translate({-cx},{-b})">{placed(p, PINK)}{c}{g}</g>'
    return scaled, [cx + d * k for d in (-6, -2, 2, 6)], b - (b - t) * k

def horn(cx, b):
    cy, r = b - 34, 26
    p = (f'<circle cx="{cx}" cy="{cy}" r="{r}"/><circle cx="{cx}" cy="{cy}" r="{r-5}" opacity="0.6"/>'
         f'<path d="M{cx+r-2},{cy-6} C{cx+r+6},{cy-20} {cx+r+4},{cy-40} {cx+r+18},{cy-58} M{cx+r-6},{cy-14} C{cx+r},{cy-24} {cx+r-2},{cy-42} {cx+r-12},{cy-58}"/>'
         f'<ellipse cx="{cx+r+3}" cy="{cy-58}" rx="15" ry="3"/><path d="M{cx-r+4},{cy+14} L{cx-r-6},{cy+24}"/>')
    g = gold(f'<path d="M{cx-8},{cy-4} L{cx+8},{cy-4} M{cx-8},{cy+4} L{cx+8},{cy+4} M{cx},{cy-12} L{cx},{cy+12}"/>',
             [(cx-8, cy-4, 2.2), (cx+8, cy-4, 2.2), (cx-8, cy+4, 2.2), (cx+8, cy+4, 2.2), (cx, cy-12, 1.8)])
    bx = cx + r + 3
    ring = f"M{cx-r+3},{cy} a{r-3},{r-3} 0 1,0 {2*(r-3)},0 a{r-3},{r-3} 0 1,0 {-2*(r-3)},0 Z"
    c = circuit(ring, cx - r, cx + r, cy - r, cy + r, 16, 21, 12, 10)
    return placed(p, PINK) + c + g, [bx-7, bx-2.5, bx+2.5, bx+7], cy - 58

def trombone(cx, b):
    t = b - 150
    p = (f'<path d="M{cx-17},{t} Q{cx-4},{t+10} {cx-3},{t+40} L{cx-3},{b-8} M{cx+17},{t} Q{cx+4},{t+10} {cx+3},{t+40} L{cx+3},{b-60}"/>'
         f'<ellipse cx="{cx}" cy="{t}" rx="17" ry="3.5"/>'
         f'<path d="M{cx+3},{b-60} L{cx+14},{b-60} L{cx+14},{b-8} C{cx+14},{b+1} {cx-3},{b+1} {cx-3},{b-8}"/>'
         f'<path d="M{cx+14},{b-110} L{cx+14},{b-60} M{cx+20},{b-110} L{cx+20},{b-14} C{cx+20},{b-6} {cx+14},{b-6} {cx+14},{b-14}"/>')
    g = gold(f'<path d="M{cx+3},{b-84} L{cx+20},{b-84} M{cx+3},{b-100} L{cx+14},{b-100}"/>', [(cx+20, b-84, 2.0), (cx+3, b-100, 1.8), (cx+17, b-30, 1.8)])
    slide = f"M{cx+3},{b-110} L{cx+21},{b-110} L{cx+21},{b-8} L{cx+3},{b-8} Z M{cx-12},{t+4} L{cx+12},{t+4} L{cx+3},{t+44} L{cx-3},{t+44} Z"
    c = circuit(slide, cx - 10, cx + 21, t + 4, b - 10, 22, 22, 6, 14)
    return placed(p, RED) + c + g, [cx-9, cx-3, cx+3, cx+9], t

def tuba(cx, b):
    t = b - 128
    p = (f'<path d="M{cx-30},{t} Q{cx-12},{t+12} {cx-12},{t+46} L{cx-16},{b-30} C{cx-18},{b-4} {cx+18},{b-4} {cx+16},{b-30} L{cx+12},{t+46} Q{cx+12},{t+12} {cx+30},{t}"/>'
         f'<ellipse cx="{cx}" cy="{t}" rx="30" ry="5"/>'
         f'<ellipse cx="{cx}" cy="{b-46}" rx="30" ry="18"/><ellipse cx="{cx}" cy="{b-46}" rx="22" ry="12" opacity="0.6"/>'
         f'<path d="M{cx-16},{b-30} C{cx-30},{b-28} {cx-34},{b-64} {cx-20},{b-70}"/><path d="M{cx-4},{b-8} L{cx-6},{b} L{cx+6},{b} L{cx+4},{b-8}"/>')
    g = gold(f'<path d="M{cx+18},{b-92} L{cx+18},{b-72} M{cx+25},{b-94} L{cx+25},{b-72} M{cx+32},{b-92} L{cx+32},{b-72} M{cx+18},{b-82} L{cx+32},{b-82} '
             f'M{cx-6},{b-58} L{cx+6},{b-58} L{cx+6},{b-40} M{cx-8},{b-46} L{cx+2},{b-46}"/>',
             [(cx+18, b-93, 2.2), (cx+25, b-95, 2.2), (cx+32, b-93, 2.2), (cx+6, b-40, 2.0), (cx-8, b-46, 2.0)])
    shell = (f"M{cx-28},{t+2} Q{cx-12},{t+12} {cx-12},{t+46} L{cx-16},{b-30} C{cx-18},{b-4} {cx+18},{b-4} {cx+16},{b-30} "
             f"L{cx+12},{t+46} Q{cx+12},{t+12} {cx+28},{t+2} Z M{cx},{b-64} m-29,0 a29,17 0 1,0 58,0 a29,17 0 1,0 -58,0 Z")
    c = circuit(shell, cx - 30, cx + 30, t + 4, b - 8, 34, 23, 12, 12)
    return placed(p, ORANGE) + c + g, [cx-15, cx-5, cx+5, cx+15], t

def brass():
    s = stage("brs")
    for make, cx in ((trumpet, 880), (horn, 950), (trombone, 1075), (tuba, 1205)):
        drawn, xs, top = make(cx, HZ - 2)
        color = PINK if make in (trumpet, horn) else RED if make is trombone else ORANGE
        s += beams(xs, top, color) + drawn
    return fade_defs("brs") + f'<g mask="url(#brsFade)">{s}</g>'

# ---- WOODWINDS (0.23.0): flute, oboe, clarinet, bassoon, standing, by size; circuits along each tube ----
def wind_keys(cx, y0, y1, n, side=0):
    ys = [y0 + (y1 - y0) * i / (n - 1) for i in range(n)]
    trace = f'<path d="M{cx+side+6},{y0} L{cx+side+6},{y1}"/>' + "".join(f'<path d="M{cx+side},{y:.1f} L{cx+side+6},{y:.1f}"/>' for y in ys[::2])
    return gold(trace, [(cx + side, y, 1.9) for y in ys])

def flute(cx, b):
    t = b - 112
    p = (f'<rect x="{cx-2.5}" y="{t}" width="5" height="{112}" rx="2"/><ellipse cx="{cx}" cy="{t+12}" rx="5" ry="2.2"/>'
         f'<line x1="{cx-4}" y1="{t+24}" x2="{cx+4}" y2="{t+24}"/><line x1="{cx-4}" y1="{b-30}" x2="{cx+4}" y2="{b-30}"/>')
    c = circuit(f"M{cx-2},{t+2} L{cx+2},{t+2} L{cx+2},{b-2} L{cx-2},{b-2} Z", cx - 2, cx + 2, t + 2, b - 2, 10, 31, 4, 16)
    return placed(p, PINK) + c + wind_keys(cx, t + 34, b - 36, 7), [cx-3, cx-1, cx+1, cx+3], t

def oboe(cx, b):
    t = b - 100
    p = (f'<path d="M{cx-1},{t} L{cx-1},{t+8} L{cx-3},{t+12} L{cx-6},{b-14} Q{cx-9},{b-4} {cx-11},{b} L{cx+11},{b} Q{cx+9},{b-4} {cx+6},{b-14} L{cx+3},{t+12} L{cx+1},{t+8} L{cx+1},{t} Z"/>'
         f'<line x1="{cx-4}" y1="{t+40}" x2="{cx+4}" y2="{t+40}"/>')
    c = circuit(f"M{cx-2},{t+12} L{cx+2},{t+12} L{cx+6},{b-14} Q{cx+9},{b-4} {cx+10},{b-1} L{cx-10},{b-1} Q{cx-9},{b-4} {cx-6},{b-14} Z", cx - 9, cx + 9, t + 12, b - 2, 14, 32, 4, 16)
    return placed(p, PINK) + c + wind_keys(cx, t + 20, b - 22, 7, -1), [cx-3, cx-1, cx+1, cx+3], t

def clarinet(cx, b):
    t = b - 106
    p = (f'<path d="M{cx-1.5},{t} L{cx-4},{t+12} L{cx-5.5},{t+16} L{cx-4},{t+24} L{cx-4},{b-20} Q{cx-6},{b-6} {cx-13},{b} L{cx+13},{b} Q{cx+6},{b-6} {cx+4},{b-20} L{cx+4},{t+24} L{cx+5.5},{t+16} L{cx+4},{t+12} L{cx+1.5},{t} Z"/>'
         f'<line x1="{cx-4}" y1="{t+56}" x2="{cx+4}" y2="{t+56}"/>')
    c = circuit(f"M{cx-3.5},{t+14} L{cx+3.5},{t+14} L{cx+3.5},{b-20} Q{cx+6},{b-6} {cx+12},{b-1} L{cx-12},{b-1} Q{cx-6},{b-6} {cx-3.5},{b-20} Z", cx - 11, cx + 11, t + 14, b - 2, 18, 33, 4, 16)
    return placed(p, RED) + c + wind_keys(cx, t + 28, b - 26, 8), [cx-3, cx-1, cx+1, cx+3], t

def bassoon(cx, b):
    t = b - 170
    p = (f'<path d="M{cx-12},{t} L{cx-12},{b-10} C{cx-12},{b+2} {cx+12},{b+2} {cx+12},{b-10} L{cx+12},{t+64} L{cx+2},{t+64} L{cx+2},{b-14} L{cx-2},{b-14} L{cx-2},{t} Z"/>'
         f'<path d="M{cx+12},{t+64} C{cx+14},{t+40} {cx+28},{t+36} {cx+32},{t+48}" stroke-width="1"/>'
         f'<line x1="{cx-12}" y1="{t+30}" x2="{cx-2}" y2="{t+30}"/><line x1="{cx-12}" y1="{b-60}" x2="{cx+12}" y2="{b-60}"/>')
    c = circuit(f"M{cx-11},{t+2} L{cx-3},{t+2} L{cx-3},{b-13} L{cx+3},{b-13} L{cx+3},{t+65} L{cx+11},{t+65} L{cx+11},{b-10} C{cx+11},{b+1} {cx-11},{b+1} {cx-11},{b-10} Z", cx - 11, cx + 11, t + 2, b - 2, 40, 34, 4, 16)
    return placed(p, ORANGE) + c + wind_keys(cx - 7, t + 46, b - 70, 8, -5) + wind_keys(cx + 7, t + 80, b - 24, 6, 5), [cx-10, cx-6, cx-2, cx+2], t

def woodwinds():
    s = stage("wwd")
    for make, cx in ((flute, 885), (oboe, 955), (clarinet, 1065), (bassoon, 1200)):
        drawn, xs, top = make(cx, HZ - 2)
        color = PINK if make in (flute, oboe) else RED if make is clarinet else ORANGE
        s += beams(xs, top, color) + drawn
    return fade_defs("wwd") + f'<g mask="url(#wwdFade)">{s}</g>'

# ---- the seven scenes (right part of a 1424 x 285 banner; x from ~760) ----
def strings():
    # the whole section at their real sizes (body lengths 35.5 / 41 / 76 / 112 cm) on a Tron floor, mirrored in it; their
    # strings laser beams up through the frame and down into the floor, bending into trails; circuits in cello and bass
    hz = 212
    defs = (f'<defs><linearGradient id="strHorizon" x1="0" x2="0" y1="0" y2="1"><stop offset="0" stop-color="{RED}" stop-opacity="0"/>'
            f'<stop offset="1" stop-color="{ORANGE}" stop-opacity="0.35"/></linearGradient>'
            f'<linearGradient id="strFadeG" gradientUnits="userSpaceOnUse" x1="640" x2="820" y1="0" y2="0"><stop offset="0" stop-color="black"/>'
            f'<stop offset="1" stop-color="white"/></linearGradient>'
            f'<mask id="strFade" maskUnits="userSpaceOnUse" x="0" y="0" width="1424" height="285"><rect width="1424" height="285" fill="url(#strFadeG)"/></mask></defs>')
    s = f'<rect x="640" y="{hz-60}" width="784" height="60" fill="url(#strHorizon)"/>'
    s += floor(640, 1424, hz, 85, PINK, vp=1060)
    s += f'<line x1="640" y1="{hz}" x2="1424" y2="{hz}" stroke="{ORANGE}" stroke-width="1.6" opacity="0.9"/>'
    section = [(880, 38, PINK), (950, 44, PINK), (1060, 82, RED), (1200, 120, ORANGE)]
    r = random.Random(5)
    for n, (cx, h, c) in enumerate(section):
        top = hz - h - 2
        k = h / 133.0
        xs = [cx - 4.5 * k + i * 3 * k for i in range(4)]
        up = "".join(f'<line x1="{x:.1f}" y1="-10" x2="{x:.1f}" y2="{hz:.1f}"/>' for x in xs)
        trail = "".join(f'<path d="M{x:.1f},{hz:.1f} C{x:.1f},{hz+20:.1f} {x + (x - 1060) * 0.9:.1f},{hz+45:.1f} {x + (x - 1060) * 1.6:.1f},295"/>' for x in xs)
        s += f'<g filter="url(#glow6)" stroke="{c}" stroke-width="2.2" fill="none" opacity="0.24">{up}{trail}</g>'
        s += f'<g stroke="{PEARL}" stroke-width="0.6" opacity="0.36">{up}</g><g stroke="{c}" stroke-width="0.8" fill="none" opacity="0.55">{trail}</g>'
        if h > 70:   # circuits inside the two big ones (too small to read in violin and viola)
            clip = f'<clipPath id="strBody{n}"><path d="{body(cx, top, h, 0.1)}"/></clipPath>'
            traces = []
            for _ in range(int(h / 4)):
                x, y = r.uniform(cx - 0.4 * h, cx + 0.4 * h), r.uniform(top + 6, top + h - 6)
                d = f"M{x:.0f},{y:.0f}"
                for _ in range(r.randint(2, 3)):
                    if r.random() < 0.5: x += r.choice([-1, 1]) * r.uniform(6, 0.22 * h)
                    else: y += r.choice([-1, 1]) * r.uniform(5, 0.16 * h)
                    d += f" L{x:.0f},{y:.0f}"
                traces.append(f'<path d="{d}"/><circle cx="{x:.0f}" cy="{y:.0f}" r="2.3" fill="{GOLD}" stroke="none"/>')
            t = "".join(traces)
            s += (f'<defs>{clip}</defs><g clip-path="url(#strBody{n})"><g filter="url(#glow6)" stroke="{GOLD}" stroke-width="2.2" fill="none" opacity="0.55">{t}</g>'
                  f'<g stroke="{GOLD}" stroke-width="1.2" fill="none" opacity="0.95">{t}</g></g>')
        s += instrument(cx, top, h, c)
        s += f'<g transform="translate(0,{2*hz}) scale(1,-1)" opacity="0.16">{instrument(cx, top, h, c, inner=False)}</g>'
    return defs + f'<g mask="url(#strFade)">{s}</g>'

B = HZ - 2

def ell(cx, cy, rx, ry):
    return f"M{cx-rx},{cy} a{rx},{ry} 0 1,0 {2*rx},0 a{rx},{ry} 0 1,0 {-2*rx},0 Z"

def scene(tag, items):
    s = stage(tag)
    for drawn, xs, top, color in items:
        s += beams(xs, top, color) + drawn
    return fade_defs(tag) + f'<g mask="url(#{tag}Fade)">{s}</g>'

# ---- PERCUSSION (0.23.0): snare, timpani, gong, bass drum; circuits inside each ----
def snare(cx, b):
    t = b - 44
    p = (f'<ellipse cx="{cx}" cy="{t}" rx="22" ry="4"/><path d="M{cx-22},{t} L{cx-22},{t+16} A22,4 0 0,0 {cx+22},{t+16} L{cx+22},{t}"/>'
         f'<path d="M{cx},{t+20} L{cx},{b-14} M{cx},{b-14} L{cx-16},{b} M{cx},{b-14} L{cx+16},{b} M{cx},{b-14} L{cx},{b}"/>')
    rods = "".join(f"M{x},{t+3} L{x},{t+17} " for x in (cx-16, cx-8, cx, cx+8, cx+16))
    g = gold(f'<path d="{rods} M{cx-26},{t-22} L{cx+4},{t-3} M{cx+26},{t-22} L{cx-4},{t-3}"/>', [(cx-26, t-22, 2.2), (cx+26, t-22, 2.2)])
    c = circuit(f"M{cx-21},{t+1} L{cx+21},{t+1} L{cx+21},{t+16} L{cx-21},{t+16} Z", cx-21, cx+21, t+2, t+16, 8, 41, 10, 6)
    return placed(p, PINK) + c + g, [cx-9, cx-3, cx+3, cx+9], t, PINK

def timpano(cx, b):
    t = b - 66
    bowl = f"M{cx-36},{t} C{cx-36},{t+44} {cx+36},{t+44} {cx+36},{t}"
    p = (f'<ellipse cx="{cx}" cy="{t}" rx="36" ry="6"/><path d="{bowl}"/>'
         f'<path d="M{cx-22},{t+28} L{cx-28},{b} M{cx+22},{t+28} L{cx+28},{b} M{cx},{t+33} L{cx},{b-4}"/><ellipse cx="{cx}" cy="{b-1}" rx="30" ry="3"/>')
    lugs = [(cx + 34 * math.cos(a), t + 2 + 6 * math.sin(a), 1.9) for a in [k * math.pi / 5 for k in range(6)]]
    g = gold(f'<path d="M{cx+8},{t-30} L{cx+20},{t-4} M{cx-30},{t-26} L{cx-14},{t-4}"/>', lugs + [(cx+8, t-30, 2.6), (cx-30, t-26, 2.6)])
    c = circuit(bowl + f" Q{cx},{t+5} {cx-36},{t} Z", cx-34, cx+34, t+3, t+32, 22, 42, 12, 8)
    return placed(p, PINK) + c + g, [cx-15, cx-5, cx+5, cx+15], t, PINK

def gong(cx, b):
    t, cy, r = b - 156, b - 84, 48
    p = (f'<path d="M{cx-58},{b} L{cx-58},{t} L{cx+58},{t} L{cx+58},{b} M{cx-70},{b} L{cx-46},{b} M{cx+46},{b} L{cx+70},{b}"/>'
         f'<circle cx="{cx}" cy="{cy}" r="{r}"/><circle cx="{cx}" cy="{cy}" r="{r-6}" opacity="0.5"/>'
         f'<path d="M{cx-30},{t} L{cx-20},{cy-r+4} M{cx+30},{t} L{cx+20},{cy-r+4}"/>')
    g = gold(f'<circle cx="{cx}" cy="{cy}" r="13"/><path d="M{cx+62},{b-40} L{cx+40},{cy+10}"/>', [(cx+40, cy+10, 4)])
    c = circuit(ell(cx, cy, r-2, r-2), cx-r, cx+r, cy-r, cy+r, 34, 43, 14, 12)
    return placed(p, RED) + c + g, [cx-9, cx-3, cx+3, cx+9], t, RED

def bass_drum(cx, b):
    cy, r = b - 64, 58
    p = (f'<circle cx="{cx}" cy="{cy}" r="{r}"/><path d="M{cx},{cy-r} L{cx+12},{cy-r+2} A{r-2},{r} 0 0,1 {cx+12},{cy+r-2} L{cx},{cy+r}"/>'
         f'<path d="M{cx-34},{cy+46} L{cx-44},{b} M{cx+34},{cy+46} L{cx+48},{b} M{cx-50},{b} L{cx+54},{b}"/>')
    lugs = [(cx + (r - 3) * math.cos(a), cy + (r - 3) * math.sin(a), 1.9) for a in [k * math.pi / 6 for k in range(12)]]
    g = gold(f'<path d="M{cx+50},{cy-90} L{cx+20},{cy-20}"/>', lugs + [(cx+20, cy-20, 4.5)])
    c = circuit(ell(cx, cy, r-5, r-5), cx-r, cx+r, cy-r, cy+r, 40, 44, 16, 14)
    return placed(p, ORANGE) + c + g, [cx-15, cx-5, cx+5, cx+15], cy - r, ORANGE

def percussion_scene():
    return scene("prc", [snare(880, B), timpano(962, B), gong(1078, B), bass_drum(1208, B)])

# ---- KEYS & HARP (0.23.0): glockenspiel, celesta, grand piano (lid up), harp (its strings pearl) ----
def glock(cx, b):
    t = b - 50
    p = (f'<path d="M{cx-26},{t} L{cx+26},{t} L{cx+22},{t+12} L{cx-22},{t+12} Z"/>'
         f'<path d="M{cx-16},{t+12} L{cx-20},{b} M{cx+16},{t+12} L{cx+20},{b} M{cx-18},{b-16} L{cx+18},{b-16}"/>')
    bars = "".join(f"M{cx-22+i*4.4:.1f},{t+2} L{cx-21+i*4.2:.1f},{t+10-i*0.3:.1f} " for i in range(11))
    g = gold(f'<path d="{bars} M{cx-30},{t-22} L{cx-6},{t-2} M{cx+30},{t-22} L{cx+8},{t-2}"/>', [(cx-30, t-22, 2.4), (cx+30, t-22, 2.4)])
    return placed(p, PINK) + g, [cx-9, cx-3, cx+3, cx+9], t, PINK

def celesta(cx, b):
    t = b - 76
    p = (f'<rect x="{cx-26}" y="{t}" width="52" height="46" rx="2"/><path d="M{cx-30},{t+46} L{cx+30},{t+46} L{cx+30},{t+54} L{cx-30},{t+54} Z"/>'
         f'<path d="M{cx-24},{t+54} L{cx-24},{b} M{cx+24},{t+54} L{cx+24},{b} M{cx-10},{t} L{cx-14},{t-10} L{cx+14},{t-10} L{cx+10},{t}"/>')
    ks = "".join(f"M{cx-28+i*4},{t+47} L{cx-28+i*4},{t+53} " for i in range(15))
    g = gold(f'<path d="{ks}"/>', [(cx-8, b-6, 2.2), (cx+8, b-6, 2.2)])
    c = circuit(f"M{cx-25},{t+1} L{cx+25},{t+1} L{cx+25},{t+45} L{cx-25},{t+45} Z", cx-25, cx+25, t+2, t+45, 22, 51, 12, 10)
    return placed(p, PINK) + c + g, [cx-9, cx-3, cx+3, cx+9], t - 10, PINK

def grand(cx, b):
    top, lid = b - 60, b - 118
    p = (f'<path d="M{cx-58},{top} L{cx+58},{top} L{cx+58},{top+18} L{cx-58},{top+18} Z"/>'
         f'<path d="M{cx-56},{top} L{cx+46},{lid} L{cx+58},{top}"/><path d="M{cx+20},{top} L{cx+32},{lid+18}" stroke-width="1"/>'
         f'<path d="M{cx-72},{top+8} L{cx-58},{top+8} L{cx-58},{top+16} L{cx-72},{top+16} Z"/>'
         f'<path d="M{cx-52},{top+18} L{cx-52},{b} M{cx+52},{top+18} L{cx+52},{b} M{cx},{top+18} L{cx},{b-12} M{cx-6},{b-12} L{cx+6},{b-12} L{cx+4},{b} L{cx-4},{b} Z"/>')
    ks = "".join(f"M{cx-71+i*3},{top+9} L{cx-71+i*3},{top+15} " for i in range(5))
    g = gold(f'<path d="{ks}"/>', [(cx-62, top-20, 0)])
    lidclip = f"M{cx-52},{top-1} L{cx+45},{lid+4} L{cx+56},{top-1} Z M{cx-57},{top+1} L{cx+57},{top+1} L{cx+57},{top+17} L{cx-57},{top+17} Z"
    c = circuit(lidclip, cx-55, cx+56, lid+4, top+17, 40, 52, 16, 10)
    return placed(p, RED) + c + g, [cx+28, cx+34, cx+40, cx+46], lid, RED

def harp(cx, b):
    t = b - 158
    col = f"M{cx-36},{b-6} L{cx-36},{t+10}"
    neck = f"M{cx-36},{t+10} C{cx-28},{t-6} {cx-8},{t+2} {cx+4},{t+18} C{cx+16},{t+32} {cx+30},{t+30} {cx+40},{t+24}"
    box = f"M{cx+40},{t+24} L{cx+46},{t+30} L{cx-18},{b-6} L{cx-28},{b-8} Z"
    p = (f'<path d="{col}"/><path d="{neck}"/><path d="{box}"/><path d="M{cx-44},{b} L{cx-10},{b} L{cx-14},{b-8} L{cx-40},{b-8} Z"/>'
         f'<circle cx="{cx-36}" cy="{t+6}" r="5"/>')
    strs = ""
    for i in range(14):
        x = cx - 30 + i * 5
        yt = t + 8 + (i / 13) ** 1.3 * 18 + (6 * math.sin(i / 13 * math.pi))
        yb = (b - 7) - (x - (cx - 23)) * ((b - 7 - (t + 27)) / (cx + 43 - (cx - 23)))
        if yb > yt: strs += f'<line x1="{x}" y1="{yt:.1f}" x2="{x}" y2="{yb:.1f}"/>'
    c = circuit(box, cx-28, cx+46, t+24, b-6, 48, 53, 7, 12)
    return (placed(p, ORANGE) + f'<g stroke="{PEARL}" stroke-width="0.7" opacity="0.55">{strs}</g>' + c,
            [cx-30, cx-22, cx-14, cx-6], t + 2, ORANGE)

def keys_harp():
    return scene("kys", [glock(878, B), celesta(950, B), grand(1072, B), harp(1210, B)])

# ---- CHOIR (0.23.0): five robed singers, soprano to bass, before a faint gothic arch ----
def singer(cx, b, h, color, seed):
    hr = h * 0.085
    hy = b - h + hr
    sh = b - h * 0.78
    robe = (f"M{cx-h*0.07:.1f},{sh-4:.1f} Q{cx-h*0.16:.1f},{sh:.1f} {cx-h*0.17:.1f},{sh+h*0.12:.1f} L{cx-h*0.22:.1f},{b} L{cx+h*0.22:.1f},{b} "
            f"L{cx+h*0.17:.1f},{sh+h*0.12:.1f} Q{cx+h*0.16:.1f},{sh:.1f} {cx+h*0.07:.1f},{sh-4:.1f} Z")
    p = f'<circle cx="{cx}" cy="{hy:.1f}" r="{hr:.1f}"/><path d="{robe}"/>'
    fy = sh + h * 0.14
    g = gold(f'<path d="M{cx-h*0.11:.1f},{fy:.1f} L{cx+h*0.11:.1f},{fy-3:.1f} L{cx+h*0.11:.1f},{fy+h*0.13:.1f} L{cx-h*0.11:.1f},{fy+h*0.16:.1f} Z"/>', [])
    c = circuit(robe, cx-h*0.22, cx+h*0.22, sh, b-2, int(h / 4.5), seed, h*0.14, h*0.1)
    return placed(p, color) + c + g, [cx-4.5, cx-1.5, cx+1.5, cx+4.5], hy - hr, color

def choir_scene():
    arch = (f'<path d="M940,{HZ} L940,120 C940,60 1010,26 1045,14 C1080,26 1150,60 1150,120 L1150,{HZ} '
            f'M975,{HZ} L975,124 C975,84 1020,54 1045,46 C1070,54 1115,84 1115,124 L1115,{HZ}"/>')
    behind = f'<g opacity="0.3">{neon(arch, RED, 1.2)}</g>'
    items = [singer(880, B, 84, PINK, 61), singer(955, B, 92, PINK, 62), singer(1040, B, 100, RED, 63),
             singer(1125, B, 106, RED, 64), singer(1210, B, 114, ORANGE, 65)]
    s = stage("chr") + behind
    for drawn, xs, top, color in items:
        s += beams(xs, top, color) + drawn
    return fade_defs("chr") + f'<g mask="url(#chrFade)">{s}</g>'

# ---- FX & HITS (0.23.0): two speakers, a lightning strike, shockwaves on the floor, a riser ----
def speaker(cx, b, h, color, seed):
    w = h * 0.62
    t = b - h
    p = (f'<rect x="{cx-w/2:.1f}" y="{t:.1f}" width="{w:.1f}" height="{h}" rx="3"/>'
         f'<circle cx="{cx}" cy="{b-h*0.32:.1f}" r="{h*0.22:.1f}"/><circle cx="{cx}" cy="{b-h*0.32:.1f}" r="{h*0.08:.1f}"/>'
         f'<circle cx="{cx}" cy="{t+h*0.2:.1f}" r="{h*0.08:.1f}"/>')
    rect = f"M{cx-w/2+1:.1f},{t+1:.1f} L{cx+w/2-1:.1f},{t+1:.1f} L{cx+w/2-1:.1f},{b-1} L{cx-w/2+1:.1f},{b-1} Z"
    c = circuit(rect, cx-w/2, cx+w/2, t+2, b-2, int(h / 3.5), seed, h*0.18, h*0.12)
    g = gold("", [(cx, b-h*0.32, h*0.03), (cx, t+h*0.2, h*0.025)])
    clear = (f'<circle cx="{cx}" cy="{b-h*0.32:.1f}" r="{h*0.22+2:.1f}" fill="#1a0b0f"/>'
             f'<circle cx="{cx}" cy="{t+h*0.2:.1f}" r="{h*0.08+2:.1f}" fill="#1a0b0f"/>')
    return c + clear + placed(p, color) + g, [cx-w*0.3, cx-w*0.1, cx+w*0.1, cx+w*0.3], t, color

def fx_hits():
    s = stage("fxh")
    hit = 1068
    rings = "".join(f'<ellipse cx="{hit}" cy="{HZ+8+i*7}" rx="{40+i*46}" ry="{6+i*6}" opacity="{0.95-i*0.17:.2f}"/>' for i in range(5))
    s += neon(rings, PINK, 1.3)
    riser = "M930," + str(B - 70) + " " + " ".join(f"L{930+i*2.4:.1f},{B-70 - math.sin(i*0.32*(1+i/70))*(2+i*0.32):.1f}" for i in range(120))
    s += f'<g opacity="0.75">{neon(f"<path d=\"{riser}\"/>", RED, 1.1)}</g>'
    bolt = f'M{hit+30},-10 L{hit-8},{60} L{hit+12},{66} L{hit-18},{140} L{hit+4},{144} L{hit-6},{HZ}'
    s += f'<g filter="url(#glow6)" stroke="{PEARL}" stroke-width="7" fill="none" opacity="0.5"><path d="{bolt}"/></g>'
    s += neon(f'<path d="{bolt}"/>', GOLD, 2.4) + f'<path d="{bolt}" stroke="{PEARL}" stroke-width="1" fill="none"/>'
    spark = "".join(f'<line x1="{hit+10*math.cos(a):.1f}" y1="{HZ-2+5*math.sin(a):.1f}" x2="{hit+34*math.cos(a):.1f}" y2="{HZ-2+14*math.sin(a):.1f}"/>' for a in [k*math.pi/8 for k in range(9, 16)])
    s += neon(spark, GOLD, 1.4) + f'<circle cx="{hit-6}" cy="{HZ-1}" r="6" fill="{PEARL}" opacity="0.9"/>'
    for drawn, xs, top, color in (speaker(888, B, 82, PINK, 71), speaker(1222, B, 122, ORANGE, 72)):
        s += beams(xs, top, color) + drawn
    return fade_defs("fxh") + f'<g mask="url(#fxhFade)">{s}</g>'

# ---- SOLO VIOLIN (0.23.0; the owner: "specific artwork for solo instruments like the lewis Pyle violin ... the grid theme
# that the groups use but with this style image", of mock-up B's tilted circuit instrument; "build it exactly like your
# mockup"): one violin tilted on the Tron floor, circuits and a chip inside, its strings beams, the bow a blade of light,
# HUD brackets and its open strings. Shown instead of STRINGS for a solo violin (orchestra::soloOf).
def solo_violin():
    cx, top, h, tilt = 1050, 80, 118, -16
    pivot = f"{cx} {top + h * 0.55:.0f}"
    r = random.Random(11)
    traces = []
    for _ in range(46):
        x, y = r.uniform(cx - 0.4 * h, cx + 0.4 * h), r.uniform(top + 6, top + h - 6)
        d = f"M{x:.0f},{y:.0f}"
        for _ in range(r.randint(2, 4)):
            if r.random() < 0.5: x += r.choice([-1, 1]) * r.uniform(6, 0.2 * h)
            else: y += r.choice([-1, 1]) * r.uniform(5, 0.15 * h)
            d += f" L{x:.0f},{y:.0f}"
        traces.append(f'<path d="{d}"/><circle cx="{x:.0f}" cy="{y:.0f}" r="2.3" fill="{GOLD}" stroke="none"/>')
    t = "".join(traces)
    k = h / 133.0
    circuits = (f'<defs><clipPath id="solBody"><path d="{body(cx, top, h, 0.1)}"/></clipPath></defs><g clip-path="url(#solBody)">'
                f'<g filter="url(#glow6)" stroke="{GOLD}" stroke-width="2.2" fill="none" opacity="0.55">{t}</g>'
                f'<g stroke="{GOLD}" stroke-width="1.2" fill="none" opacity="0.95">{t}</g></g>'
                f'<rect x="{cx-11*k:.1f}" y="{top+84*k:.1f}" width="{22*k:.1f}" height="{15*k:.1f}" rx="2" fill="#2a0c12" stroke="{GOLD}" stroke-width="1.2"/>')
    xs = [cx - 4.5 * k + i * 3 * k for i in range(4)]
    beams = "".join(f'<line x1="{x:.1f}" y1="-60" x2="{x:.1f}" y2="{top + 119 * k:.1f}"/>' for x in xs)
    beam = f'<g filter="url(#glow6)" stroke="{PINK}" stroke-width="2.6" opacity="0.45">{beams}</g><g stroke="{PEARL}" stroke-width="0.8" opacity="0.7">{beams}</g>'
    violin = beam + circuits + instrument(cx, top, h, RED, neck=0.42)
    s = stage("sol")
    # its reflection in the floor (as the groups' instruments have), then the violin, tilted as mock-up B's cello
    s += f'<g transform="translate(0,{2*HZ}) scale(1,-1)" opacity="0.14"><g transform="rotate({-tilt} {pivot})">{instrument(cx, top, h, RED, neck=0.42, inner=False)}</g></g>'
    s += f'<g transform="rotate({tilt} {pivot})">{violin}</g>'
    # the bow: a blade of light across the strings
    s += neon('<path d="M884,192 L1222,72"/>', GOLD, 2.2) + neon('<path d="M880,198 L1224,80"/>', ORANGE, 0.9)
    # HUD brackets and readouts (the violin's open strings)
    hud = 'M900,40 L900,24 L928,24 M1172,24 L1200,24 L1200,40 M900,196 L900,208 L928,208 M1172,208 L1200,208 L1200,196'
    s += neon(f'<path d="{hud}"/>', PINK, 1.2)
    txt = 'font-family:Michroma; font-size:9px; letter-spacing:2px; fill:' + PEARL
    s += (f'<text x="1222" y="52" style="{txt}" opacity="0.8">G3 · D4 · A4 · E5</text>'
          f'<text x="1222" y="68" style="{txt}" opacity="0.55">SOLO // 4 STR</text>'
          f'<text x="1222" y="198" style="{txt}" opacity="0.55">LEADER\'S CHAIR</text>')
    return fade_defs("sol") + f'<g mask="url(#solFade)">{s}</g>'

# ---- the other solos (0.24.0): SOLO VIOLIN's look for viola, cello and bass (bowed, their own outlines for cello and bass),
# and the group pictures' trumpet, horn, trombone, flute, oboe, clarinet drawn big and tilted as they're played, brass
# sending gold sound waves from its bell; a HUD with each one's open strings or range.
TXT = 'font-family:Michroma; font-size:9px; letter-spacing:2px; fill:' + PEARL

def hud(line1, line2, line3):
    h = 'M900,40 L900,24 L928,24 M1172,24 L1200,24 L1200,40 M900,196 L900,208 L928,208 M1172,208 L1200,208 L1200,196'
    return (neon(f'<path d="{h}"/>', PINK, 1.2) +
            f'<text x="1222" y="52" style="{TXT}" opacity="0.8">{line1}</text>'
            f'<text x="1222" y="68" style="{TXT}" opacity="0.55">{line2}</text>'
            f'<text x="1222" y="198" style="{TXT}" opacity="0.55">{line3}</text>')

def wrap(tag, inner):
    return fade_defs(tag) + f'<g mask="url(#{tag}Fade)">{stage(tag)}{inner}</g>'

def bowed(tag, h, neck, tilt, color, seed, endpin, bow, lines, shape=None):
    """A violin-family solo: SOLO VIOLIN's drawing at this instrument's size (circuits + chip, string beams, the bow)."""
    cx = 1050
    top = HZ - h - 6 - endpin
    pivot = f"{cx} {top + h * 0.55:.0f}"
    k = h / 133.0
    def drawn(with_extras):
        r = random.Random(seed)
        traces = []
        for _ in range(int(h / 2.6)):
            x, y = r.uniform(cx - 0.4 * h, cx + 0.4 * h), r.uniform(top + 6, top + h - 6)
            d = f"M{x:.0f},{y:.0f}"
            for _ in range(r.randint(2, 4)):
                if r.random() < 0.5: x += r.choice([-1, 1]) * r.uniform(6, 0.2 * h)
                else: y += r.choice([-1, 1]) * r.uniform(5, 0.15 * h)
                d += f" L{x:.0f},{y:.0f}"
            traces.append(f'<path d="{d}"/><circle cx="{x:.0f}" cy="{y:.0f}" r="2.3" fill="{GOLD}" stroke="none"/>')
        t = "".join(traces)
        cid = f"{tag}Body{int(with_extras)}"
        s = ""
        if with_extras:
            xs = [cx - 4.5 * k + i * 3 * k for i in range(4)]
            beams = "".join(f'<line x1="{x:.1f}" y1="-80" x2="{x:.1f}" y2="{top + 119 * k:.1f}"/>' for x in xs)
            s += f'<g filter="url(#glow6)" stroke="{PINK}" stroke-width="2.6" opacity="0.45">{beams}</g><g stroke="{PEARL}" stroke-width="0.8" opacity="0.7">{beams}</g>'
            s += (f'<defs><clipPath id="{cid}"><path d="{body(cx, top, h, 0.1, shape)}"/></clipPath></defs><g clip-path="url(#{cid})">'
                  f'<g filter="url(#glow6)" stroke="{GOLD}" stroke-width="2.2" fill="none" opacity="0.55">{t}</g>'
                  f'<g stroke="{GOLD}" stroke-width="1.2" fill="none" opacity="0.95">{t}</g></g>'
                  f'<rect x="{cx-11*k:.1f}" y="{top+84*k:.1f}" width="{22*k:.1f}" height="{15*k:.1f}" rx="2" fill="#2a0c12" stroke="{GOLD}" stroke-width="1.2"/>')
        s += instrument(cx, top, h, color, neck=neck, inner=with_extras, shape=shape)
        if endpin:
            s += neon(f'<path d="M{cx},{top + h} L{cx},{top + h + endpin}"/>', color, 1.4)
        return s
    s = f'<g transform="translate(0,{2*HZ}) scale(1,-1)" opacity="0.14"><g transform="rotate({tilt} {pivot})">{drawn(False)}</g></g>'
    s += f'<g transform="rotate({tilt} {pivot})">{drawn(True)}</g>'
    (x0, y0), (x1, y1) = bow
    s += neon(f'<path d="M{x0},{y0} L{x1},{y1}"/>', GOLD, 2.2) + neon(f'<path d="M{x0-4},{y0+6} L{x1+2},{y1+8}"/>', ORANGE, 0.9)
    return wrap(tag, s + hud(*lines))

def blown(tag, make, k, tilt, pivot_up, waves, lines):
    """A wind solo: the group picture's instrument drawn k times bigger and tilted as it's played, its beams, a HUD;
    brass sends gold sound waves from its bell."""
    cx = 1050
    pivot = f"{cx} {B - pivot_up}"
    def drawn(main):
        global placed
        plain = placed
        placed = lambda d, c: neon(d, c, 1.8)   # (no reflection inside: the whole tilted picture gets one below)
        try:
            g, xs, top = make(cx, B)
        finally:
            placed = plain
        s = f'<g transform="translate({cx},{B}) scale({k}) translate({-cx},{-B})">{g}</g>'
        if main:
            sx = [cx + (x - cx) * k for x in xs]
            st = B - (B - top) * k
            beams = "".join(f'<line x1="{x:.1f}" y1="{st - 90:.1f}" x2="{x:.1f}" y2="{st:.1f}"/>' for x in sx)
            s = f'<g filter="url(#glow6)" stroke="{PINK}" stroke-width="2.6" opacity="0.4">{beams}</g><g stroke="{PEARL}" stroke-width="0.8" opacity="0.6">{beams}</g>' + s
            if waves:
                xc = sum(sx) / len(sx)
                arcs = ""
                for i in range(4):
                    span, y = 16 + i * 9, st - 8 - i * 10
                    arcs += f'<path d="M{xc - span:.1f},{y:.1f} Q{xc:.1f},{y - 10 - i * 3:.1f} {xc + span:.1f},{y:.1f}" opacity="{0.95 - i * 0.2:.2f}"/>'

                s += neon(arcs, GOLD, 1.3)
        return s
    s = f'<g transform="translate(0,{2*HZ}) scale(1,-1)" opacity="0.14"><g transform="rotate({tilt} {pivot})">{drawn(False)}</g></g>'
    s += f'<g transform="rotate({tilt} {pivot})">{drawn(True)}</g>'
    return wrap(tag, s + hud(*lines))

# The other solo pictures (0.24.0; the owner: "Build it and improve the bass and cello", after the nine mock-ups):
# (file name, lettering, scene). Written as solo_<name>.html beside SOLO VIOLIN's.
# ---- SOLO GUITAR (0.25.0; the owner: "lets make the solo guitar artwork", with STRUM): a steel-string acoustic in the
# solo pictures' look: its own outline (GUITAR_BODY), a round sound hole and rosette, the bridge and scratchplate, a long
# fretted neck and a headstock with six tuners; circuits inside the body around the hole, its six strings as beams, a gold
# pick at the end of a down-strum's arcs where the violin has its bow; the HUD its open strings.
GUITAR_BODY = mirrored ([("M", 1090, 95), ("C", 1072, 95, 1058, 101, 1058, 116), ("C", 1058, 130, 1068, 136, 1066, 148),
                         ("C", 1064, 160, 1042, 168, 1042, 192), ("C", 1042, 216, 1064, 229, 1090, 229)])

def solo_guitar():
    # Proportions of a real 14-fret steel-string (0.25.1, the owner: "The neck ... seems too long"): the neck from the nut
    # to the body 0.70 of the body's length, the headstock 0.30; the bridge where the scale puts it (nut + scale).
    cx, h, tilt = 990, 140, 62
    top = 132 - h / 2
    pivot = f"{cx} {top + h * 0.5:.0f}"
    k = h / 133.0
    hole_y, hole_r = top + 0.30 * h, 0.115 * h
    neck_len, head_len = 0.70 * h, 0.30 * h
    bridge_y = top - neck_len + neck_len / (1 - 2 ** (-14 / 12))
    nut_y = top - neck_len
    head_top = nut_y - head_len
    spread_bridge, spread_nut = 5.2 * k, 3.6 * k   # (the strings' half-width at the saddle and the nut)
    def string_x(i, at_nut):
        sp = spread_nut if at_nut else spread_bridge
        return cx - sp + i * 2 * sp / 5

    def drawn(main):
        out = ""
        if main:
            # the strings as beams, up through the frame and down to the bridge
            beams = "".join(f'<line x1="{string_x(i, True) + (string_x(i, True) - string_x(i, False)) * 0.9:.1f}" y1="{nut_y - 1.5 * neck_len:.1f}" '
                            f'x2="{string_x(i, False):.1f}" y2="{bridge_y:.1f}"/>' for i in range(6))
            out += f'<g filter="url(#glow6)" stroke="{PINK}" stroke-width="2.4" opacity="0.4">{beams}</g><g stroke="{PEARL}" stroke-width="0.7" opacity="0.6">{beams}</g>'
            # circuits inside the body, then the sound hole cleared over them
            r = random.Random(25)
            traces = []
            for _ in range(int(h / 2.4)):
                x, y = r.uniform(cx - 0.42 * h, cx + 0.42 * h), r.uniform(top + 8, top + h - 6)
                d = f"M{x:.0f},{y:.0f}"
                for _ in range(r.randint(2, 4)):
                    if r.random() < 0.5: x += r.choice([-1, 1]) * r.uniform(6, 0.2 * h)
                    else: y += r.choice([-1, 1]) * r.uniform(5, 0.15 * h)
                    d += f" L{x:.0f},{y:.0f}"
                traces.append(f'<path d="{d}"/><circle cx="{x:.0f}" cy="{y:.0f}" r="2.3" fill="{GOLD}" stroke="none"/>')
            t = "".join(traces)
            out += (f'<defs><clipPath id="sgBody"><path d="{body(cx, top, h, 0.08, GUITAR_BODY)}"/></clipPath></defs><g clip-path="url(#sgBody)">'
                    f'<g filter="url(#glow6)" stroke="{GOLD}" stroke-width="2.2" fill="none" opacity="0.55">{t}</g>'
                    f'<g stroke="{GOLD}" stroke-width="1.2" fill="none" opacity="0.95">{t}</g></g>')
            out += f'<circle cx="{cx}" cy="{hole_y:.1f}" r="{hole_r + 4:.1f}" fill="#160a0e"/>'
        p = f'<path d="{body(cx, top, h, shape=GUITAR_BODY)}"/>'
        if main:
            p += f'<path d="{body(cx, top, h, 0.1, GUITAR_BODY)}" opacity="0.55"/>'
        p += f'<circle cx="{cx}" cy="{hole_y:.1f}" r="{hole_r:.1f}"/><circle cx="{cx}" cy="{hole_y:.1f}" r="{hole_r + 3.2:.1f}" opacity="0.6"/>'
        # the scratchplate (below the hole, the treble side) and the bridge
        p += (f'<path d="M{cx + hole_r * 0.5:.1f},{hole_y + hole_r * 0.9:.1f} C{cx + hole_r * 1.9:.1f},{hole_y + hole_r * 0.4:.1f} '
              f'{cx + hole_r * 2.3:.1f},{hole_y + hole_r * 1.9:.1f} {cx + hole_r * 1.3:.1f},{hole_y + hole_r * 2.6:.1f} '
              f'C{cx + hole_r * 0.6:.1f},{hole_y + hole_r * 2.9:.1f} {cx + hole_r * 0.2:.1f},{hole_y + hole_r * 1.6:.1f} {cx + hole_r * 0.5:.1f},{hole_y + hole_r * 0.9:.1f} Z" opacity="0.7"/>')
        p += f'<rect x="{cx - 0.17 * h:.1f}" y="{bridge_y - 0.025 * h:.1f}" width="{0.34 * h:.1f}" height="{0.05 * h:.1f}" rx="2"/>'
        # the neck (narrowing to the nut), its frets, the headstock
        wb, wn = 6.2 * k, 4.6 * k
        p += f'<path d="M{cx - wb:.1f},{top + 2:.1f} L{cx - wn:.1f},{nut_y:.1f} L{cx + wn:.1f},{nut_y:.1f} L{cx + wb:.1f},{top + 2:.1f}"/>'
        scale = neck_len / (1 - 2 ** (-14 / 12))   # (the body joins the neck at the 14th fret)
        frets = ""
        for f in range(1, 15):
            y = nut_y + scale * (1 - 2 ** (-f / 12))
            w = wn + (wb - wn) * (y - nut_y) / neck_len
            frets += f'<line x1="{cx - w:.1f}" y1="{y:.1f}" x2="{cx + w:.1f}" y2="{y:.1f}"/>'
        p += f'<g opacity="0.55">{frets}</g>'
        p += (f'<path d="M{cx - wn:.1f},{nut_y:.1f} L{cx - wn * 1.7:.1f},{head_top + 6:.1f} Q{cx},{head_top - 3:.1f} {cx + wn * 1.7:.1f},{head_top + 6:.1f} '
              f'L{cx + wn:.1f},{nut_y:.1f} Z"/>')
        out += neon(p, ORANGE, 1.8)
        # the strings (pearl), the tuners (gold)
        strings = "".join(f'<line x1="{string_x(i, False):.1f}" y1="{bridge_y:.1f}" x2="{string_x(i, True):.1f}" y2="{nut_y:.1f}"/>' for i in range(6))
        tuners = []
        for i in range(6):
            side = -1 if i < 3 else 1
            ty = head_top + 8 + (i % 3) * (head_len - 12) / 3
            tx = cx + side * wn * 1.55
            strings += f'<line x1="{string_x(i, True):.1f}" y1="{nut_y:.1f}" x2="{tx:.1f}" y2="{ty:.1f}" opacity="0.6"/>'
            tuners.append((tx + side * 4, ty, 2.4))
        out += f'<g stroke="{PEARL}" stroke-width="0.7" opacity="0.9">{strings}</g>'
        if main:
            out += gold("", tuners)
        return out

    s = f'<g transform="translate(0,{2*HZ}) scale(1,-1)" opacity="0.14"><g transform="rotate({tilt} {pivot})">{drawn(False)}</g></g>'
    s += f'<g transform="rotate({tilt} {pivot})">{drawn(True)}'
    # a down-strum across the strings between the hole and the bridge: gold arcs, the pick at their end
    sy = (hole_y + bridge_y) / 2 - 4
    arcs = "".join(f'<path d="M{cx - 40 + i * 4:.1f},{sy - 18 + i * 11:.1f} Q{cx:.1f},{sy - 6 + i * 11:.1f} {cx + 40 - i * 4:.1f},{sy - 18 + i * 11:.1f}" opacity="{1.0 - i * 0.28:.2f}"/>' for i in range(3))
    s += neon(arcs, GOLD, 1.8)
    px, py = cx + 50, sy - 24
    pick = (f'M{px - 9:.1f},{py - 7:.1f} Q{px:.1f},{py - 13:.1f} {px + 9:.1f},{py - 7:.1f} Q{px + 7:.1f},{py + 6:.1f} {px:.1f},{py + 13:.1f} '
            f'Q{px - 7:.1f},{py + 6:.1f} {px - 9:.1f},{py - 7:.1f} Z')
    s += (f'<path d="{pick}" fill="{GOLD}" opacity="0.8" filter="url(#glow6)"/><path d="{pick}" fill="{GOLD}"/>'
          f'<path d="{pick}" fill="none" stroke="{PEARL}" stroke-width="0.8" opacity="0.8"/>')
    s += '</g>'
    return wrap("sgt", s + hud("E2 · A2 · D3 · G3 · B3 · E4", "STEEL // 6 STR", "STRUM // DOWN · UP"))


SOLOS = [
    ("viola", "SOLO VIOLA", lambda: bowed("sva", 126, 0.42, -16, PINK, 12, 0, ((880, 196), (1222, 74)), ("C3 · G3 · D4 · A4", "SOLO // 4 STR", "PRINCIPAL'S CHAIR"))),
    ("cello", "SOLO CELLO", lambda: bowed("svc", 114, 0.38, -10, RED, 13, 20, ((870, 176), (1230, 112)), ("C2 · G2 · D3 · A3", "SOLO // 4 STR", "PRINCIPAL'S CHAIR"), CELLO_BODY)),
    ("bass", "SOLO BASS", lambda: bowed("svb", 128, 0.34, -8, ORANGE, 14, 12, ((870, 188), (1230, 136)), ("E1 · A1 · D2 · G2", "SOLO // 4 STR", "PRINCIPAL'S CHAIR"), BASS_BODY)),
    ("trumpet", "SOLO TRUMPET", lambda: blown("stp", trumpet, 2.0, 16, 80, True, ("E3 — C6", "Bb // 3 VALVES", "PRINCIPAL'S CHAIR"))),
    ("horn", "SOLO HORN", lambda: blown("shn", horn, 1.8, 8, 80, True, ("B1 — F5", "F // 4 ROTARY", "PRINCIPAL'S CHAIR"))),
    ("trombone", "SOLO TROMBONE", lambda: blown("stb", trombone, 1.25, 14, 95, True, ("E2 — F5", "Bb // SLIDE 1-7", "PRINCIPAL'S CHAIR"))),
    ("flute", "SOLO FLUTE", lambda: blown("sfl", flute, 1.55, 70, 70, False, ("C4 — C7", "C // BOEHM", "PRINCIPAL'S CHAIR"))),
    ("oboe", "SOLO OBOE", lambda: blown("sob", oboe, 1.85, 22, 90, False, ("Bb3 — A6", "C // DOUBLE REED", "PRINCIPAL'S CHAIR"))),
    ("clarinet", "SOLO CLARINET", lambda: blown("scl", clarinet, 1.75, 22, 90, False, ("D3 — Bb6", "Bb // SINGLE REED", "PRINCIPAL'S CHAIR"))),
    ("guitar", "ACOUSTIC GUITAR", solo_guitar),   # (0.25.0; named ACOUSTIC GUITAR in 0.25.1)
]

GROUPS = [
    ("STRINGS", strings, "font-family:Orbitron; font-weight:900; letter-spacing:8px; font-size:80px;", f"linear-gradient(180deg,{PEARL},{PINK} 55%,{RED})"),
    ("BRASS", brass, "font-family:Orbitron; font-weight:900; letter-spacing:8px; font-size:80px;", f"linear-gradient(180deg,{PEARL},{PINK} 55%,{RED})"),
    ("WOODWINDS", woodwinds, "font-family:Orbitron; font-weight:900; letter-spacing:8px; font-size:64px;", f"linear-gradient(180deg,{PEARL},{PINK} 55%,{RED})"),
    ("PERCUSSION", percussion_scene, "font-family:Orbitron; font-weight:900; letter-spacing:8px; font-size:56px;", f"linear-gradient(180deg,{PEARL},{PINK} 55%,{RED})"),
    ("KEYS &amp; HARP", keys_harp, "font-family:Orbitron; font-weight:900; letter-spacing:8px; font-size:54px;", f"linear-gradient(180deg,{PEARL},{PINK} 55%,{RED})"),
    ("CHOIR", choir_scene, "font-family:Orbitron; font-weight:900; letter-spacing:8px; font-size:80px;", f"linear-gradient(180deg,{PEARL},{PINK} 55%,{RED})"),
    ("FX &amp; HITS", fx_hits, "font-family:Orbitron; font-weight:900; letter-spacing:8px; font-size:66px;", f"linear-gradient(180deg,{PEARL},{PINK} 55%,{RED})"),
]

def banner(i, name, scene, style, fill, w=1424, h=285):
    defs = ''.join(f'<filter id="glow{g}" x="-20%" y="-20%" width="140%" height="140%"><feGaussianBlur stdDeviation="{g}"/></filter>' for g in (6,))
    svg = (f'<svg class="scene" viewBox="0 0 {w} {h}" width="{w}" height="{h}"><defs>{defs}'
           f'<radialGradient id="haze{i}" cx="78%" cy="45%" r="45%"><stop offset="0" stop-color="{RED}" stop-opacity="0.22"/><stop offset="1" stop-color="{RED}" stop-opacity="0"/></radialGradient></defs>'
           f'<rect width="{w}" height="{h}" fill="url(#haze{i})"/>{stars(i*7+3, w, h)}{scene()}'
           f'<line x1="0" y1="{h-14}" x2="{w}" y2="{h-14}" stroke="url(#lineg)" stroke-width="2"/></svg>')
    return (f'<div class="banner"><div class="bands"></div>{svg}'
            f'<div class="title" style="{style} background:{fill}; -webkit-background-clip:text; background-clip:text;">{name}</div>'
            f'<div class="title glowcopy" style="{style}">{name}</div></div>')

CSS = fonts + f"""
* {{ box-sizing: border-box; }}
body {{ margin:0; background:#0b0809; }}
.banner {{ position:relative; width:1424px; height:285px; border-radius:10px; overflow:hidden;
  background: linear-gradient(180deg,#160a0d 0%,#1d0b10 60%,#14080b 100%); border:1.5px solid rgba(255,106,36,0.55); }}
.bands {{ position:absolute; inset:0; background: repeating-linear-gradient(180deg, rgba(255,45,110,0.035) 0 2px, transparent 2px 9px),
  linear-gradient(180deg, transparent 30%, rgba(255,42,46,0.10) 48%, transparent 66%); }}
.scene {{ position:absolute; left:0; top:0; }}
.title {{ position:absolute; left:70px; top:50%; transform:translateY(-50%); color:transparent; white-space:nowrap; z-index:2; line-height:1; }}
.glowcopy {{ color: rgba(255,60,90,0.9); filter: blur(14px); z-index:1; opacity:0.55; }}
"""
LINEG = f'<svg width="0" height="0" style="position:absolute"><defs><linearGradient id="lineg" x1="0" x2="1"><stop offset="0" stop-color="{PINK}" stop-opacity="0"/><stop offset="0.2" stop-color="{PINK}"/><stop offset="0.8" stop-color="{ORANGE}"/><stop offset="1" stop-color="{ORANGE}" stop-opacity="0"/></linearGradient></defs></svg>'

NAMES = ["strings", "brass", "woodwinds", "percussion", "keys", "choir", "fx"]

if __name__ == "__main__":
    out = pathlib.Path(sys.argv[2] if len(sys.argv) > 2 else ".")
    css = CSS + " body{margin:0;padding:0;} .banner{border:none;border-radius:0;}"
    for i, g in enumerate(GROUPS):
        (out / f"{NAMES[i]}.html").write_text(f'<html><head><style>{css}</style></head><body>{LINEG}{banner(i, *g)}</body></html>')
    solo = banner(0, "SOLO VIOLIN", solo_violin, "font-family:Orbitron; font-weight:900; letter-spacing:8px; font-size:54px;",
                  f"linear-gradient(180deg,{PEARL},{PINK} 55%,{RED})")
    (out / "solo_violin.html").write_text(f'<html><head><style>{css}</style></head><body>{LINEG}{solo}</body></html>')
    for name, title, scene in SOLOS:
        st = f"font-family:Orbitron; font-weight:900; letter-spacing:8px; font-size:{54 if len(title) <= 11 else 46}px;"
        page = banner(0, title, scene, st, f"linear-gradient(180deg,{PEARL},{PINK} 55%,{RED})")
        (out / f"solo_{name}.html").write_text(f'<html><head><style>{css}</style></head><body>{LINEG}{page}</body></html>')
