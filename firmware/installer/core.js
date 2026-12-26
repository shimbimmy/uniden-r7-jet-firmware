/* The installer's work: Uniden's own R7 update file in, the themed one out. No network, nothing stored.
   Written for this project from the layout of the update file; it uses no code from Uniden and none from a firmware toolkit. */
if (typeof require !== 'undefined' && typeof R7Options === 'undefined') globalThis.R7Options = require('./options.js');
const R7Installer = (() => {
  const UI = 24, UILEN = 195072, UIFOOT = UI + UILEN, GPS = 309802, GPSLEN = 40960, SND = 350771, SNDLEN = 2097140, DB = 2447930;
  const u32 = (b, o) => (b[o] | b[o + 1] << 8 | b[o + 2] << 16 | b[o + 3] << 24) >>> 0;
  const put16 = (b, o, v) => { b[o] = v; b[o + 1] = v >> 8; };
  const is = (b, o, s) => { for (let i = 0; i < s.length; i++) if (b[o + i] !== s.charCodeAt(i)) return false; return true; };

  /* the update file holds each group of four bytes as two-bit slices, with a number added to every byte */
  function decode(d, key) {
    const o = new Uint8Array(d.length);
    for (let i = 0; i < d.length; i += 4) for (let k = 0; k < 4; k++) { const s = k * 2; o[i + k] = ((d[i] >> s & 3) | (d[i + 1] >> s & 3) << 2 | (d[i + 2] >> s & 3) << 4 | (d[i + 3] >> s & 3) << 6) - key; }
    return o;
  }
  function encode(p, key) {
    const o = new Uint8Array(p.length);
    for (let i = 0; i < p.length; i += 4) for (let k = 0; k < 4; k++) { const v = p[i + k] + key & 255; for (let j = 0; j < 4; j++) o[i + j] |= (v >> j * 2 & 3) << k * 2; }
    return o;
  }

  const K = new Uint32Array(64), H0 = new Uint32Array(8);
  { let n = 0; for (let c = 2; n < 64; c++) { let prime = true; for (let q = 2; q * q <= c; q++) if (c % q === 0) prime = false; if (prime) { if (n < 8) H0[n] = (Math.sqrt(c) % 1) * 4294967296; K[n++] = (Math.cbrt(c) % 1) * 4294967296; } } }
  function sha256(d) {
    const n = d.length, m = new Uint8Array((n + 72 >> 6) << 6), h = H0.slice(), w = new Uint32Array(64); m.set(d); m[n] = 128;
    for (let i = 0, b = n * 8; i < 8; i++) { m[m.length - 1 - i] = b & 255; b = Math.floor(b / 256); }
    for (let p = 0; p < m.length; p += 64) {
      for (let i = 0; i < 16; i++) w[i] = m[p + i * 4] << 24 | m[p + i * 4 + 1] << 16 | m[p + i * 4 + 2] << 8 | m[p + i * 4 + 3];
      for (let i = 16; i < 64; i++) { const x = w[i - 15], y = w[i - 2]; w[i] = w[i - 16] + w[i - 7] + ((x >>> 7 | x << 25) ^ (x >>> 18 | x << 14) ^ x >>> 3) + ((y >>> 17 | y << 15) ^ (y >>> 19 | y << 13) ^ y >>> 10); }
      let [a, b, c, e, f, g, s, t] = h;
      for (let i = 0; i < 64; i++) {
        const t1 = t + ((f >>> 6 | f << 26) ^ (f >>> 11 | f << 21) ^ (f >>> 25 | f << 7)) + (f & g ^ ~f & s) + K[i] + w[i] | 0, t2 = ((a >>> 2 | a << 30) ^ (a >>> 13 | a << 19) ^ (a >>> 22 | a << 10)) + (a & b ^ a & c ^ b & c) | 0;
        t = s; s = g; g = f; f = e + t1 | 0; e = c; c = b; b = a; a = t1 + t2 | 0;
      }
      [a, b, c, e, f, g, s, t].forEach((v, i) => h[i] += v);
    }
    return [...h].map(v => v.toString(16).padStart(8, '0')).join('');
  }

  class Refused extends Error {}
  const no = t => { throw new Refused(t); };

  /* is this the untouched v1.53 file for the R7? any date of the US camera list will do */
  function check(b, T) {
    if (is(b, 0, 'PK')) no('This is a zip file. Unzip it first, then choose the .bin file inside.');
    if (is(b, 0, 'MZ')) no('This is a Windows program. Choose the firmware file, which ends in .bin.');
    if (is(b, UIFOOT + T.grow + 2, 'DRSWMAI')) no('This file already has the theme in it. Choose Uniden’s own file, straight from their site.');
    if (b.length < DB + 12 + T.back_size || !is(b, UIFOOT + 2, 'DRSWMAI')) no('This isn’t Uniden’s R7 firmware, version 1.53. It may be for another detector or another version, or the download may be incomplete.');
    const mv = b[UIFOOT] | b[UIFOOT + 1] << 8, model = mv >> 10, ver = mv & 1023;
    if (model !== 7) no('This firmware is for another Uniden detector. The theme only fits the R7.');
    if (ver > 153) no('This file is already modified. Choose Uniden’s own file, straight from their site.');
    if (ver !== 153) no(`This is version ${(ver / 100).toFixed(2)}. The theme only fits version 1.53.`);
    if (sha256(b.subarray(0, DB)) !== T.front_sha256) no('This looks like R7 version 1.53, but something in it was changed or damaged. Download it from Uniden again.');
    if (!is(b, DB, 'GPSD')) no('The camera list in this file isn’t where it should be. Download it from Uniden again.');
    const end = DB + 12 + u32(b, DB + 8) + 7;
    if (end + T.back_size !== b.length || !is(b, end - 7, 'DRSWGDB')) no('This file is incomplete or damaged. Download it from Uniden again.');
    if (!is(b, end - 11, 'LRDB')) no('This is the file for another country. Only the US version has been tested.');
    if (sha256(b.subarray(end)) !== T.back_sha256) no('This looks like R7 version 1.53, but something near its end was changed or damaged. Download it from Uniden again.');
    return { cameraList: end };
  }

  /* choice: what R7Options.apply takes, or nothing for the theme as it is. number: the build number to give it, never below the theme's own */
  function build(b, T, choice, number) {
    check(b, T);
    const stock = decode(b.subarray(UI, UI + UILEN), 182), ui = new Uint8Array(UILEN + T.grow), own = T.data || (T.data = Uint8Array.from(atob(T.bytes), c => c.charCodeAt(0)));
    if (sha256(stock) !== T.ui_stock_sha256) no('The screen program in this file isn’t the one the theme was made for.');
    ui.set(stock); let q = 0;
    for (let i = 0; i < T.where.length; i += 2) { ui.set(own.subarray(q, q + T.where[i + 1]), T.where[i]); q += T.where[i + 1]; }
    for (let i = 0; i < T.copy.length; i += 3) ui.set(stock.subarray(T.copy[i + 1], T.copy[i + 1] + T.copy[i + 2]), T.copy[i]);
    if (q !== own.length || sha256(ui) !== T.ui_sha256) throw Error('The themed screen program didn’t come out right, so no file was made.');
    const nr = Math.max(T.build, number || 0); if (!(nr <= 1000)) no('The build number can’t go above 1000.');
    if (choice) {
      const before = ui.slice(); R7Options.apply(ui, T.map, choice, T.letters); const M = T.map, may = [[M.opt, 20], [M.txt, 100], [M.ltr, 360], [M.lo, 18], [M.lx, 9], [M.wd, 9], [M.pal, 474], [M.keys, 240], [M.sunt, 76], [M.sky, 20]];
      for (let i = 0; i < ui.length; i++) if (ui[i] !== before[i] && !may.some(([a, n]) => i >= a && i < a + n)) throw Error('An option changed something it shouldn’t, so no file was made.');
    }
    put16(ui, 0x400, 7 << 10 | nr);
    const out = new Uint8Array(b.length + T.grow), g = T.grow;
    out.set(b.subarray(0, UI)); out.set(encode(ui, 182), UI); out.set(b.subarray(UIFOOT), UIFOOT + g);
    for (let i = 0; i < 4; i++) out[i] = T.head >>> i * 8;
    put16(out, UIFOOT + g, 7 << 10 | nr);
    /* the GPS and sound programs stay Uniden's, byte for byte. only their version numbers change, so Uniden's tool knows what to send */
    const gps = decode(b.subarray(GPS, GPS + GPSLEN), 183); gps[0x400] = T.gps_version; out.set(encode(gps, 183), GPS + g); put16(out, GPS + GPSLEN + g, 7 << 10 | T.gps_version);
    const foot = decode(b.subarray(SND + SNDLEN, SND + SNDLEN + 12), 225); foot[0] = T.sound_version; out.set(encode(foot, 225), SND + SNDLEN + g);
    return out;
  }
  return { build, check, sha256, decode, encode, Refused };
})();
if (typeof module !== 'undefined') module.exports = R7Installer;
