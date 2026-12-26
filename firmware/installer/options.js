/* What a person can choose. Every option only changes stored text, colours or numbers in the theme's own part of the screen program; no instruction changes. map: where each of them is (make_theme.py) */
const R7Options = (() => {
  /* HUD colours by brightness, from the approved mockup: [how bright it was in green, red, green, blue] */
  const HUDS = {
    green: null,
    blue: { white: [232, 242, 255], ramp: [[0, 0, 0, 0], [10, 1, 4, 10], [24, 5, 12, 31], [64, 13, 32, 83], [93, 20, 46, 121], [121, 26, 60, 157], [170, 33, 85, 213], [255, 60, 132, 255]] },
    red: { white: [255, 240, 236], ramp: [[0, 0, 0, 0], [10, 8, 1, 1], [24, 26, 4, 5], [64, 70, 12, 13], [93, 102, 18, 20], [121, 133, 24, 26], [170, 189, 35, 33], [255, 255, 61, 54]] },
    purple: { white: [248, 238, 255], ramp: [[0, 0, 0, 0], [10, 6, 2, 9], [24, 18, 8, 29], [64, 48, 21, 77], [93, 69, 31, 113], [121, 90, 40, 147], [170, 127, 57, 199], [255, 186, 96, 255]] },
    cyan: { white: [234, 252, 255], ramp: [[0, 0, 0, 0], [10, 1, 7, 9], [24, 4, 20, 25], [64, 10, 53, 67], [93, 15, 78, 98], [121, 21, 102, 128], [170, 31, 146, 180], [255, 60, 226, 255]] },
    amber: { white: [255, 246, 228], ramp: [[0, 0, 0, 0], [10, 8, 5, 1], [24, 25, 15, 3], [64, 67, 39, 8], [93, 97, 57, 11], [121, 127, 75, 15], [170, 180, 108, 22], [255, 255, 170, 40]] }
  };
  const BACKS = ['mountains', 'city', 'neon city', 'volcano'];
  /* name, bits by night, bits by day, special (1 ghosts, 2 fireworks, 4 wolf) */
  const VISITORS = [
    ['Banner plane', [13], [13, 2, 5]], ['Airliner', [3], [3]], ['Wingman jet', [6], [6]], ['Helicopter', [8], [8]], ['B-2 bomber', [25], [25]], ['Rocket launch', [16], [16]],
    ['Street race', [30], [30]], ['Police chase', [26], [26]], ['Formula car', [27], [27]], ['Tornado', [28], [28]], ['Sandworm', [18], [18]], ['Shark fin', [29], [29]], ['Eclipses (rare)', [15], [15]],
    ['Jet formation', [], [11]], ['Dogfight', [], [14]], ['Hot air balloons', [], [10]], ['Geese', [], [9]], ['Falcon and eagle', [], [12]], ['Rainbow', [], [17]], ['Bigfoot', [], [19]], ['Sandstorm', [], [1]], ['Stampede', [], [20]],
    ['UFO and the cow', [7], []], ['Black hole', [10], []], ['Dragon', [19], []], ['Night train', [24], []], ['Bats and space station', [12], []], ['Shooting stars', [1], []], ['Meteor shower', [17], []], ['Comet', [14], []], ['Fireball', [5], []], ['Northern lights', [2], []], ['Thunderstorm', [4], []],
    ['Ghosts at 3 AM', [], [], 1], ['Holiday fireworks', [], [], 2], ['Wolf at full moon', [], [], 4]
  ].map(([name, night, day, sp = 0]) => ({ name, night, day, sp }));
  const LEAST = 4;          /* kinds that can come at any time, by day and by night each. fewer would only repeat themselves */
  const usual = v => v.name !== 'Eclipses (rare)' && v.name !== 'UFO and the cow';
  const AREAS = [['Albuquerque', 35.08, -106.65], ['Atlanta', 33.75, -84.39], ['Boise', 43.62, -116.2], ['Boston', 42.36, -71.06], ['Charlotte', 35.23, -80.84], ['Chicago', 41.88, -87.63], ['Cleveland', 41.5, -81.69], ['Dallas', 32.78, -96.8], ['Denver', 39.74, -104.99], ['Detroit', 42.33, -83.05], ['Honolulu', 21.31, -157.86], ['Houston', 29.76, -95.37], ['Indianapolis', 39.77, -86.16], ['Kansas City', 39.1, -94.58], ['Las Vegas', 36.17, -115.14], ['Los Angeles', 34.05, -118.24], ['Miami', 25.76, -80.19], ['Minneapolis', 44.98, -93.27], ['Nashville', 36.16, -86.78], ['New Orleans', 29.95, -90.07], ['New York', 40.71, -74.01], ['Omaha', 41.26, -95.93], ['Philadelphia', 39.95, -75.17], ['Phoenix', 33.45, -112.07], ['Pittsburgh', 40.44, -80], ['Portland', 45.52, -122.68], ['Salt Lake City', 40.76, -111.89], ['San Antonio', 29.42, -98.49], ['San Francisco', 37.77, -122.42], ['Seattle', 47.61, -122.33], ['St. Louis', 38.63, -90.2], ['Tampa', 27.95, -82.46], ['Washington DC', 38.91, -77.04]], MIDDLE = { lat: 39.8, lon: -98.6 };          /* MIDDLE: what the file holds until an area is picked, the middle of the US */
  const TEXTS = ['CATCH ME IF YOU CAN', 'NOT TODAY OFFICER', 'LOOK AT THE ROAD'], NAME = 'SHIMRADAR';
  const defaults = () => ({ name: NAME, banners: [...TEXTS], hud: 'green', snow: true, visitors: VISITORS.map(() => true), back: 4, lat: null, lon: null, sky: 'real' });          /* no area: a person has to pick one */

  /* tidy what was typed. gives back what is wrong, or an empty string */
  const cleanName = t => t.toUpperCase().replace(/\s+/g, ' ').trim();
  const cleanText = t => t.toUpperCase().replace(/[’‘]/g, '').replace(/[♥❤]\uFE0F?/g, '<').replace(/\s+/g, ' ').trim();
  function nameProblem(t, letters) {
    const n = cleanName(t); if (!n) return 'Type at least one letter.'; if ([...n].length > 9) return 'Nine letters at most.';
    const bad = [...n].find(c => !letters[c]); if (bad) return `“${bad}” can’t be drawn. Use A to Z, 0 to 9, a space, a dash, a dot or !`;
    return layout(n, letters).bytes.length > 360 ? 'These letters are too detailed together. Change one of them.' : '';
  }
  function textProblem(t) { const n = cleanText(t); if (n.length > 19) return '19 characters at most.'; const bad = [...n].find(c => !/[A-Z0-9 .:\/!<-]/.test(c)); return bad ? `“${bad}” can’t be drawn. Use A to Z, 0 to 9, a space or . : / - !` : ''; }
  function visitorProblem(on) { const n = VISITORS.filter((v, i) => on[i] && usual(v) && v.night.length).length, d = VISITORS.filter((v, i) => on[i] && usual(v) && v.day.length).length; return n < LEAST || d < LEAST ? `Keep at least ${LEAST} that come by day and ${LEAST} that come by night. You have ${d} by day and ${n} by night, not counting the rare ones.` : ''; }

  function layout(n, letters) {
    const at = {}, bytes = []; const use = c => { if (at[c] === undefined) { at[c] = Object.keys(at).length; off.push(bytes.length); bytes.push(...letters[c][0]); } return at[c]; }, off = [];
    const cs = [...n], w = cs.map(c => letters[c][1]), sum = w.reduce((a, b) => a + b, 0), gap = Math.min(4.4, cs.length > 1 ? (166 - sum) / (cs.length - 1) : 4.4); let x = -(sum + gap * (cs.length - 1)) / 2; const which = [], pos = [];
    for (let i = 0; i < 9; i++) { const c = cs[i] === undefined ? ' ' : cs[i]; which.push(use(c)); if (cs[i] === undefined) pos.push(0); else { pos.push(Math.round(x + 88) - 88); x += w[i] + gap; } }
    return { bytes, off, which, pos };
  }
  const ramp = (r, v) => { let i = 0; while (i < r.length - 2 && v > r[i + 1][0]) i++; const a = r[i], b = r[i + 1], f = (v - a[0]) / (b[0] - a[0]); return [1, 2, 3].map(k => Math.round(a[k] + (b[k] - a[k]) * f)); };
  const c565 = c => (c[0] >> 3) << 11 | (c[1] >> 2) << 5 | c[2] >> 3;

  /* u: the themed screen program, changed in place. m: the map. o: the choices */
  function apply(u, m, o, letters) {
    const w8 = (a, v) => { u[a] = v; }, w16 = (a, v) => { u[a] = v; u[a + 1] = v >> 8; }, w32 = (a, v) => { w16(a, v & 65535); w16(a + 2, v >>> 16); }, r16 = a => u[a] | u[a + 1] << 8, r32 = a => (r16(a) | r16(a + 2) << 16) >>> 0;
    if (String.fromCharCode(...u.subarray(m.opt, m.opt + 4)) !== 'OPT1') throw Error('The options aren’t where they should be.');
    const wrong = nameProblem(o.name, letters) || o.banners.map(textProblem).find(x => x) || visitorProblem(o.visitors); if (wrong) throw Error(wrong);

    const name = cleanName(o.name);
    if (name !== NAME) { const l = layout(name, letters); for (let i = 0; i < 360; i++) w8(m.ltr + i, l.bytes[i] || 0); for (let i = 0; i < 9; i++) { w16(m.lo + i * 2, l.off[i] || 0); w8(m.wd + i, l.which[i]); w8(m.lx + i, l.pos[i] & 255); } }

    const t = o.banners.map(cleanText).filter(x => x), plane = t.length && o.visitors[0];
    if (t.length) { const A = t[0], B = t[1] || A, C = t[2] || B; [B, C, B, C, A].forEach((s, i) => { for (let k = 0; k < 20; k++) w8(m.txt + i * 20 + k, k < s.length ? s[k] === '!' ? 59 : s.charCodeAt(k) : 0); }); }          /* the fifth comes half of the time */

    const hud = HUDS[o.hud]; if (hud === undefined) throw Error('No such colour.');
    if (hud) {
      for (const [k, v] of Object.entries({ G1: 255, G2: 170, G3: 121, G4: 52, PAN: 8 })) w16(m.pal + m.colours[k] * 2, c565(ramp(hud.ramp, v)));
      w16(m.pal + m.colours.WHT * 2, c565(hud.white));
      for (let s = 0; s < 4; s++) for (const row of [9, 10, 11]) { const a = m.keys + s * 48 + row * 3, v = Math.max(u[a], u[a + 1], u[a + 2]); ramp(hud.ramp, v).forEach((c, k) => w8(a + k, c)); }          /* the ground and its grid, at four times of day. the red of an alert stays */
    }

    let night = 0, day = 0, sp = 0; VISITORS.forEach((v, i) => { if (o.visitors[i] && (i || plane)) { v.night.forEach(b => night |= 1 << b); v.day.forEach(b => day |= 1 << b); sp |= v.sp; } });
    w32(m.opt + 4, (r32(m.opt + 4) & night) >>> 0); w32(m.opt + 8, (r32(m.opt + 8) & day) >>> 0); w8(m.opt + 19, sp);
    if (!o.snow) w16(m.opt + 12, 0);
    if (!(o.back >= 0 && o.back <= 4)) throw Error('No such background.'); w8(m.opt + 18, o.back);

    if (o.sky !== 'real') { const v = o.sky === 'day' ? 2650 : 0; for (let i = 0; i < 10; i++) w16(m.sky + i * 2, v); w16(m.opt + 16, v); }
    if (o.sky === 'real' && (o.lat === null || o.lon === null)) throw Error('Pick your area first.');
    if (o.lat !== null && o.lon !== null) {
      if (!(Math.abs(o.lat) <= 90 && Math.abs(o.lon) <= 180)) throw Error('No such place.');
      /* the table is for the length of the day only: how far the place lies east or west goes into the minutes from UTC */
      w16(m.opt + 14, ((1440 + Math.round(4 * o.lon + .32)) % 1440 + 1440) % 1440); const R = Math.PI / 180;
      for (let k = 0; k < 38; k++) { const n = 1 + 10 * k, de = 23.45 * R * Math.sin(2 * Math.PI * (284 + n) / 365), la = o.lat * R, c = (Math.sin(-.833 * R) - Math.sin(la) * Math.sin(de)) / (Math.cos(la) * Math.cos(de)); w8(m.sunt + k * 2 + 1, Math.max(0, Math.min(255, Math.round(Math.acos(Math.max(-1, Math.min(1, c))) / R * 4) - 260))); }
    }
    return u;
  }
  return { HUDS, BACKS, VISITORS, AREAS, MIDDLE, NAME, TEXTS, LEAST, defaults, apply, layout, nameProblem, textProblem, visitorProblem, cleanName, cleanText, ramp };
})();
if (typeof module !== 'undefined') module.exports = R7Options;
