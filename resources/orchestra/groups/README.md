# The instrument groups' artwork (PR7-O 0.19.0)

Seven wide neon banners, one per instrument group, shown on the INSTRUMENT page's front panel for whatever is loaded
(`source/ui/GroupArt.*`): `strings.jpg`, `brass.jpg`, `woodwinds.jpg`, `percussion.jpg`, `keys.jpg`
(KEYS & HARP), `choir.jpg`, `fx.jpg` (FX & HITS). 2136 x 428 each. Our own scenes, drawn as SVG by `art.py` in the PR7
family's colours (pink `ff2d6e`, red `ff2a2e`, orange `ff6a24`, gold `ffb347`, pearl), after the owner approved the
mock-ups ("Build it"), as PR7-K 1.32.0's faceplate pictures.

0.23.0: STRINGS is "Grid + Lasers" (the owner chose it from four cyberpunk / Tron mock-ups): the whole section (violin,
viola, cello, bass at their real sizes) as neon wireframes on a Tron floor, mirrored in it, their strings laser beams up
through the frame and down into the floor as light trails, gold circuits inside cello and bass; lettered in Orbitron.
BRASS and WOODWINDS follow it (the owner: "in the same style now so they all match", then "with the bright circuits like
strings has"): trumpet (drawn 1.3x: at true scale it was too small to read), horn, trombone, tuba bells up; flute, oboe,
clarinet, bassoon standing; each with STRINGS' gold circuits clipped inside it (`circuit`), gold valves / key pads, laser
beams up from the bells and tubes, reflections and trails; lettered in Orbitron (BRASS 80 px, WOODWINDS 64 px).
PERCUSSION (snare, timpani, gong, bass drum), KEYS & HARP (glockenspiel, celesta, grand piano with its lid up, harp with
its strings in pearl), CHOIR (five robed singers, soprano to bass, gold folders, a faint gothic arch) and FX & HITS (two
speakers with their cones kept clear, a lightning strike sending shockwave rings over the floor, a riser) follow too (the
owner: "Build it all"): all seven in Orbitron now.

`solo_violin.jpg` (0.23.0; the owner: "specific artwork for solo instruments like the lewis Pyle violin ... the grid theme
that the groups use but with this style image", then "build it exactly like your mockup"): one violin tilted on the Tron
floor (mock-up B's look), bright circuits and a chip inside, its strings beams, the bow a blade of light, HUD brackets
and its open strings (G3 D4 A4 E5), lettered SOLO VIOLIN. The plugin shows it instead of STRINGS for one solo violin
(`orchestra::soloOf`). `art.py` writes `solo_violin.html` beside the groups; `render.js` shoots it too.

0.24.0: nine more solo pictures (the owner: "Build it and improve the bass and cello"): `solo_viola`, `solo_cello`,
`solo_bass` (bowed like the violin; the cello broader with a deeper waist, the bass with its sloping shoulders:
`CELLO_BODY` / `BASS_BODY`), `solo_trumpet`, `solo_horn`, `solo_trombone` (the BRASS picture's instruments drawn big,
gold sound waves from the bell), `solo_flute`, `solo_oboe`, `solo_clarinet` (the WOODWINDS picture's, tilted as played).
Each HUD gives the open strings or the range and key. STRINGS itself keeps the violin outline for all four.

The lettering uses Google Fonts under the SIL Open Font Licence (Cinzel, Russo One, Michroma, Bebas Neue, Audiowide,
Cormorant Garamond, Orbitron), baked into the pictures: the fonts themselves aren't in the plugin.

To make them again:

1. Download the fonts' `ofl` folders (github.com/google/fonts, `ofl/<name>`).
2. `python3 art.py <ofl folder> <out folder>` writes `<group>.html`.
3. `node render.js <out folder>` shoots each at 1.5x with Playwright.
4. Save each PNG as a JPEG (quality 90). The plugin pulls every hue into 324-36 degrees on load (`orchestra::inFamily`).

0.25.0: `solo_guitar.jpg` (the owner: "lets make the solo guitar artwork", with STRUM): a steel-string acoustic lying across,
neck rising to the right, its sound hole kept clear of the circuits, a gold pick at the end of a strum's arcs; the HUD its
open strings. The plugin shows it for one guitar (`orchestra::soloOf`).
Next release: the guitar at a real steel-string's proportions (the neck was too long) and lettered ACOUSTIC GUITAR (the owner).
