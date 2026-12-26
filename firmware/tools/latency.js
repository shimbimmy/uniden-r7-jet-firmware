// latency.js FW N SEED : how long from "the radar board reports a signal" to our reaction, N random moments per band and situation.
// the loop is the real one's shape (0x1112a): the 50 ms (stock 80) animation beat, then the radar check. a picture being drawn cannot be interrupted, so a signal waits for it.
// "heard": the check has run and the sound can start. "seen": the first whole alert picture is on the screen. the radar board's own delay is not in here and is the same for both
const fs=require('fs'),vm=require('vm'),path=require('path'); const ctx=vm.createContext({atob,performance,WebAssembly,console,module:{}}); const B=path.join(__dirname,'../bench/'); vm.runInContext(fs.readFileSync(B+'cpu.js','utf8')+fs.readFileSync(B+'engine.js','utf8').replace('IPMS = 40000','IPMS = 33500')+';globalThis.R7=R7',ctx); const R7=ctx.R7;
const N=+process.argv[3]||40; let seed=+process.argv[4]||1; const rnd=()=>{ seed=seed*16807%2147483647; return seed/2147483647; };
const BANDS={X:[4,10525],K:[2,24150],Ka:[1,34712],Laser:[8,0],MRCD:[0x40,29125],Gatso:[0x100,24110]};
(async()=>{ const F=R7.parse(new Uint8Array(fs.readFileSync(process.argv[2]))), stock=!F.custom, beat=F.ui[0xee0]||80;
 const time=(b,f,...a)=>{ let t=0; for(const d of b.call(f,...a)){ if(d===Infinity)throw Error(JSON.stringify(b.err)); t+=d; } return t; };
 const st=a=>{ a.sort((x,y)=>x-y); return [a[0],a[a.length>>1],a[a.length-1]].map(v=>v.toFixed(0).padStart(4)).join(' '); };
 console.log(F.kind,F.ver,' ms: fastest typical slowest'); const situ=stock?[['home',null]]:[['home, no visitor',0],['aurora',2],['snowy night chase',26],['F1 car',27],['worm',18]];
 for(const [sn,ev] of situ) for(const [bn,[fl,fq]] of Object.entries(BANDS)){ if(ev&&bn!=='Ka')continue; const heard=[],seen=[]; let miss=0;
  const b=await R7.Bench.make(); b.load(F); Object.assign(b.s,{min:ev===26||ev===2?1320:780,m:12,speed:62}); b.play('live'); b.step(1000); b.gen=null;
  for(let i=0;i<N;i++){ b.s.alert=null; b.feed(); for(let k=0;k<4;k++){ b.w8(0x200001d4,1); time(b,0x700c); b.w8(0x200001ac,1); time(b,0x9268); }
   if(!stock){ b.w8(0x20001f02,128|(i&3)<<4); const tk=360*(1+(rnd()*150|0))+20+(rnd()*300|0); b.w16(0x20001f04,tk); b.w8(0x20001fc4,ev?64|ev:96); if(i&1&&!ev)b.w8(0x20001fd3,0); }
   let t=0,nb=0,at=beat*(1+rnd()*3),done=false; while(!done){ if(t>=nb){ nb=Math.max(nb+beat,t-beat); b.w8(0x200001ac,1); if(b.r8(0x200001ab)===1)t+=time(b,0x9268); }
    if(t>=at){ b.s.alert={flag:fl,freq:fq,level:1+(rnd()*8|0),dir:1+(i%3),gun:2}; b.feed(); b.w8(0x200001d4,1); heard.push(t-at); t+=time(b,0x700c); if(!stock&&!b.r8(0x20001f08))miss++; seen.push(t-at); done=true; } else t+=.5; } }
  console.log(sn.padEnd(18),bn.padEnd(6),'heard',st(heard),'  seen',st(seen),miss?'NOT SHOWN '+miss:''); } })();
