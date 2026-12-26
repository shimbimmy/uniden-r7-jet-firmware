/* the page: what is chosen, the preview, the file */
const $ = id => document.getElementById(id), O = R7Options; let stock = null, result = null, made = null, busy = 0, bench = null, view = 'night', timer = 0;
function say(el, text, kind) { el.textContent = text; el.className = 'msg' + (kind ? ' ' + kind : ''); }
function make(tag, props, ...kids) { const e = Object.assign(document.createElement(tag), props); e.append(...kids); return e; }

/* ---- the fields ---- */
const cap = t => t[0].toUpperCase() + t.slice(1), D = O.defaults();
function radios(box, name, list, first) { list.forEach(([v, text, color]) => { const i = make('input', { type: 'radio', name, value: v, checked: v === first }); $(box).append(make('label', {}, i, ...(color ? [make('span', { className: 'sw', style: 'background:' + color })] : []), text)); }); }
const picked = name => document.querySelector(`input[name=${name}]:checked`).value;
radios('ohud', 'hud', Object.entries(O.HUDS).map(([k, h]) => [k, k === 'amber' ? 'Amber' : cap(k), h ? `rgb(${h.ramp[7].slice(1)})` : 'rgb(60,255,130)']), 'green');
radios('oback', 'back', [['4', 'Surprise me'], ...O.BACKS.map((b, i) => [String(i), cap(b)])], '4');
radios('osky', 'sky', [['real', 'Real day and night'], ['day', 'Always day'], ['night', 'Always night']], 'real');
radios('osnow', 'snow', [['1', 'Snow, December to February'], ['0', 'No snow']], '1');
for (let i = 0; i < 3; i++) $('otexts').append(make('input', { type: 'text', maxLength: 19, value: D.banners[i], autocomplete: 'off', spellcheck: false, ariaLabel: 'Banner text ' + (i + 1) }));
for (const [title, test] of [['Day and night', v => v.night.length && v.day.length], ['By day', v => v.day.length && !v.night.length], ['By night', v => v.night.length && !v.day.length], ['Special days and hours', v => v.sp]]) {
  const g = make('div', { className: 'vis' }); O.VISITORS.forEach((v, i) => { if (test(v)) { const c = make('input', { type: 'checkbox', checked: true }); c.dataset.v = i; g.append(make('label', {}, c, v.name)); } }); $('ovis').append(make('h3', { textContent: title }), g);
}
$('oarea').append(make('option', { value: '', textContent: 'Pick the city nearest to you…' }));
O.AREAS.forEach(([n], i) => $('oarea').append(make('option', { value: i, textContent: n }))); $('oarea').append(make('option', { value: 'x', textContent: 'Somewhere else…' }));
$('oname').value = D.name;

function choice() {
  const a = $('oarea').value, lat = a === '' ? null : a === 'x' ? parseFloat($('olat').value) : O.AREAS[a][1], lon = a === '' ? null : a === 'x' ? parseFloat($('olon').value) : O.AREAS[a][2];
  const vis = O.VISITORS.map(() => true); document.querySelectorAll('#ovis input').forEach(c => vis[c.dataset.v] = c.checked);
  return { name: $('oname').value, banners: [...$('otexts').children].map(i => i.value), hud: picked('hud'), snow: picked('snow') === '1', visitors: vis, back: +picked('back'), sky: picked('sky'), lat, lon };
}
/* says what is wrong next to the field. true if all is well */
function valid(c) {
  const w = { wname: O.nameProblem(c.name, THEME.letters), wtext: c.banners.map(O.textProblem).find(x => x) || '', wvis: O.visitorProblem(c.visitors), wplace: c.sky !== 'real' ? '' : c.lat === null ? 'Pick your area. The file can’t be made without it.' : !(Math.abs(c.lat) <= 60 && Math.abs(c.lon) <= 180) ? 'Type a latitude from -60 to 60 and a longitude from -180 to 180. West is minus.' : '' };
  for (const k in w) $(k).textContent = w[k]; if (c.sky !== 'real') { c.lat = D.lat; c.lon = D.lon; } return !w.wname && !w.wtext && !w.wvis && (!w.wplace || c.lat === null && 'preview');
}
const number = () => { const n = parseInt($('onum').value, 10); return n >= 1 ? n + 1 : 0; };

