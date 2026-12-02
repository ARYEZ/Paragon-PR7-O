# The instrument groups' artwork for PR7-O's INSTRUMENT page (0.19.0; resources/orchestra/groups/README.md): seven
# wide neon banners, our own scenes drawn as SVG, each group's name in its own lettering (Google Fonts, SIL Open Font
# Licence: Cinzel, Russo One, Michroma, Bebas Neue, Audiowide, Cormorant Garamond, Orbitron; baked into the pictures).
# 0.23.0: STRINGS is "Grid + Lasers" (the owner chose it from four mock-ups), lettered in Orbitron.
# python3 art.py <google-fonts ofl folder> <out folder>: writes <group>.html; render.js shoots them, then the JPEGs.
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

def body(cx, top, h, inset=0.0):
    k = h / 133.0
    s = ""
    for cmd, *pts in BODY:
        xy = []
        for i in range(0, len(pts), 2):
            x = cx + (pts[i] - 1090) * k * (1 - inset)
            y = top + h * inset * 0.5 + (pts[i + 1] - 95) * k * (1 - inset)
            xy.append(f"{x:.1f},{y:.1f}")
        s += cmd + " ".join(xy) + " "
    return s + "Z"

def instrument(cx, top, h, color, neck=0.45, inner=True):
    """A neon wireframe of the violin family: body (and an inner Tron line), neck, scroll, f-holes, strings."""
    k = h / 133.0
    nt = top - h * neck
    p = f'<path d="{body(cx, top, h)}"/>'
    if inner:
        p += f'<path d="{body(cx, top, h, 0.12)}" opacity="0.6"/>'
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

def brass():
    s = grid(760, 1424, 232, 53, ORANGE)
    rays = ''.join(f'<line x1="1318" y1="100" x2="{1318 + 170*math.cos(a):.0f}" y2="{100 + 170*math.sin(a):.0f}"/>' for a in [i*math.pi/10 for i in range(-4, 5)])
    s += f'<g stroke="{GOLD}" stroke-width="1" opacity="0.35">{rays}</g>'
    # a trumpet, bell to the right: the bell pipe along the top from the back bend, flaring to the bell
    bellpipe = ('M1000,88 L1180,88 C1230,88 1270,70 1318,46 M1000,112 L1180,112 C1230,112 1270,130 1318,154 '
                'M1000,88 C968,88 958,112 1000,112')
    # the lead pipe from the mouthpiece, forward under the bell, the main tuning slide's bend back to the valves
    lead = ('M905,140 L1240,140 C1268,140 1268,178 1240,178 L1172,178 '
            'M893,132 L905,136 L905,144 L893,148 Z')
    # three valves with their caps and finger buttons, and the valve slides below
    valves = ''
    for i, x in enumerate((1084, 1112, 1140)):
        valves += f'<rect x="{x}" y="84" width="20" height="100" rx="5"/><line x1="{x+10}" y1="84" x2="{x+10}" y2="66"/><ellipse cx="{x+10}" cy="62" rx="9" ry="4"/>'
    slides = 'M1094,184 L1094,206 C1094,214 1122,214 1122,206 L1122,184 M1150,184 L1150,214 C1150,224 1176,224 1176,214 L1176,178'
    bell = '<ellipse cx="1318" cy="100" rx="13" ry="54"/>'
    return (s + neon(f'<path d="{bellpipe}"/>', ORANGE, 2.4) + neon(f'<path d="{lead}"/>', PINK, 2.0)
            + neon(valves, GOLD, 1.6) + neon(f'<path d="{slides}"/>', PINK, 1.6) + neon(bell, GOLD, 2.0))

