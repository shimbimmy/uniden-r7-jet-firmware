{
const $ = id => document.getElementById(id), cv = $('lcd').getContext('2d'), img = cv.createImageData(176, 60), px = new Uint32Array(img.data.buffer);
const lut = new Uint32Array(65536); for (let v = 0; v < 65536; v++) lut[v] = 255 << 24 | ((v & 31) * 255 / 31 | 0) << 16 | ((v >> 5 & 63) * 255 / 63 | 0) << 8 | ((v >> 11) * 255 / 31 | 0);
const DIRS = ['N', 'NE', 'E', 'SE', 'S', 'SW', 'W', 'NW'];
const TYPES = { off: ['Nothing'], x: ['X', { flag: 4, f: 10.525 }], k: ['K', { flag: 2, f: 24.150 }], ka: ['Ka', { flag: 1, f: 34.712 }], laser: ['Laser', { flag: 8 }], mrcd: ['MRCD', { flag: 0x40, f: 24.125, add: 5 }], rt3: ['Gatso RT3', { flag: 0x100, f: 24.110, fixed: 1 }], rt4: ['Gatso RT4', { flag: 0x80, f: 24.160, fixed: 1 }], pop: ['K POP', { flag: 0x10, f: 24.199 }], cam: ['Speed camera', { cam: 1 }], red: ['Red light camera', { cam: 2 }], over: ['Overspeed', { over: 1 }] };
const GUNS = { 1: 'LTI 20/20', 2: 'Stalker', 3: 'RIEGL', 4: 'Laser Ally', 5: 'Kustom', 6: 'Atlanta', 8: 'Laveg', 9: 'SL700', 10: 'SCS-102', 11: 'TraffiPat', 12: 'Truspeed S', 13: 'Stealth', 15: 'TruCam', 16: 'XLR', 17: 'Dragon_C', 18: 'Dragon_F', 20: 'POLISCAN' };
const MSGS = [['GPS Connected', 2], ['GPS Not Connected', 2], ['Auto Mute Memory', 2], ['Mute Memory', 2], ['Mute On', 2], ['Mute Off', 2], ['Low Battery', 2]];
const MORE = 'GPS On|GPS Off|Self Test On|Self Test Off|X Band On|X Band Off|K Band On|K Band Off|Ka Band On|Ka Band Off|Laser On|Laser Off|K Filter On|K Filter Off|Ka Filter On|Ka Filter Off|MRCD/T On|MRCD/T Off|K POP On|K POP Off|Laser Gun ID On|Laser Gun ID Off|All Threat On|All Threat Off|Speed Camera On|Speed Camera Off|Redlight Cam On|Redlight Cam Off|Highway|Advanced|Bright|Dimmer|Display: Speed|Display: Compass|Display:Altitude|Display: Voltage|Display: Off|Speed Unit: mph|Speed Unit: km/h|DST On|DST Off|Voice On|Voice Off|User Mark Log|User Mark Del|No Free Memory|Del Mute Memory?|Delete All User?|Factory Reset?|Reset Completed|Power Off'.split('|');
const now = new Date(), ui = { tab: 'startup', type: 'k', level: 4, dir: 1, freq: {}, gun: 1, dist: 300, mute: '', pack: 0, speed: 1 };
let b, cur = null, files = [], paused = false, lapse = false, pass = 0, last = 0, fpsT = 0, fpsF = 0, slow = 0, busy0 = 0, sim0 = 0;
try { Object.assign(ui, JSON.parse(localStorage.getItem('r7bench') || '{}')); } catch (e) {}
const keep = () => { try { localStorage.setItem('r7bench', JSON.stringify(ui)); } catch (e) {} };

/* ---- saved firmware files, kept in this browser only ---- */
let mem = null; const db = () => mem ||= new Promise((ok, no) => { try { const r = indexedDB.open('r7bench', 1); r.onupgradeneeded = () => r.result.createObjectStore('fw', { keyPath: 'name' }); r.onsuccess = () => ok(r.result); r.onerror = () => no(r.error); } catch (e) { no(e); } });
const tx = async (m, f) => { try { const d = await db(); return await new Promise((ok, no) => { const r = f(d.transaction('fw', m).objectStore('fw')); r.onsuccess = () => ok(r.result); r.onerror = () => no(r.error); }); } catch (e) { return null; } };

function say(t, s = '', err) { $('msg').hidden = !t; $('msgt').textContent = t || ''; $('msgs').textContent = s; $('msg').className = err ? 'err' : ''; }
function drawFiles() {
  $('files').replaceChildren(...files.map(f => { const a = document.createElement('button'); a.textContent = f.fw.ver === 153 ? 'Stock Uniden 1.53' : `${f.fw.kind.replace('Shimradar jet', 'SHIMRADAR JET')}, build ${f.fw.ver}`; a.title = f.name; a.setAttribute('aria-pressed', f === cur); a.onclick = () => use(f); return a; }));
  $('curf').hidden = !cur; if (cur) $('curn').textContent = cur.name; document.querySelector('#files [aria-pressed=true]')?.scrollIntoView({ block: 'nearest', inline: 'nearest' });
  $('hint').hidden = files.length > 0; $('add').textContent = files.length ? 'Load another' : 'Load firmware';
}
async function take(list) {
  let first = null, bad = '';
  for (const f of list) { try { const fw = R7.parse(new Uint8Array(await f.arrayBuffer())), it = { name: f.name, fw }; files = files.filter(o => o.name !== f.name); files.push(it); first ||= it; tx('readwrite', s => s.put({ name: f.name, ui: fw.ui, at: Date.now() })); } catch (e) { bad = `${f.name}: ${e.message}`; } }
  files.sort((a, c) => c.fw.ver - a.fw.ver); drawFiles(); if (first) use(files.find(f => [...list].some(l => l.name === f.name))); if (bad) { if (first) $('phase').textContent = bad; else say('Couldn’t load that file', bad, true); }
}
function drop(f) { files = files.filter(o => o !== f); tx('readwrite', s => s.delete(f.name)); if (cur === f) { cur = null; b.gen = null; if (files[0]) use(files[0]); else { say('Load a firmware file to start'); $('phase').textContent = 'No firmware loaded'; $('stat').textContent = ''; } } drawFiles(); }
function use(f) { cur = f; pass = 0; ui.file = f.name; keep(); b.load(f.fw); say(''); $('skipw').hidden = f.fw.ver < 171; $('v193').hidden = f.fw.ver < 193; $('exactw').hidden = f.fw.ver < 196 || f.fw.ver > 199; $('snow').hidden = f.fw.ver < 203; $('bgw').hidden = f.fw.ver < 225; $('scope').hidden = $('scopen').hidden = f.fw.ver < 205; drawVars(); for (const o of $('visit').querySelectorAll('option')) { const n = +o.value.split('|')[1], old = V224.includes(n) ? f.fw.ver < 224 : n > 20 && f.fw.ver < 195; o.hidden = o.disabled = old; } $('visit').value = ''; drawFiles(); go(ui.tab === 'startup' ? 'boot' : 'live'); if (ui.tab === 'alerts') alert_(); }
function go(kind, o) { if (!cur) return; say(''); if (kind !== 'live' && kind !== 'message' && kind !== 'volume') { b.s.alert = null; pass = 0; } b.play(kind, o); if (paused) setPause(false); sync(); }
const live = () => { if (cur && (b.kind === 'message' || b.kind === 'volume' || b.err || !b.gen)) go('live'); };

/* ---- alerts ---- */
function alert_() {
  const t = TYPES[ui.type][1], s = b.s; s.quiet = ui.mute === 'quiet' ? 1 : 0;
  if (!t) s.alert = null; else {
    const f = ui.freq[ui.type] || t.f; s.alert = { ...t, freq: f ? Math.round((f + (t.add || 0)) * 1000) : 0, level: ui.level, dir: +ui.dir, gun: +ui.gun, dist: ui.dist, mute: ui.mute === 'quiet' ? '' : ui.mute };
    const code = { x: 1, k: 2, ka: 3 }[ui.type]; if (code && ui.pack > 0) { const o = [[3, 6, 1], [2, 5, 3], [1, 3, 2]].filter(q => q[0] !== code).slice(0, ui.pack); s.alert.pack = [[code, ui.level, +ui.dir], ...o]; }
  } live(); sync(); keep();
}
function setLevel(v) { ui.level = v; alert_(); }

/* ---- controls ---- */
const on = (id, ev, f) => $(id).addEventListener(ev, f);
const btn = (host, list, on) => { $(host).replaceChildren(...list.map(([k, t, sub]) => { const e = document.createElement('button'); e.dataset.k = k; e.append(t); if (sub) { const s = document.createElement('small'); s.textContent = sub; e.append(s); } e.onclick = () => on(k); return e; })); };
const mark = (host, k) => { for (const e of $(host).children) e.setAttribute('aria-pressed', e.dataset.k === String(k)); };
const clock = m => `${(m / 60 | 0) % 12 || 12}:${String(m % 60).padStart(2, '0')} ${m < 720 ? 'AM' : 'PM'}`;
btn('tabs', [['startup', 'Startup'], ['scanning', 'Scanning'], ['alerts', 'Alerts'], ['messages', 'Messages']], k => { const was = ui.tab; ui.tab = k; keep(); if (k === 'alerts') { if (ui.type === 'off') ui.type = 'k'; cur && go('live'); alert_(); } else if (was === 'alerts') { b.s.alert = null; pass = 0; } if (k === 'scanning') live(); if (k === 'messages' && cur) go('message', { text: MSGS[0][0], page: 2 }); sync(); });
btn('starts', [['full', 'Full start', 'Boot, self-test, GPS search, connected'], ['boot', 'Boot animation', 'Then straight to scanning'], ['selftest', 'Self-test', 'X, K, Ka, laser'], ['live', 'Skip to scanning', 'No startup']], k => go(k, { cold: true }));
btn('gps', [['on', 'Connected'], ['search', 'Searching'], ['off', 'Off']], k => { b.s.gps = k; live(); sync(); });
btn('times', [['0', 'Midnight'], ['470', 'Sunrise'], ['735', 'Midday'], ['990', 'Sunset'], ['1030', 'Dusk'], ['now', 'Now']], k => { stopLapse(); if (k === 'now') { const d = new Date(); b.s.min = d.getHours() * 60 + d.getMinutes(); setDate(d); } else { const [r, st] = sun(); b.s.min = { 0: 0, 470: r + 5, 735: (r + st) / 2 | 0, 990: st - 5, 1030: st + 25 }[k]; } live(); sync(); });
btn('types', Object.entries(TYPES).map(([k, v]) => [k, v[0]]), k => { ui.type = k; pass = 0; if (TYPES[k][1]?.over && b.s.speed < 70) b.s.speed = 83; alert_(); });
btn('ticks', [1, 2, 3, 4, 5, 6, 7, 8].map(n => [n, String(n)]), k => { pass = 0; setLevel(+k); });
btn('msgsb', MSGS.map(m => [m[0], m[0]]), k => go('message', { text: k, page: 2 }));
$('other').append(new Option('Choose one', ''), ...MORE.map(t => new Option(t, t))); $('gun').append(...Object.entries(GUNS).map(([k, t]) => new Option(t, k)));
/* day visitors, night visitors. 'both' ones take the clock as it is */
const VIS = { Day: [[9, 'Geese'], [12, 'Falcon or eagle'], [10, 'Hot air balloon'], [11, 'Jet formation'], [17, 'Rainbow'], [15, 'Solar eclipse'], [19, 'Bigfoot']], Night: [[7, 'UFO and the cow'], [1, 'Shooting star'], [5, 'Fireball'], [17, 'Meteor shower'], [2, 'Northern lights'], [14, 'Comet'], [12, 'Bats', 0], [12, 'Space station', 2], [4, 'Thunderstorm'], [15, 'Lunar eclipse'], [19, 'Dragon'], [20, 'Fireworks']], 'Day or night': [[13, 'Banner plane'], [6, 'Wingman'], [8, 'Helicopter'], [3, 'Airliner'], [16, 'Rocket launch']] };
VIS.Day.splice(5, 0, [14, 'Dogfight']);
VIS.Night.push([24, 'Freight train'], [21, 'Wolf (real full moon)'], [22, 'Ghosts (3 to 4 AM)'], [23, 'UFO brings the cow back']); /* v224: five new ones. 128 and up: another visitor on the other side of the day */
const V224 = [138, 129, 148, 29, 30]; VIS.Day.push([129, 'Sandstorm'], [148, 'Stampede']); VIS.Night.push([138, 'Black hole']); VIS['Day or night'].push([29, 'Shark fin'], [30, 'Street race']);
VIS['Day or night'].push([25, 'B-2 stealth bomber'], [26, 'Police chase'], [18, 'Sandworm'], [27, 'Formula car'], [28, 'Tornado']);
$('visit').append(new Option('Choose one', ''), ...Object.entries(VIS).map(([g, l]) => { const o = document.createElement('optgroup'); o.label = g; o.append(...l.map(([k, t, x]) => new Option(t, `${g[0] === 'D' && g.length > 3 ? 'b' : g[0]}|${k}|${x ?? 1}`))); return o; }));
let want = null, move = null;
/* v202: visitors come in several versions, chosen by one byte (0x20001f03). names here follow v_* and newer() in theme/shark.c; bit 0 is the direction for those in SIDES */
const HUE = ['Orange', 'Red', 'Cyan', 'Gold', 'Light blue', 'Tan', 'Green'], SIDES = [3, 8, 9, 18, 19, 24];
const VARS = { 3: HUE.map((c, i) => [`${c} livery`, 48 | i << 1]), 8: [['Gunship', 48], ['Apache', 50]], 6: [['Original', 3], ['Ka jet', 0], ['K jet', 1], ['X jet', 2]], 2: [['Green', 0], ['Blue', 2]],
  10: HUE.map((c, i) => [`${c}, ${i & 1 ? 'large' : 'small'}`, i | (i + 2) % 4 << 3 | (i & 1) << 6]), 23: [['Green', 0], ['Red', 1], ['Blue', 2], ['Orange', 3]], 27: [['Red', 0], ['Cyan', 2], ['Gold', 4], ['Blue', 6]],
  24: [['Freight 1', 0], ['Freight 2', 24], ['Freight 3', 42], ['Freight 4', 74], ...['Red', 'Cyan', 'Gold', 'Light blue'].map((c, i) => [`Passenger, ${c.toLowerCase()}`, 4 | i << 4])],
  26: [...HUE.map((c, i) => [`${c} car`, i << 1]), ...HUE.map((c, i) => [`${c} pickup`, 16 | i << 1])],
  '19N': ['Bronze', 'Red', 'Ice', 'Green'].flatMap((c, i) => [[`${c}, winged`, i << 1], [`${c}, wingless`, 8 | i << 1]]), '12D': [['Hawk', 0], ['Bald eagle', 2]] };
/* v210: wingman does one of two tricks (bit 2), three formations, five banner texts (0x20001f02: low two bits the text) */
const JETS = ['Ka jet', 'K jet', 'X jet', 'Shimradar jet'], V210 = { 6: JETS.flatMap((c, i) => [[`${c}, bank`, i], [`${c}, roll`, 4 | i]]), 11: [['Peel off', 0], ['Head-on cross', 1], ['Fan out', 2]], '12D': [['Falcon', 0], ['Bald eagle', 2]],
  13: [0, 1, 2, 3, 4].map(i => [`Text ${i + 1}`, i]) };
Object.assign(VARS, { 138: [['Orange', 0], ['Blue', 1]], 30: ['Pair 1', 'Pair 2', 'Pair 3'].flatMap((c, i) => [[`${c}, flick`, i << 1], [`${c}, donut`, 1 | i << 1]]) });
let vis = null, snow = 0, path = [], bg = null;
const BGS = [['0', 'Mountains'], ['1', 'City'], ['2', 'Neon city'], ['3', 'Volcano']];
/* v225: what stands on the horizon. 0x20001f02: bit 7 the extra flash is good, 4-5 which one, 6 which half of its loop; the landmark stands in the first half */
btn('bgs', BGS, k => { live(); bg = { k: +k }; }); on('mark', 'click', () => { live(); bg = { mark: 1 }; });
const varsOf = v => (cur && cur.fw.ver >= 210 && (V210[v.k] || V210[v.k + v.w])) || VARS[v.k] || VARS[v.k + v.w] || null;
function show() { const v = vis, [r, st] = sun(), day = b.s.min > r && b.s.min < st; if (v.w === 'D' && !day) b.s.min = 750; if (v.w === 'N' && (b.s.min > r - 60 && b.s.min < st + 45)) b.s.min = 1290; stopLapse(); if (b.s.gps !== 'on') b.s.gps = 'on'; live(); want = { w: v.w, k: v.k, x: v.x }; drawVars(); sync(); }
function drawVars() { const l = vis && varsOf(vis), d = vis && SIDES.includes(vis.k), ok = vis && cur && cur.fw.ver >= 202; $('which').hidden = !ok || !(l || d); if ($('which').hidden) return;
  $('whichn').textContent = vis.n; const mk = (t, f, p) => { const a = document.createElement('button'); a.textContent = t; if (p !== undefined) a.setAttribute('aria-pressed', p); a.onclick = f; return a; }, m = d ? ~1 : ~0;
  $('vars').replaceChildren(...(l || []).map(([t, x]) => mk(t, () => { vis.x = x | (d ? vis.x & 1 : 0); show(); }, (vis.x & m) === x)));
  $('vdir').replaceChildren(...(d ? [mk('From the left', () => { vis.x |= 1; show(); }, !!(vis.x & 1)), mk('From the right', () => { vis.x &= ~1; show(); }, !(vis.x & 1))] : []), mk('Play again', show)); }
on('visit', 'change', e => { const o = e.target.selectedOptions[0]; if (!e.target.value || !cur) return; const [w, k, x] = e.target.value.split('|'); e.target.value = ''; vis = { w, k: +k, x: +x, n: o.textContent }; const l = varsOf(vis); if (l && cur.fw.ver >= 202) vis.x = l[0][1] | (SIDES.includes(+k) ? 1 : 0); show(); });
btn('moves', [['l', 'Turn left'], ['r', 'Turn right'], ['up', 'Drive uphill'], ['dn', 'Drive downhill'], ['edge', 'Straight road, shaky compass']], k => { live(); if (b.s.speed < 10) b.s.speed = 45; move = { k, t: 0, n: 0 }; sync(); });
/* the background picked in the installer (tag OPT1, byte 18: 0 to 3, or 4 for a surprise) */
const fixedBg = u => { for (let i = 0; i < u.length - 20; i += 4) if (u[i] === 79 && u[i + 1] === 80 && u[i + 2] === 84 && u[i + 3] === 49) return u[i + 18] < 4 ? u[i + 18] : Math.random() * 4 | 0; return Math.random() * 4 | 0; };
function drive(got) {
  if (cur.fw.ver >= 225 && $('phase').textContent === 'Running') { let v = b.r8(0x20001f02); if (!(v & 128)) v |= 128 | fixedBg(cur.fw.ui) << 4; if (bg && 'k' in bg) v = v & 0xcf | bg.k << 4; if (bg && bg.mark) { v &= ~64; b.w16(0x20001f06, (0 - b.r8(0x20001eff) & 511) << 7 & 65535); } bg = null; if (v !== b.r8(0x20001f02)) b.w8(0x20001f02, v); mark('bgs', v >> 4 & 3); }
  if (snow && b.r8(0x20000572) && (b.r8(0x20000572) < 3 || b.r8(0x20000572) > 11)) { b.w16(0x20001f04, cur.fw.ver < 206 ? 7920 : 12700); snow = 0; }
  if (want) { const p = b.r8(0x20001fca) | b.r8(0x20001fcb) << 8, nt = p < 1000 || p > 3950; if (want.w === 'b' || (want.w === 'N') === nt) { b.w8(0x20001f03, want.x); if (want.k === 13 && cur.fw.ver >= 210) b.w8(0x20001f02, b.r8(0x20001f02) & 0xf0 | want.x); b.w8(0x20001fc4, 64 | want.k); b.w16(0x20001f04, 3600); want = null; } }
  if (move) { move.t += got; const turn = move.k === 'l' ? -1 : move.k === 'r' ? 1 : 0;
    if (turn) { const f = Math.min(1, move.t / 5000), a = move.a ??= b.s.deg; b.s.deg = (a + turn * 90 * f + 360) % 360; if (f === 1) move = null; sync(); return; }
    if (move.k === 'edge') { if (move.t > move.n * 1000) { if (!move.n && cur.fw.ver >= 196) b.w16(0x20001efe, 4096); move.n++; b.s.deg = 22.5 + Math.random() * 4 - 2; if (move.n > 40) move = null; sync(); } }        /* dead straight, but right on the line between N and NE */
    else { if (move.t > move.n * 500) { move.n++; b.s.alt = Math.max(0, Math.min(9000, b.s.alt + (move.k === 'up' ? 1 : -1) * (b.s.mph ? 3 : 1))); if (move.n > 28) move = null; sync(); } } }
}
/* the same sunrise table idea as the firmware, standard time. only used to place the buttons */
function sun() { const n = (Date.UTC(2000 + b.s.y, b.s.m - 1, b.s.d) - Date.UTC(2000 + b.s.y, 0, 0)) / 864e5, B = 2 * Math.PI * (n - 81) / 365, q = 9.87 * Math.sin(2 * B) - 7.53 * Math.cos(B) - 1.5 * Math.sin(B), D = Math.PI / 180, de = 23.45 * D * Math.sin(2 * Math.PI * (284 + n) / 365), la = 40 * D, h = Math.acos((Math.sin(-.833 * D) - Math.sin(la) * Math.sin(de)) / (Math.cos(la) * Math.cos(de))) / D * 4, no = 720 - q; return [Math.round(no - h), Math.round(no + h)]; }
function setDate(d) { b.s.y = d.getFullYear() - 2000; b.s.m = d.getMonth() + 1; b.s.d = d.getDate(); }
function stopLapse() { lapse = false; }
on('min', 'input', e => { stopLapse(); b.s.min = +e.target.value; live(); sync(); });
on('date', 'change', e => { const [y, m, d] = e.target.value.split('-').map(Number); if (y > 2024 && y < 2050) { b.s.y = y - 2000; b.s.m = m; b.s.d = d; } sync(); });
/* snow falls December to February. v203 to v205: the first 1800 of every 7200 scenery ticks. v206: 1200 of every 12000, from 400 on */
on('snow', 'click', () => { if (!cur) return; if (b.s.m > 2 && b.s.m < 12) { b.s.m = 1; b.s.d = 15; } live(); want = null; snow = 1; sync(); });
on('lapse', 'click', () => { lapse = !lapse; live(); sync(); });
on('exact', 'change', e => { b.s.exact = e.target.value === '360'; live(); }); on('spd', 'input', e => { b.s.speed = +e.target.value; live(); sync(); }); on('head', 'input', e => { move = null; b.s.deg = +e.target.value; live(); sync(); }); on('alt', 'input', e => { b.s.alt = +e.target.value; live(); sync(); });
on('road', 'change', e => { b.s.road = e.target.value; cur && go('live'); }); on('disp', 'change', e => { b.s.disp = +e.target.value; cur && go('live'); }); on('mph', 'change', e => { b.s.mph = +e.target.value; cur && go('live'); });
on('skip', 'click', () => { live(); if (cur) b.skip(); });
on('lvl', 'input', e => { pass = 0; setLevel(+e.target.value); }); on('pass', 'click', () => start([1, 2, 3, 4, 5, 6, 7, 8, 8, 8, 6, 5, 4, 3, 2, 1].map(l => [l, +ui.dir, 550])));
/* v205: slow enough to see the sweep speed up and the dot flare. level, direction, milliseconds */
on('scope', 'click', () => start([[1, 1, 6000], [2, 1, 2500], [3, 1, 2500], [4, 1, 3000], [5, 1, 2500], [6, 1, 2500], [7, 1, 2500], [8, 1, 4000], [8, 3, 4000], [7, 2, 3000], [5, 2, 3000], [3, 2, 3000], [1, 2, 5000]]));
function start(p) { if (!cur || !TYPES[ui.type][1]?.f) return; path = p; pass = 1; ui.dir = p[0][1]; setLevel(p[0][0]); }
on('dir', 'change', e => { ui.dir = e.target.value; alert_(); }); on('gun', 'change', e => { ui.gun = e.target.value; alert_(); }); on('mute', 'change', e => { ui.mute = e.target.value; alert_(); }); on('pack', 'change', e => { ui.pack = +e.target.value; alert_(); });
on('freq', 'change', e => { const v = +e.target.value, r = { x: [10.4, 10.7], ka: [33.3, 36.1] }[ui.type] || [23.8, 24.3]; if (v >= r[0] && v <= r[1]) ui.freq[ui.type] = v; alert_(); }); on('dist', 'input', e => { ui.dist = +e.target.value; alert_(); });
on('other', 'change', e => { if (e.target.value) go('message', { text: e.target.value, page: 1 }); }); on('vol', 'input', e => go('volume', { level: +e.target.value }));
on('rm', 'click', () => cur && drop(cur)); on('add', 'click', () => $('pick').click()); on('pick', 'change', e => { const l = [...e.target.files]; e.target.value = ''; if (l.length) take(l); });
addEventListener('dragover', e => e.preventDefault()); addEventListener('drop', e => { e.preventDefault(); if (e.dataTransfer.files.length) take([...e.dataTransfer.files]); });
function setPause(v) { paused = v; $('pause').textContent = v ? 'Play' : 'Pause'; $('pause').setAttribute('aria-pressed', v); }
on('pause', 'click', () => setPause(!paused)); on('stepb', 'click', () => { setPause(true); if (cur) { b.nextFrame(); paint(); } });
on('speed', 'click', () => { const S = [1, .5, .25, .1, 4]; ui.speed = S[(S.indexOf(ui.speed) + 1) % S.length]; keep(); sync(); });

function sync() {
  const s = b.s, t = TYPES[ui.type][1] || {}; mark('tabs', ui.tab); for (const k of ['startup', 'scanning', 'alerts', 'messages']) $('p-' + k).hidden = k !== ui.tab;
  mark('gps', s.gps); mark('types', ui.type); mark('ticks', ui.level); mark('starts', b.kind === 'live' ? '' : b.kind);
  $('min').value = s.min; $('tout').textContent = clock(s.min); $('date').value = `${2000 + s.y}-${String(s.m).padStart(2, 0)}-${String(s.d).padStart(2, 0)}`; $('lapse').setAttribute('aria-pressed', lapse); $('lapse').textContent = lapse ? 'Stop' : 'Play a whole day';
  $('spd').value = s.speed; $('sout').textContent = s.speed + (s.mph ? ' mph' : ' km/h'); { const d = Math.round(s.deg ?? s.heading * 45) % 360; $('head').value = d; $('hout').textContent = `${d}° ${DIRS[Math.floor((d * 2 + 45) / 90) & 7]}`; } $('exact').value = s.exact === false ? '8' : '360'; $('alt').value = s.alt; $('aout').textContent = s.alt + (s.mph ? ' ft' : ' m'); $('road').value = s.road; $('disp').value = s.disp; $('mph').value = s.mph;
  const band = !!t.f; $('lvlw').hidden = !band; $('lvl').value = ui.level; $('lout').textContent = `${ui.level} of 8`; $('opts').hidden = !TYPES[ui.type][1]; $('o-dir').hidden = !band; $('o-freq').hidden = !band || t.fixed; $('o-gun').hidden = t.flag !== 8; $('o-dist').hidden = !t.cam; $('o-mute').hidden = !band && t.flag !== 8; $('o-pack').hidden = !['x', 'k', 'ka'].includes(ui.type); $('overn').hidden = !t.over;
  $('dir').value = ui.dir; $('gun').value = ui.gun; $('mute').value = ui.mute; $('pack').value = ui.pack; if (document.activeElement !== $('freq')) $('freq').value = (ui.freq[ui.type] || t.f || 0).toFixed(3); $('dist').value = ui.dist; $('dout').textContent = ui.dist; $('vout').textContent = $('vol').value; $('speed').textContent = ui.speed + '×';
}
function paint() { const f = b.shown; for (let i = 0; i < 10560; i++) px[i] = lut[f[i]]; cv.putImageData(img, 0, 0); }
function loop(t) {
  requestAnimationFrame(loop); const dt = Math.min(60, t - last || 16); last = t; if (!cur || paused || !b.gen) return;
  const want = dt * ui.speed, got = b.step(want, 24); slow = slow * .95 + (got < want * .8 ? .05 : 0);
  drive(got);
  if (lapse) { b.acl = (b.acl || 0) + got; while (b.acl > 65) { b.acl -= 65; b.s.min = (b.s.min + 3) % 1440; } $('min').value = b.s.min; $('tout').textContent = clock(b.s.min); }
  if (pass) { pass += got; let t = pass; const q = path.find(p => (t -= p[2]) < 0); if (!q) { pass = 0; b.s.alert = null; ui.type = 'off'; sync(); } else if (q[0] !== ui.level || q[1] !== +ui.dir) { ui.dir = q[1]; setLevel(q[0]); } }
  paint();
  if (b.err) { say('The firmware crashed', `It ${b.err.why} at 0x${b.err.pc.toString(16)}. On a real R7 this could freeze or restart it.`, true); $('phase').textContent = 'Crashed'; return; }
  if (t - fpsT > 700) { const ds = b.sim - sim0, df = b.frames - fpsF; if (ds > 0 && ds < 1e5) $('stat').textContent = (df > 0 ? `${Math.round(df / ds * 1000)} frames a second, ${Math.min(100, Math.round((b.busy - busy0) / ds * 100))}% chip load` : 'Still picture') + (slow > .5 ? '. This device is running it slower than real time' : ''); fpsT = t; fpsF = b.frames; busy0 = b.busy; sim0 = b.sim; }
}
(async () => {
  try { b = await R7.Bench.make(); } catch (e) { say('The emulator couldn’t start', 'This browser blocked it. Try the page in Safari or Chrome. ' + e.message, true); return; }
  setDate(now); b.s.min = now.getHours() * 60 + now.getMinutes(); b.onphase = p => { $('phase').textContent = p; }; b.changed = sync; window.bench = b;
  sync(); drawFiles(); say('Load a firmware file to start');
  const saved = await tx('readonly', s => s.getAll()); for (const r of saved || []) { const ver = (r.ui[0x400] | r.ui[0x401] << 8) & 1023; files.push({ name: r.name, fw: { ui: r.ui, ver, kind: ver === 153 ? 'Stock Uniden' : ver >= 190 ? 'Shimradar jet' : ver >= 160 ? 'Shimradar shark' : 'Custom' } }); }
  files.sort((a, c) => c.fw.ver - a.fw.ver); drawFiles(); const f = files.find(o => o.name === ui.file) || files[0]; if (f && !cur) use(f); requestAnimationFrame(loop);
})();
}
