// Shoots art.py's banners at 1.5x (2136 x 428): node render.js <folder with the .html files>; then, per picture,
// PIL: Image.open(png).convert("RGB").save(jpg, quality=90) (the plugin pulls every hue into the family's range on load).
const { chromium } = require('playwright');
const dir = require('path').resolve(process.argv[2] || '.');
(async () => {
  const b = await chromium.launch();
  const p = await b.newPage({ viewport: { width: 1424, height: 285 }, deviceScaleFactor: 1.5 });
  for (const n of ["strings", "brass", "woodwinds", "percussion", "keys", "choir", "fx", "solo_violin", "solo_viola", "solo_cello", "solo_bass",
                   "solo_trumpet", "solo_horn", "solo_trombone", "solo_flute", "solo_oboe", "solo_clarinet", "solo_guitar"]) {
    await p.goto('file://' + dir + '/' + n + '.html'); await p.waitForTimeout(300);
    await p.screenshot({ path: dir + '/' + n + '.png' });
  }
  await b.close();
})();