/* ---- the file ---- */
function state() {
  const agree = $('agree').checked; $('go').disabled = !(result && agree);
  $('why').textContent = result && agree ? 'The file is ready. It was checked and is complete.' : !stock ? 'Choose Uniden’s file in step 2 first.' : !result && made ? 'Pick your area in step 3 first.' : !result ? 'One of your choices in step 3 needs another look.' : 'Tick the box in step 4 first.';
}
function rebuild(show) {
  result = made = null; say($('done'), ''); const c = choice(), ok = valid(c);
  /* without an area there is a preview, but no file to download */
  if (stock && ok) { try { made = R7Installer.build(stock, THEME, ok === 'preview' ? { ...c, ...O.MIDDLE } : c, number()); if (ok === true) result = made; if (show !== false) preview(); } catch (e) { say($('msg'), e instanceof R7Installer.Refused ? e.message : 'Something went wrong, so no file was made. ' + e.message, 'bad'); } }
  state();
}
async function take(file) {
  if (!file) return; const mine = ++busy; stock = result = made = null; $('pv').hidden = true; $('pvh').hidden = false; say($('done'), ''); state();
  $('dropt').textContent = file.name; $('dropn').textContent = 'Click or drop to choose another file'; say($('msg'), 'Checking the file…');
  try {
    if (file.size > 64e6) throw new R7Installer.Refused('This file is far too big to be R7 firmware.');
    const bytes = new Uint8Array(await file.arrayBuffer()); await new Promise(r => setTimeout(r, 30)); if (mine !== busy) return;
    R7Installer.build(bytes, THEME); stock = bytes; say($('msg'), 'This is Uniden’s own R7 firmware, version 1.53. Now pick your area and options below.', 'good'); rebuild();
  } catch (e) {
    if (mine !== busy) return;
    say($('msg'), e instanceof R7Installer.Refused ? e.message : e && e.name === 'NotReadableError' ? 'The browser couldn’t read this file. Copy it to your computer and try again.' : 'Something went wrong, so no file was made. ' + (e && e.message || ''), 'bad');
  }
  state();
}