def woodwinds():
    s = grid(760, 1424, 232, 53, PINK)
    winds = ''.join(f'<path d="M{850+i*20},{230-i*30} C{950+i*30},{200-i*40} {1050},{250-i*35} {1150+i*20},{205-i*38} S{1330},{170-i*30} {1400},{185-i*34}"/>' for i in range(3))
    inst = ''
    # flute: long and thin, a lip plate near its head
    inst += '<line x1="900" y1="95" x2="1290" y2="40"/><ellipse cx="950" cy="88" rx="10" ry="5" transform="rotate(-8 950 88)"/>'
    inst += ''.join(f'<circle cx="{1020 + k*34}" cy="{78 - k*4.8:.0f}" r="4.5"/>' for k in range(7))
    # clarinet: mouthpiece, keys, a flared bell
    inst += '<path d="M940,170 L955,166 L1230,118 M1230,118 L1270,96 L1276,134 L1236,128"/>'
    inst += ''.join(f'<circle cx="{1000 + k*30}" cy="{157 - k*5.2:.0f}" r="5"/>' for k in range(7))
    # oboe: a short reed, a narrower bell
    inst += '<path d="M980,232 L995,228 L1220,192 L1246,180 L1250,202 L1224,198"/>'
    inst += ''.join(f'<circle cx="{1040 + k*26}" cy="{220 - k*4.2:.0f}" r="4"/>' for k in range(6))
    return s + neon(winds, RED, 1.1) + neon(inst, ORANGE, 2.0)

def percussion():
    s = grid(760, 1424, 236, 49, RED)
    rings = ''.join(f'<ellipse cx="1110" cy="120" rx="{150+i*45}" ry="{36+i*11}" opacity="{0.8-i*0.2}"/>' for i in range(3))
    drum = ('<ellipse cx="1110" cy="120" rx="110" ry="28"/>'
            '<path d="M1000,120 C1004,190 1060,222 1110,222 C1160,222 1216,190 1220,120"/>'
            '<path d="M1040,205 L1025,238 M1180,205 L1195,238 M1110,222 L1110,240"/>')
    mallets = '<line x1="1010" y1="30" x2="1090" y2="112"/><line x1="1215" y1="30" x2="1135" y2="112"/><circle cx="1006" cy="26" r="9"/><circle cx="1219" cy="26" r="9"/>'
    spark = ''.join(f'<line x1="{1110+30*math.cos(a):.0f}" y1="{108+10*math.sin(a):.0f}" x2="{1110+70*math.cos(a):.0f}" y2="{108+24*math.sin(a):.0f}"/>' for a in [i*math.pi/6 for i in range(12)])
    return s + neon(rings, PINK, 1.0) + neon(drum, ORANGE, 2.4) + neon(mallets, GOLD, 2.0) + neon(spark, PEARL, 1.0)

def keys():
    s = ''
    # keys in perspective along the floor
    ks = ''
    for i in range(16):
        x = 820 + i * 38
        ks += f'<path d="M{x},{238} L{x+36},{238} L{x+30+ (i-8)*2},{285} L{x-6+(i-8)*2},{285} Z"/>'
    blacks = ''.join(f'<rect x="{820 + i*38 + 26}" y="238" width="20" height="22" fill="{RED}" opacity="0.5"/>' for i in range(15) if i % 7 not in (2, 6))
    harp = ('<path d="M1080,228 L1080,30 C1140,20 1180,60 1230,52 C1270,46 1290,30 1310,40 L1150,228 Z"/>')
    strs = ''.join(f'<line x1="{1080 + i*7}" y1="{34 + i*1.5:.0f}" x2="{1080 + i*7*0.36:.0f}" y2="226"/>' for i in range(1, 30))
    strs = ''.join(f'<line x1="{1088+i*8}" y1="{36 - (6 if i>10 else 0) + (0 if i<20 else 4)}" x2="{1088+i*2.6:.0f}" y2="224"/>' for i in range(0, 26))
    return s + f'<g stroke="{PINK}" stroke-width="1.2" fill="none" opacity="0.7">{ks}</g>{blacks}' + f'<g stroke="{PEARL}" stroke-width="0.7" opacity="0.6">{strs}</g>' + neon(harp, ORANGE, 2.4)

