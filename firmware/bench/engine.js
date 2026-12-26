/* R7 test bench engine. Runs the detector's own display firmware on an emulated Cortex-M4 (cpu.js holds the compiled core)
   and feeds it the same memory values the radar and GPS boards would send. No firmware is included here. */
const R7 = (() => {
  const RAM = 0x20000000, CFG = RAM + 0x8ec, GPS = RAM + 0x5be, RET = 0xFFFFFFF0;
  const IPMS = 33500;                                   /* 50.19 MHz at about 1.5 clocks an instruction, counted by tools/cycles.py */
  const DELAY = 0xf570, MUTES = [0x1fa48, 0x1fa68, 0x1faf4, 0x1fae8, 0x1b280, 0xe750, 0xd31c, 0x1b67c];   /* waits, the sound chip (no speaker here) and the radar chip (its answer, its settings) */
  const FAULT = { 1: 'read or wrote memory that does not exist', 2: 'tried to write to its own code', 3: 'hit an unknown instruction', 4: 'hit an unknown instruction', 5: 'jumped to a bad address', 6: 'jumped outside the program', 7: 'hit a trap' };

  /* ---- firmware file ---- */
  function unscramble(d, key) {
    const o = new Uint8Array(d.length & ~3);
    for (let i = 0; i < o.length; i += 4) for (let k = 0; k < 4; k++) {
      const s = k * 2; o[i + k] = ((d[i] >> s & 3) | (d[i + 1] >> s & 3) << 2 | (d[i + 2] >> s & 3) << 4 | (d[i + 3] >> s & 3) << 6) - key;
    }
    return o;
  }
  const u32 = (b, o) => (b[o] | b[o + 1] << 8 | b[o + 2] << 16 | b[o + 3] << 24) >>> 0;
  function parse(bytes) {
    if (bytes.length < 0x2fa21) throw Error('This file is too small to be R7 firmware.');
    const ui = unscramble(bytes.subarray(0x18, 0x18 + Math.ceil((bytes[0] | bytes[1] << 8 | bytes[2] << 16) / 512) * 512), 182);
    if (u32(ui, 0) !== 0x20001ef8 || u32(ui, 4) !== 0x2ad) throw Error('This doesn’t look like a Uniden R7 firmware file.');
    const w = ui[0x400] | ui[0x401] << 8, ver = w & 1023;
    /* pieces of stock code that every 153.150.127 build keeps in the same place */
    const ok = ui[0x700c] === 0x10 && ui[0x700d] === 0xb5 && ui[0xf570] === 0x10 && ui[0xf571] === 0xb5 && ui[0xf572] === 0x04 && ui[0xf573] === 0x46 && ui[0x504c] === 0x70 && ui[0x504d] === 0xb5;
    if (!ok) throw Error('This is R7 firmware, but not based on version 153.150.127, so the bench can’t drive it.');
    return { ui, ver, custom: ver !== 153, kind: ver === 153 ? 'Stock Uniden' : ver >= 190 ? 'Shimradar jet' : ver >= 160 ? 'Shimradar shark' : 'Custom' };
  }

  class Bench {
    constructor(ex) {
      this.e = ex; this.shown = new Uint16Array(10560); this.sim = 0; this.err = null; this.frames = 0; this.busy = 0;
      this.s = { gps: 'on', min: 742, y: 26, m: 12, d: 22, speed: 67, heading: 1, alt: 846, volt: 141, road: 'hwy', disp: 4, mph: 1, quiet: 0, alert: null };
      this.onphase = () => {};
    }
    static async make() { const b = Uint8Array.from(atob(R7CPU), c => c.charCodeAt(0)); const { instance } = await WebAssembly.instantiate(b, {}); return new Bench(instance.exports); }
    get mem() { if (!this._m || this._m.buffer !== this.e.memory.buffer) this._m = new Uint8Array(this.e.memory.buffer); return this._m; }
    get fb() { return new Uint16Array(this.e.memory.buffer, this.e.p_fb(), 10560); }
    get R() { return new Uint32Array(this.e.memory.buffer, this.e.p_reg(), 16); }
    w8(a, ...v) { this.mem.set(v, this.e.p_ram() + a - RAM); }
    w16(a, v) { this.w8(a, v & 255, v >> 8 & 255); }
    w32(a, v) { this.w8(a, v & 255, v >> 8 & 255, v >> 16 & 255, v >>> 24); }
    r8(a) { return this.mem[this.e.p_ram() + a - RAM]; }

    /* one call into the firmware, as a generator: yields simulated milliseconds as they pass */
    *call(f, ...a) {
      const R = this.R; a.forEach((v, i) => R[i] = v); R[13] = 0x20001ef0; R[14] = RET + 1; R[15] = f; this.busycall = 1;          /* busycall: a call is under way. never leave one half done: the next would start in the middle of an IT block and skip its first instructions */
      for (;;) {
        const x = this.e.run(IPMS, 0), n = this.e.g_n(), r = this.R;
        if (n) { this.acc = (this.acc || 0) + n; const ms = this.acc / IPMS | 0; if (ms) { this.acc -= ms * IPMS; this.tickms(ms); } this.busy += n / IPMS; yield n / IPMS; }
        if (x === 1) { this.busycall = 0; return; }
        if (x === 2) { if (r[15] === DELAY) { this.snap(); yield r[0]; this.tickms(0, r[0]); } else r[0] = 0; r[15] = r[14] & ~1; }
        if (x === 3) { this.err = { pc: this.e.g_faultpc(), why: FAULT[this.e.g_fault()] || 'stopped' }; yield Infinity; }
      }
    }
    tickms(ms, set) { const p = 0x20000516, v = set !== undefined ? set : (this.r8(p) | this.r8(p + 1) << 8) + ms; this.w16(p, v & 65535); }
    snap() { this.shown.set(this.fb); const n = this.e.g_npx(); if (n !== this.px) { this.px = n; this.frames++; } }
    run(gen) { for (const _ of gen) if (_ === Infinity) break; }        /* straight through, no pacing */

    load(fw) { this.fw = fw; this.power(); }
    power() { this.busycall = 0;                                                          /* cold start */
      const e = this.e, ui = this.fw.ui; e.reset(); this.err = null; this.px = 0; this.acc = 0;
      const F = e.p_flash(); this.mem.fill(0, F, F + 0x40000); this.mem.set(ui, F);
      for (const a of [DELAY, ...MUTES]) e.hook(a);
      const P = e.p_per(); for (let i = 0; i < 64; i++) this.mem[P + 0x4800 + i * 4] = 1; [0x09, 0x42, 4, 0].forEach((v, i) => this.mem[P + i] = v);          /* the chip's number: NUC442VG8AE, 64 KB */
      for (let k = 0; k < 2; k++) { const o = 0x2f78c + 16 * k; this.run(this.call(u32(ui, o + 12) & ~1, u32(ui, o), u32(ui, o + 4), u32(ui, o + 8))); }
      this.w8(CFG + 0xb7, 6); this.w32(RAM + 0x1a4, RAM + 0xaac); this.w32(RAM + 0xaac, 0); this.w32(RAM + 0xab0, 0xffff); this.w8(RAM + 0xab4, 16, 0); this.w16(RAM + 0xab6, 175); this.w16(RAM + 0xab8, 59); this.w16(RAM + 0xaba, 0);
      this.run(this.call(0x9980, 6));
      this.w8(CFG + 0xd1, 1); this.w8(CFG + 0xea, 1); this.w8(CFG + 3, 1, 1, 1);          /* cameras on, voice on: the self-test waits for each spoken band, as in the car */
      this.w8(CFG + 0xc8, 0); this.w8(RAM + 0x36d, 1, 0, 0); this.w8(RAM + 0x3c4, 1); this.w8(RAM + 0x349, 1); this.w8(RAM + 0x3b0, 5); this.w8(GPS + 9, 0x7f);
      for (let a = 0x1f00; a < 0x2000; a++) this.w8(RAM + a, 0); if (this.fw.ver >= 208) this.w8(RAM + 0x1f01, 22);          /* a start without the boot film: what boot_anim sets there, or v208 to v228 draw no cars */
      this.sim = 0; this.gt = undefined; this.feed(); this.gt = undefined; this.gen = null;
    }
    /* what the GPS board, the radar board and the settings would be saying right now */
    feed() {
      const s = this.s, a = s.alert, fix = s.gps === 'on' ? 1 : 0, h = s.min / 60 | 0, mi = s.min % 60;
      this.w8(CFG + 1, s.gps === 'off' ? 0 : 1); this.w8(CFG + 0xc9, s.road === 'adv' ? 0 : 1); this.w8(RAM + 0x3c4, s.road === 'city' ? 0 : 1); this.w8(CFG + 0xd4, s.disp); this.w8(CFG + 0xd7, s.quiet); this.w8(CFG + 0xc0, s.mph);
      const md = [1, s.mph ? 2 : 3, 4, 5, s.mph ? 6 : 7, 8][s.disp]; this.w8(RAM + 0x1e0, md); this.w8(RAM + 0x1c4, md, 0, 1); this.w8(RAM + 0x22, s.volt); this.w8(RAM + 0x1d4, 1);
      if (s.deg === undefined) s.deg = s.heading * 45; if (!(this.sim - this.gt < 1000)) { this.gt = this.sim; this.gd = ((Math.round(s.deg) % 360) + 360) % 360; }       /* a new fix once a second */
      if (this.fw.ver >= 196 && this.fw.ver < 200) this.w16(0x20000ef8, s.exact === false ? 0xffff : this.gd); s.heading = Math.floor((this.gd * 2 + 45) / 90) & 7;
      this.w8(GPS, fix, h, mi, s.heading, s.speed, 0, s.alt & 255, s.alt >> 8, 0);
      const t = new Date(Date.UTC(2000 + s.y, s.m - 1, s.d, h + (s.utc === undefined ? 6 : s.utc), mi)); this.w8(RAM + 0x570, fix, t.getUTCFullYear() - 2000, t.getUTCMonth() + 1, t.getUTCDate(), t.getUTCHours(), t.getUTCMinutes());
      this.w8(RAM + 0x4d, 0); this.w8(RAM + 0x50, 0);
      const r = a && a.flag !== undefined ? a : null;
      this.w16(RAM + 0x30, r ? r.flag : 0); this.w16(RAM + 0x38, r ? r.freq || 0 : 0); this.w8(RAM + 0x3c, r ? r.level || 0 : 0); this.w8(RAM + 0x3e, r ? r.dir || 0 : 0); this.w8(RAM + 0x36, r ? r.gun || 0 : 0);
      this.w8(GPS + 9, a && a.cam ? a.cam : 0x7f); this.w16(GPS + 12, a && a.cam ? a.dist : 0);
      const m = a && a.mute || ''; this.w8(RAM + 0x36d, m === 'plain' ? 0 : 1, m === 'auto' || m === 'memory' ? 1 : 0, m === 'memory' ? 1 : 0);
      for (let i = 0; i < 3; i++) { const q = r && r.pack && r.pack[i]; this.w8(RAM + 0x88c + i * 8, ...(q || [0, 0, 0]), 0, 0, 0, 0, 0); }
    }
    /* the detector's main loop: look at the radar board ten times a second, redraw on the display timer */
    *live() {
      const tick = this.fw.ui[0xee0] || 80; let na = this.sim, nt = this.sim, k = 0, over = 0, left = '';
      this.w8(RAM + 0x349, 2); this.w8(RAM + 0x1ab, 1);
      { const a = this.s.alert; this.s.alert = null; this.feed(); this.s.alert = a; yield* this.call(0x700c); this.snap(); }   /* settle on the home screen first */
      for (;;) {
        this.feed(); const s = this.s, a = s.alert;
        if (this.sim >= na) {
          na = this.sim + 100; k++; this.w8(RAM + 0x1b0, k % 6 ? 0 : 1);
          if (a && a.over) {
            if (!over) this.w8(RAM + 0x349, 1); over = 1;
            this.w32(RAM + 0xabc, 3); this.w32(RAM + 0xac0, 0); this.w32(RAM + 0xac4, s.speed); this.w32(RAM + 0xac8, 0);
            yield* this.call(0x7340, 0xffffffff); this.snap(); this.w8(RAM + 0x1ab, 1);
          } else { if (over) { over = 0; this.w8(RAM + 0x349, 2); } yield* this.call(0x700c); this.snap(); }
          const key = [s.disp, s.mph, s.road, s.gps, s.speed, s.heading, s.alt, s.min, this.r8(RAM + 0x349)].join(); if (key !== left) { left = key; yield* this.call(0x9668, 0xffffffff); this.snap(); }
        }
        if (this.sim >= nt) { nt = Math.max(nt + tick, this.sim - tick); this.w8(RAM + 0x1ac, 1); if (this.r8(RAM + 0x1ab) === 1) { yield* this.call(0x9268); this.snap(); } }
        yield Math.max(.5, Math.min(na, nt) - this.sim);
      }
    }
    *boot(selftest) {
      this.onphase('Boot animation'); this.w8(CFG + 0xc8, 0); yield* this.call(0x504c, 1);
      if (selftest) { this.onphase('Self-test'); yield* this.call(0x50e4); }
    }
    *message(text, page) {
      const t = [...text].map(c => c.charCodeAt(0) - 32); this.w8(RAM + 0xacc, ...t, ...Array(0x26 - t.length).fill(0)); this.w32(RAM + 0xaf4, 10); this.w32(RAM + 0xaf8, t.length); this.w8(RAM + 0xafc, 1); this.w8(RAM + 0x338, 40); this.w16(RAM + 0x90, 24150);
      yield* this.call(0x9794, page); this.snap();
    }
    *volume(v) { this.w8(RAM + 0x3b0, v); yield* this.call(0x4744); this.snap(); }
    *wait(ms) { while (ms > 0) { const d = Math.min(ms, 20); ms -= d; yield d; } }

    /* scenarios */
    play(kind, o = {}) {
      const self = this; const g = {
        live: function* () { self.onphase('Running'); yield* self.live(); },
        boot: function* () { yield* self.boot(false); self.onphase('Running'); yield* self.live(); },
        selftest: function* () { self.onphase('Self-test'); yield* self.call(0x50e4); self.onphase('Running'); yield* self.live(); },
        full: function* () { self.s.gps = 'search'; self.changed && self.changed(); yield* self.boot(true); self.onphase('Searching for GPS'); self.feed(); const l = self.live(); let t = 0; for (const d of l) { yield d; t += d; if (t > 5000 && !self.busycall) break; }
          self.s.gps = 'on'; self.changed && self.changed(); self.feed(); self.onphase('GPS found'); yield* self.message('GPS Connected', 2); yield* self.wait(1800); self.onphase('Running'); yield* self.live(); },
        message: function* () { self.onphase('Message on screen'); self.feed(); yield* self.message(o.text, o.page); yield* self.wait(1e9); },
        volume: function* () { self.onphase('Volume'); self.feed(); yield* self.volume(o.level); yield* self.wait(1e9); }
      }[kind];
      if (!['live', 'message', 'volume'].includes(kind) || o.cold || this.err) { const e = this.err; this.power(); if (e) this.err = null; }
      else while (this.gen && this.busycall && !this.err) { const q = this.gen.next(); if (q.done || q.value === Infinity) break; this.sim += q.value; }          /* the picture under way is finished first, as on the device */
      this.kind = kind; this.gen = g(); this.debt = 0;
    }
    /* advance by some simulated milliseconds, spending at most `budget` real ones. returns how much was really done */
    step(ms, budget = 1e9) {
      if (!this.gen || this.err) return 0; const t0 = performance.now(), start = this.sim, end = this.sim + ms;
      this.debt = this.debt || 0;
      while (this.sim < end) {
        if (this.debt > 0) { const d = Math.min(this.debt, end - this.sim); this.sim += d; this.debt -= d; continue; }
        const r = this.gen.next(); if (r.done || r.value === Infinity) { this.gen = null; break; } this.debt += r.value;
        if (performance.now() - t0 > budget) break;
      }
      return this.sim - start;
    }
    nextFrame() { const f = this.frames; let n = 0; while (this.frames === f && this.gen && !this.err && n++ < 4000) this.step(5); }
    skip() { const p = RAM + 0x1f04, v = (this.r8(p) | this.r8(p + 1) << 8); this.w16(p, ((v / 360 | 0) + 1) * 360 % 65520); }   /* Shimradar scenery clock: jump to the next visitor slot */
  }
  return { parse, Bench };
})();
if (typeof module !== 'undefined') module.exports = R7;
