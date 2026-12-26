// test_options.js FOLDER : makes one finished file and its decoded screen program per option, for test_options.py
const fs=require('fs'),I=require('./core.js'),O=globalThis.R7Options,T=JSON.parse(fs.readFileSync(__dirname+'/out/theme.json')),b=new Uint8Array(fs.readFileSync(__dirname+'/../stock/'+fs.readdirSync(__dirname+'/../stock').find(f=>f.endsWith('.bin'))+'')),D=process.argv[2]; fs.mkdirSync(D,{recursive:true});
const V=O.VISITORS,only=(...n)=>V.map(v=>n.includes(v.name)),not=(...n)=>V.map(v=>!n.includes(v.name)),L={std:{}};
for(const h of Object.keys(O.HUDS))if(h!=='green')L['hud_'+h]={hud:h}; for(let i=0;i<4;i++)L['back_'+i]={back:i}; L.nosnow={snow:false}; L.day={sky:'day'}; L.night={sky:'night'};
for(const [n,la,lo] of O.AREAS)L['area_'+n.replace(/[ .]/g,'_')]={lat:la,lon:lo}; L.area_Anchorage={lat:61.2,lon:-149.9};
for(const [k,n] of Object.entries({one:'A',nine:'8BQRG3SX9',wide:'WWWWMMMMM',space:'ROAD KING',marks:'GO-5.0 !',digits:'0123456'}))L['name_'+k]={name:n};
L.few={visitors:only('Airliner','Helicopter','Tornado','Street race')}; L.nospecial={visitors:not('Ghosts at 3 AM','Holiday fireworks','Wolf at full moon','UFO and the cow','Eclipses (rare)')}; L.noplane={banners:['','','']}; L.texts={banners:['WWWWWWWWWWWWWWWWWWW','a','12:30 - 1/2. GO! ♥']}; for(let i=0;i<V.length;i++)L['no_'+i]={visitors:V.map((_,k)=>k!==i)};
L.mixed={name:'NIGHT OWL',banners:['HELLO','','BYE'],hud:'red',snow:false,back:3,sky:'night',visitors:not('Tornado','Dragon','Geese','Ghosts at 3 AM')}; L.mixed2={name:'ROAD KING',hud:'amber',back:1,lat:33.45,lon:-112.07,visitors:not('Street race','Banner plane')};
const std=I.decode(I.build(b,T,{...O.defaults(),...O.MIDDLE}).subarray(24,24+195072+T.grow),182),J={};
for(const [k,c] of Object.entries(L)){ const o={...O.defaults(),...O.MIDDLE,...c},f=I.build(b,T,o),u=I.decode(f.subarray(24,24+195072+T.grow),182); fs.writeFileSync(D+'/'+k+'.ui',u); if(k.startsWith('mixed'))fs.writeFileSync(D+'/'+k+'.bin',f); const d=[]; for(let i=0;i<u.length;i++)if(u[i]!==std[i])d.push(i); J[k]={...o,changed:d.length}; }
fs.writeFileSync(D+'/list.json',JSON.stringify({L:J,V,map:T.map})); console.log(Object.keys(L).length,'files');