def choir():
    s = ''
    # a gothic window, light pouring down, rows of singers
    arch = 'M1060,230 L1060,110 C1060,50 1110,20 1140,10 C1170,20 1220,50 1220,110 L1220,230'
    inner = 'M1090,230 L1090,115 C1090,75 1120,50 1140,42 C1160,50 1190,75 1190,115 L1190,230 M1140,42 L1140,230 M1090,140 L1190,140'
    rose = '<circle cx="1140" cy="95" r="20"/>' + ''.join(f'<line x1="1140" y1="95" x2="{1140+20*math.cos(a):.0f}" y2="{95+20*math.sin(a):.0f}"/>' for a in [i*math.pi/4 for i in range(8)])
    light = f'<path d="M1092,230 L1188,230 L1330,285 L950,285 Z" fill="{GOLD}" opacity="0.12"/>'
    singers = ''
    for row, (y, n, r) in enumerate([(250, 9, 9), (270, 11, 10)]):
        for i in range(n):
            x = 1140 + (i - (n - 1) / 2) * (r * 3.2)
            singers += f'<circle cx="{x:.0f}" cy="{y - r*1.6:.0f}" r="{r*0.55:.1f}"/><path d="M{x - r:.0f},{y+6} C{x - r:.0f},{y - r*0.8:.0f} {x + r:.0f},{y - r*0.8:.0f} {x + r:.0f},{y+6}"/>'
    spires = '<path d="M980,230 L980,120 L995,90 L1010,120 L1010,230 M1270,230 L1270,120 L1285,90 L1300,120 L1300,230"/>'
    return s + light + neon(spires, RED, 1.4) + neon(f'<path d="{arch}"/>', ORANGE, 2.4) + neon(f'<path d="{inner}"/>{rose}', PINK, 1.6) + neon(singers, PEARL, 1.1)

def fx():
    s = grid(760, 1424, 236, 49, PINK)
    rays = ''.join(f'<line x1="{1130+18*math.cos(a):.0f}" y1="{120+18*math.sin(a):.0f}" x2="{1130+(150 if i%2 else 95)*math.cos(a):.0f}" y2="{120+(150 if i%2 else 95)*math.sin(a)*0.75:.0f}"/>' for i, a in enumerate([k*math.pi/12 for k in range(24)]))
    rings = ''.join(f'<ellipse cx="1130" cy="120" rx="{40+i*38}" ry="{30+i*28}" opacity="{0.9-i*0.22}"/>' for i in range(4))
    bolt = '<path d="M1000,20 L1030,80 L1012,84 L1050,150"/><path d="M1270,30 L1245,85 L1262,88 L1225,150"/>'
    core = f'<circle cx="1130" cy="120" r="16" fill="{PEARL}" opacity="0.9"/>'
    return s + neon(rings, RED, 1.2) + neon(rays, ORANGE, 1.6) + neon(bolt, GOLD, 2.2) + core

GROUPS = [
    ("STRINGS", strings, "font-family:Orbitron; font-weight:900; letter-spacing:8px; font-size:80px;", f"linear-gradient(180deg,{PEARL},{PINK} 55%,{RED})"),
    ("BRASS", brass, "font-family:RussoOne; letter-spacing:4px; font-size:88px;", f"linear-gradient(180deg,#ffd27a,{ORANGE} 55%,{RED})"),
    ("WOODWINDS", woodwinds, "font-family:Michroma; letter-spacing:10px; font-size:46px;", f"linear-gradient(90deg,{PEARL},{PINK})"),
    ("PERCUSSION", percussion, "font-family:Bebas; letter-spacing:6px; font-size:104px;", f"linear-gradient(180deg,#ffd27a,{ORANGE} 50%,{PINK})"),
    ("KEYS & HARP", keys, "font-family:Audiowide; letter-spacing:4px; font-size:66px;", f"linear-gradient(90deg,{PINK},{GOLD})"),
    ("CHOIR", choir, "font-family:Cormorant; font-weight:500; letter-spacing:22px; font-size:96px;", f"linear-gradient(90deg,{PEARL},{PINK} 70%)"),
    ("FX & HITS", fx, "font-family:Orbitron; font-weight:900; letter-spacing:4px; font-size:76px;", f"linear-gradient(180deg,{PEARL},{PINK} 60%,{RED})"),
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