/* ---- the preview: the finished file itself, running in an emulator ---- */
const VIEWS = { film: 'Start-up film', day: 'Day', night: 'Night', banner: 'Banner plane', alert: 'Ka alert' }, cx = $('cv').getContext('2d'), pic = cx.createImageData(176, 60);
for (const k in VIEWS) { const b = make('button', { type: 'button', className: 'mini', textContent: VIEWS[k], onclick: () => { view = k; preview(); } }); b.dataset.k = k; $('pvb').append(b); }
let pvrun = 0;
async function preview() {
  const run = ++pvrun, file = made; if (!file) return; $('pv').hidden = false; $('pvh').hidden = true;
  document.querySelectorAll('#pvb button').forEach(b => { b.setAttribute('aria-pressed', b.dataset.k === view); });
  try {
    if (!bench) bench = await R7.Bench.make(); if (run !== pvrun || file !== made) return; const b = bench; b.gen = null; b.err = null; b.load(R7.parse(file));
    const c = choice(), off = c.sky === 'real' && c.lon !== null ? Math.round(-c.lon / 15) : 7, day = view === 'day' || view === 'banner';
    Object.assign(b.s, { min: day ? 780 : 1290, y: 27, m: 1, d: 5, speed: 62, alt: 846, deg: 45, utc: off, alert: view === 'alert' ? { flag: 1, freq: 34712, level: 6, dir: 1 } : null });
    if (view === 'film') b.play('boot');
    else { const back = c.back < 4 ? c.back : 2; b.w8(0x20001f02, 128 | back << 4); b.w16(0x20001fca, c.sky === 'day' ? 2650 : c.sky === 'night' ? 0 : day ? 2650 : 4500); b.w8(0x20001f00, 1); b.w16(0x20001f04, 3600 + (view === 'banner' ? 90 : 340)); b.w8(0x20001f03, 0); b.w8(0x20001fc4, 64 | (view === 'banner' ? 13 : 0)); b.play('live'); if (view !== 'alert') b.step(view === 'banner' ? 1500 : 900); }
  } catch (e) { $('pv').hidden = true; bench = null; return; }
  let last = 0, from = bench.sim; const tick = now => {
    if (run !== pvrun) return; const dt = last ? Math.min(100, now - last) : 16; last = now; bench.step(dt, 40);
    if (bench.err) { $('pv').hidden = true; return; }
    for (let i = 0; i < 10560; i++) { const v = bench.shown[i]; pic.data[i * 4] = (v >> 11) * 255 / 31; pic.data[i * 4 + 1] = (v >> 5 & 63) * 255 / 63; pic.data[i * 4 + 2] = (v & 31) * 255 / 31; pic.data[i * 4 + 3] = 255; }
    cx.putImageData(pic, 0, 0); if (bench.sim - from > (view === 'film' ? 2720 : view === 'banner' ? 9000 : 60000)) { preview(); return; }
    requestAnimationFrame(tick);
  };
  requestAnimationFrame(tick);
}

/* ---- events ---- */
$('file').addEventListener('change', e => { take(e.target.files[0]); e.target.value = ''; });
for (const t of ['dragenter', 'dragover']) addEventListener(t, e => { e.preventDefault(); $('drop').classList.add('over'); });
for (const t of ['dragleave', 'drop']) addEventListener(t, e => { e.preventDefault(); $('drop').classList.remove('over'); });
addEventListener('drop', e => take(e.dataTransfer.files[0]));
$('opts').addEventListener('input', e => {
  $('ll').hidden = $('oarea').value !== 'x'; $('place').hidden = picked('sky') !== 'real'; clearTimeout(timer); result = made = null; state();
  if (e.target.id === 'oname') view = 'film'; else if (e.target.closest('#otexts')) view = 'banner'; else if (e.target.name === 'sky') view = e.target.value === 'night' ? 'night' : 'day'; else if (e.target.name && view !== 'day') view = 'night';
  const show = !!(e.target.name || e.target.type === 'text'); timer = setTimeout(() => rebuild(show), e.target.type === 'text' || e.target.type === 'number' ? 350 : 0);
});
$('reset').addEventListener('click', () => {
  $('oname').value = D.name; [...$('otexts').children].forEach((i, k) => i.value = D.banners[k]); for (const [n, v] of [['hud', 'green'], ['back', '4'], ['sky', 'real'], ['snow', '1']]) document.querySelector(`input[name=${n}][value="${v}"]`).checked = true;
  $('oarea').value = ''; $('ll').hidden = true; $('place').hidden = false; $('olat').value = $('olon').value = ''; document.querySelectorAll('#ovis input').forEach(c => c.checked = true); view = 'night'; rebuild();
});
$('agree').addEventListener('change', state);
$('go').addEventListener('click', () => {
  if (!result) return; const nr = Math.max(THEME.build, number()), name = `R7_SHIMRADAR_JET_${THEME.version}_build${nr}.bin`, a = make('a', { href: URL.createObjectURL(new Blob([result], { type: 'application/octet-stream' })), download: name });
  document.body.append(a); a.click(); a.remove(); setTimeout(() => URL.revokeObjectURL(a.href), 60000);
  say($('done'), `Saved as ${name} in your downloads. Go on with step 6.`, 'good');
});
state();
$('try').hidden = !/^http/.test(location.protocol);          /* the bench is next to this page on the web, not next to a copy on someone's disk */
