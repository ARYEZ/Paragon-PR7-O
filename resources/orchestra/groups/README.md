# The instrument groups' artwork (PR7-O 0.19.0)

Seven wide neon banners, one per instrument group, shown on the INSTRUMENT page's front panel for whatever is loaded
(`source/ui/GroupArt.*`): `strings.jpg`, `brass.jpg` (a trumpet), `woodwinds.jpg`, `percussion.jpg`, `keys.jpg`
(KEYS & HARP), `choir.jpg`, `fx.jpg` (FX & HITS). 2136 x 428 each. Our own scenes, drawn as SVG by `art.py` in the PR7
family's colours (pink `ff2d6e`, red `ff2a2e`, orange `ff6a24`, gold `ffb347`, pearl), after the owner approved the
mock-ups ("Build it"), as PR7-K 1.32.0's faceplate pictures.

0.23.0: STRINGS is "Grid + Lasers" (the owner chose it from four cyberpunk / Tron mock-ups): the whole section (violin,
viola, cello, bass at their real sizes) as neon wireframes on a Tron floor, mirrored in it, their strings laser beams up
through the frame and down into the floor as light trails, gold circuits inside cello and bass; lettered in Orbitron.

The lettering uses Google Fonts under the SIL Open Font Licence (Cinzel, Russo One, Michroma, Bebas Neue, Audiowide,
Cormorant Garamond, Orbitron), baked into the pictures: the fonts themselves aren't in the plugin.

To make them again:

1. Download the fonts' `ofl` folders (github.com/google/fonts, `ofl/<name>`).
2. `python3 art.py <ofl folder> <out folder>` writes `<group>.html`.
3. `node render.js <out folder>` shoots each at 1.5x with Playwright.
4. Save each PNG as a JPEG (quality 90). The plugin pulls every hue into 324-36 degrees on load (`orchestra::inFamily`).
