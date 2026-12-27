// Simulateur : le même moteur que le plugin (WebAssembly) et le même fichier d'écran (TUI.json).
"use strict";
const NOEUD=typeof window==='undefined';
const RAC='/media/carte',PLUG=RAC+'/VST2 Plugins/White Ritual - VST - Molette',SK=PLUG+'/Plugin Skins/';
const enc=new TextEncoder(),dec=new TextDecoder();
const disque=new Map(); // chemin -> [morceaux d'octets]
const taille=p=>p.reduce((a,b)=>a+b.length,0);
function id3(s,img){const f=[];const cad=(id,d)=>{const h=new Uint8Array(10+d.length);h.set(enc.encode(id));const n=d.length;h[4]=n>>21&127;h[5]=n>>14&127;h[6]=n>>7&127;h[7]=n&127;h.set(d,10);f.push(h)};
  const t=(id,v)=>cad(id,Uint8Array.from([3,...enc.encode(String(v))]));t('TIT2',s.title);t('TPE1',s.artist);t('TPE2',s.aa);t('TALB',s.album);t('TRCK',s.track);t('TCON',s.genre);t('TDRC',s.year);
  const a=new Uint8Array(14+img.length);a.set([0,...enc.encode('image/jpeg'),0,3,0]);a.set(img,14);cad('APIC',a);const n=taille(f),o=new Uint8Array(10+n);o.set([73,68,51,4,0,0,n>>21&127,n>>14&127,n>>7&127,n&127]);let p=10;for(const x of f){o.set(x,p);p+=x.length}return o}
function remplir(lib,son,img){for(const s of lib)disque.set(`${RAC}/Musique/${s.aa}/${s.album}/${String(s.track).padStart(2,'0')} ${s.title}.mp3`,[id3(s,img[s.c]),son[s.au]]);
  disque.set(RAC+'/Exports MPC/Maquette lente.mp3',[son[1]]);disque.set(RAC+'/Exports MPC/Essai basse 04.mp3',[son[2]])}
function album(l,sons,img){l.forEach((s,i)=>disque.set(`${PLUG}/Content/Album/White Ritual - In & Out/${String(s.track).padStart(2,'0')} ${s.title}.mp3`,[id3(s,img),sons[i]]))}
let E,mem;const str=p=>{const b=new Uint8Array(mem.buffer);let e=p;while(b[e])e++;return dec.decode(b.slice(p,e))};
async function moteur(octets,surEcrit){
  const ch=(p,n)=>dec.decode(new Uint8Array(mem.buffer,p,n).slice());
  const js={taille:(p,n)=>{const c=ch(p,n);if(disque.has(c))return taille(disque.get(c));for(const k of disque.keys())if(k.startsWith(c+'/'))return -1;return -2},
    lire:(p,n,o,d,m)=>{const f=disque.get(ch(p,n));if(!f)return 0;const b=new Uint8Array(mem.buffer);let l=0,a=0;for(const x of f){if(l<m&&o<a+x.length&&o+l>=a){const i=o+l-a,k=Math.min(m-l,x.length-i);b.set(x.subarray(i,i+k),d+l);l+=k}a+=x.length}return l},
    lister:(p,n,d,m)=>{const c=ch(p,n)+'/',s=new Map();for(const k of disque.keys())if(k.startsWith(c)){const r=k.slice(c.length),i=r.indexOf('/');s.set(i<0?r:r.slice(0,i),i>=0)}let o=[];for(const[k,v]of s){const e=enc.encode((v?'d':'f')+k+'\0');if(o.length+e.length>m)break;o.push(...e)}new Uint8Array(mem.buffer).set(o,d);return o.length},
    ecrire:(p,n,d,l)=>{const c=ch(p,n),x=new Uint8Array(mem.buffer,d,l).slice();disque.set(c,[x]);surEcrit&&surEcrit(c,x)}};
  const w=new Proxy({},{get:(_,k)=>(...a)=>{const v=new DataView(mem.buffer);if(k==='proc_exit')throw Error('arrêt');if(k==='fd_write'){let t=0;for(let i=0;i<a[2];i++)t+=v.getUint32(a[1]+8*i+4,true);v.setUint32(a[3],t,true);return 0}if(k==='clock_time_get'){v.setBigUint64(a[2],BigInt(Math.round(performance.now()*1e6)),true);return 0}if(k==='environ_sizes_get'||k==='args_sizes_get'){v.setUint32(a[0],0,true);v.setUint32(a[1],0,true);return 0}if(k==='environ_get'||k==='args_get')return 0;return 8}});
  const r=await WebAssembly.instantiate(octets,{js,wasi_snapshot_preview1:w});E=r.instance.exports;mem=E.memory;E._initialize&&E._initialize();const e=enc.encode(PLUG);new Uint8Array(mem.buffer).set(e,E.nom());E.init(e.length)}
if(NOEUD)module.exports={disque,remplir,album,moteur,PLUG,RAC,SK,get E(){return E},str};
else (async()=>{
const $=i=>document.getElementById(i),cv=$('ecran'),cx=cv.getContext('2d');let ech=1;
// paquet.bin : images, sons et moteur mis bout à bout ; paquet.json : [début, taille] de chacun
const[IX,PK]=await Promise.all([fetch('paquet.json').then(r=>r.json()),fetch('paquet.bin').then(r=>r.arrayBuffer())]);const bin=f=>new Uint8Array(PK,...IX[f]);
const LG=/^#(fr|en)$/.test(location.hash)?location.hash.slice(1):'en';document.documentElement.lang=LG;document.querySelectorAll('[data-en]').forEach(e=>{if(LG==='en')e.textContent=e.dataset.en});$('langue').textContent=LG==='en'?'Français':'English';$('langue').onclick=()=>{location.hash=LG==='en'?'fr':'en';location.reload()};
const imgs={};const image=(n,src)=>new Promise(r=>{const i=new Image;i.onload=()=>{imgs[n]=i;r()};i.onerror=()=>r();i.src=src});
const[T,Q,lib,alb]=await Promise.all([LG==='en'?'TUI_en.json':'TUI.json','Q-Links.json','lib.json','album.json'].map(f=>fetch(f).then(r=>r.json())));
const PLANCHE=['pochettes_a.png','pochettes_b.png','cote_g_a.png','cote_g_b.png','cote_d_a.png','cote_d_b.png','reflet.png','mini.png'];const besoin=new Set;(function f(o){if(o&&typeof o==='object')for(const k in o)typeof o[k]==='string'&&/\.png$/.test(o[k])?besoin.add(o[k]):f(o[k])})(T);
const[wasm,...reste]=await Promise.all([bin('molette.bin'),...[0,1,2,3].map(i=>bin(`t${i}.mp3`)),...Array.from({length:14},(_,i)=>bin(`c${i}.jpg`)),...PLANCHE.map(f=>bin('img/'+f)),bin('pochettes.txt'),bin('bibliotheque.bin'),...[...besoin].map(n=>image(n,URL.createObjectURL(new Blob([bin(IX['en/'+n]&&LG==='en'?'en/'+n:'img/'+n)],{type:'image/png'})))),...[300,400,600,700].map(w=>document.fonts.load(w+' 20px Titillium'))]);
remplir(lib,reste.slice(0,4),reste.slice(4,18));PLANCHE.forEach((f,i)=>disque.set(SK+f,[reste[18+i]]));disque.set(PLUG+'/Content/pochettes.txt',[reste[26]]);disque.set(RAC+'/Molette/bibliotheque.idx',[reste[27]]);
album(alb,alb.map(a=>bin(`w${a.track}.mp3`)),bin('wr.jpg'));disque.set(PLUG+'/Content/langue.txt',[enc.encode(LG)]);
const neuves=[];await moteur(wasm,(c,x)=>{if(c.startsWith(SK))neuves.push([c.slice(SK.length),x])});
const scan=async()=>{E.scan();if(neuves.length){const l=neuves.splice(0);await Promise.all(l.map(([n,x])=>image(n,URL.createObjectURL(new Blob([x],{type:'image/png'})))));E.relire()}};
await scan();
// ---- liaisons
const H={};const res=h=>{if(H[h])return H[h];let i=false,s=h;if(s.startsWith('Invert/')){i=true;s=s.slice(7)}if(s.startsWith('ResetOnGestureEnd/'))s=s.slice(18);const m=/^Parameter (\d+)$/.exec(s);return H[h]={p:m?+m[1]:-1,i}};
const get=h=>{const r=res(h);if(r.p<0)return 0;const v=E.get(r.p);return r.i?1-v:v},set=(h,v)=>{const r=res(h);if(r.p<0)return;v=Math.max(0,Math.min(1,v));E.set(r.p,r.i?1-v:v)};
const pas=(v,n)=>Math.round(v*(n-1));
const ok=h=>{let m;if(m=/^IndexedEnabling\/(\d+)\/(\d+)\/(.+)$/.exec(h))return pas(get(m[3]),+m[2])===+m[1];if(m=/^RangedEnabling\/(\d+)\/(\d+)\/(\d+)\/(.+)$/.exec(h)){const k=pas(get(m[4]),+m[3]);return k>=+m[1]&&k<=+m[2]}return true};
const pages=T.pageData.tabs.map(t=>t.componentDefinition.componentsData.map(c=>{const b=c.bounds.bounds.split(' ').map(Number),d=c.componentData;return{t:d.type,d:d.data,x:b[0],y:b[1],w:b[2],h:b[3],q:c.bounds.additionalInvalidatingHandles||[],cible:c['handle remapping'].map[0]?.value}}));
const vis=e=>e.q.every(ok);let tab=0;
const bande=(f,n,v,e)=>{const im=imgs[f];if(!im)return;const h=im.height/n,k=Math.max(0,Math.min(n-1,Math.round(v*(n-1))));const m=e.w>im.width||e.h>h?.6:0;cx.drawImage(im,m,k*h+m,im.width-2*m,h-2*m,e.x,e.y,e.w,e.h)};
function texte(e){const s=e.d.textStyle,h=s.font.height*.76;cx.font=`${{Light:300,Regular:400,SemiBold:600,Bold:700}[s.font.style]} ${h}px Titillium,sans-serif`;cx.fillStyle='#'+s.colour.slice(2);let t=e.d.type==='Text'?e.d.text:str(E.disp(res(e.d.handleName).p));if(!t)return;const j=s.justification,c=/horiz/.test(j),r=/right/.test(j);cx.textAlign=c?'center':r?'right':'left';cx.textBaseline='middle';if(cx.measureText(t).width>e.w){while(t.length>1&&cx.measureText(t+'…').width>e.w)t=t.slice(0,-1);t+='…'}cx.fillText(t,c?e.x+e.w/2:r?e.x+e.w:e.x,e.y+e.h/2+1)}
function dessiner(){cx.setTransform(ech,0,0,ech,0,0);for(const e of pages[tab]){if(!vis(e))continue;const d=e.d;
  if(e.t==='Image'){if(d.imageType==='FilmStrip')bande(d.image,d.numFrames,get(d.handleName),e);else if(imgs[d.image])cx.drawImage(imgs[d.image],e.x,e.y)}
  else if(e.t==='Label')texte(e);
  else if(e.t==='Button'){const n=Math.max(2,d.numButtonsInGroup),im=imgs[pas(get(d.handleName),n)===d.buttonId?d.onImage:d.offImage];if(im&&im.width>8)cx.drawImage(im,e.x+(e.w-im.width)/2,e.y+(e.h-im.height)/2)}
  else if(e.t==='Knob'&&d.knobType==='FilmStrip')bande(d.filmStrip,d.numFrames,get(d.handleName),e);
  else if(e.t==='Knob'){if(prise&&prise.e===e){cx.save();cx.translate(e.x+e.w/2,e.y+e.h/2);cx.rotate((get(d.handleName)-.5)*1.5*Math.PI);cx.drawImage(imgs[d.foregroundImage],-e.w/2,-e.h/2);cx.restore()}}
  else if(e.t==='Slider'){const v=get(d.handleName),V=d.direction==='Vertical',r=Math.min(e.w,e.h)/2.2;cx.save();cx.beginPath();cx.roundRect(e.x,e.y,e.w,e.h,Math.min(8,r));cx.clip();cx.fillStyle='#'+d.backgroundColour.slice(2);cx.fillRect(e.x,e.y,e.w,e.h);cx.fillStyle='#'+d.valueColour.slice(2);const L=V?e.h:e.w,a=d.isBipolar?Math.min(.5,v):0,b=d.isBipolar?Math.max(.5,v):v;V?cx.fillRect(e.x,e.y+L*(1-b),e.w,Math.max(2,L*(b-a))):cx.fillRect(e.x+L*a,e.y,Math.max(2,L*(b-a)),e.h);cx.restore()}}}
// ---- toucher : comme sur la MPC, l'élément le plus haut prend le doigt
let prise=null;const pt=ev=>{const r=cv.getBoundingClientRect();return[(ev.clientX-r.left)/r.width*1280,(ev.clientY-r.top)/r.height*628]};
const angle=(e,x,y)=>{let a=Math.atan2(x-e.x-e.w/2,-(y-e.y-e.h/2))/Math.PI*180;return Math.max(0,Math.min(1,(Math.max(-135,Math.min(135,a))+135)/270))};
function bouge(x,y){const{e}=prise,d=e.d;if(e.t==='XYPad'){set(d.xPositionHandle,(x-e.x)/e.w);set(d.yPositionHandle,1-(y-e.y)/e.h);return}if(e.t==='Slider')set(d.handleName,d.direction==='Vertical'?1-(y-e.y)/e.h:(x-e.x)/e.w);else if(e.t==='Knob'){if(d.dragOrientation==='AbsoluteRotaryKnob')set(d.handleName,angle(e,x,y));else{const k=d.dragOrientation==='Horizontal'?(x-prise.x)/500:(prise.y-y)/300;set(d.handleName,prise.v+k)}}}
cv.onpointerdown=ev=>{ev.preventDefault();son();cv.setPointerCapture(ev.pointerId);const[x,y]=pt(ev);for(const e of[...pages[tab]].reverse()){if(!vis(e)||x<e.x||y<e.y||x>=e.x+e.w||y>=e.y+e.h)continue;if(e.t==='Button'){const d=e.d,n=d.numButtonsInGroup;set(d.handleName,n>1?d.buttonId/(n-1):get(d.handleName)>.5?0:1)}else if(e.t==='Knob'||e.t==='Slider'||e.t==='XYPad'){prise={e,x,y,v:e.t==='XYPad'?0:get(e.d.handleName)};if(e.t!=='Knob'||e.d.dragOrientation==='AbsoluteRotaryKnob')bouge(x,y)}break}};
cv.onpointermove=ev=>{if(prise)bouge(...pt(ev))};cv.onpointerup=cv.onpointercancel=()=>{if(prise&&prise.e.t==='XYPad'){set(prise.e.d.xPositionHandle,0);set(prise.e.d.yPositionHandle,0)}prise=null};
const cran=d=>{const e=pages[tab].find(e=>e.t.startsWith('foyer'));if(!e)return;const p=res(e.cible).p;E.set(p,Math.max(0,Math.min(1,E.get(p)+d/100)))};const entree=()=>{const e=pages[tab].find(e=>e.t.startsWith('foyer'));if(!e)return;const c=FOYERS[e.t],p=res(c).p;E.set(p,E.get(p)>.5?0:1)};const FOYERS=Object.fromEntries(T.pageData.componentDefinitions.localComponentDefinitions.map(c=>[c.key,c.value.actions.find(a=>a.onAction==='Enter Pressed').handleName]));let acc=0;
cv.addEventListener('wheel',ev=>{ev.preventDefault();acc+=ev.deltaY;while(Math.abs(acc)>=40){cran(Math.sign(acc));acc-=40*Math.sign(acc)}},{passive:false});
addEventListener('keydown',ev=>{const k={ArrowDown:1,ArrowRight:1,ArrowUp:-1,ArrowLeft:-1}[ev.key];if(k){ev.preventDefault();cran(k)}else if(ev.key==='Enter'&&ev.target.tagName!=='BUTTON'){son();entree()}else if(ev.key===' '&&ev.target.tagName!=='BUTTON'){ev.preventDefault();son();$(mpc?'stop':'play').onclick()}else if(ev.key==='Escape'||ev.key==='Backspace')E.set(5,0)});
// ---- PLAY, STOP et les 16 pads de la machine
let mpc=0;$('play').onclick=()=>{son();mpc=0;E.audio(128,0);mpc=1;$('play').setAttribute('aria-pressed',true)};$('stop').onclick=()=>{mpc=0;$('play').setAttribute('aria-pressed',false)};
let banque=0;const PD=$('pads'),pads=Array.from({length:16},(_,i)=>{const b=document.createElement('button');b.className='pad';b.setAttribute('aria-label','Pad '+(i+1));b.style.gridArea=`${4-(i>>2)}/${i%4+1}`;const n=()=>36+banque*16+i;let m=-1;b.onpointerdown=e=>{e.preventDefault();son();b.setPointerCapture(e.pointerId);m=n();E.note(m)};b.onpointerup=b.onpointercancel=()=>{if(m>=0)E.noteoff(m);m=-1};PD.append(b);return b});
const BQ=[...document.querySelectorAll('#banques button')];const ban=i=>{banque=i;BQ.forEach((b,k)=>b.setAttribute('aria-pressed',k===i))};BQ.forEach((b,i)=>b.onclick=()=>ban(i));ban(0);
const TP='wxcvqsdfazer1234';addEventListener('keydown',e=>{const i=TP.indexOf(e.key.toLowerCase());if(i<0||e.repeat||e.ctrlKey||e.metaKey||e.target.tagName==='INPUT')return;son();E.note(36+banque*16+i)});addEventListener('keyup',e=>{const i=TP.indexOf(e.key.toLowerCase());if(i>=0)E.noteoff(36+banque*16+i)});
E.allumer();
// ---- touches de fonction et Q-Links
const F=$('touches');T.pageData.tabs.forEach((t,i)=>{const b=document.createElement('button');b.textContent=t.tabName;b.onclick=()=>{tab=i;maj()};F.append(b)});
const QEN={Volume:'Volume',Vitesse:'Speed',Position:'Position',Défiler:'Scroll',Album:'Album',Artistes:'Artists',Morceaux:'Songs',Intensité:'Intensity',Dosage:'Mix',Durée:'Length'};const noms=i=>{const n=nomQ(i);return LG==='en'?QEN[n]||n:n};const nomQ=i=>i<0?'':({0:'Volume',1:'Vitesse',2:'Position',4:'Défiler',112:'Intensité',114:'Dosage',113:'Durée',103:'Album',19:'60 Hz',20:'250 Hz',21:'1 kHz',22:'4 kHz',23:'12 kHz',24:'Album',27:'Genres',28:'Artistes',29:'Albums',30:'Morceaux'}[i]||'');
const QL=$('qlinks');const ql=[13,9,5,1].map(n=>{const b=document.createElement('div');b.className='q';b.tabIndex=0;b.innerHTML='<i></i><span></span>';let p=null;const idx=()=>Q['Screen Mode Q-Links'].map[tab]['Q-Links']['Q-Link '+n];b.onpointerdown=e=>{son();b.setPointerCapture(e.pointerId);p={y:e.clientY,x:e.clientX,v:E.get(idx())}};b.onpointermove=e=>{if(p&&idx()>=0)E.set(idx(),Math.max(0,Math.min(1,p.v+(p.y-e.clientY+e.clientX-p.x)/220)))};b.onpointerup=b.onpointercancel=()=>p=null;QL.append(b);return{b,idx}});
function maj(){[...F.children].forEach((b,i)=>b.setAttribute('aria-pressed',i===tab));ql.forEach(({b,idx})=>{b.lastChild.textContent=noms(idx());b.style.opacity=idx()<0?.25:1})}maj();
// ---- son : on programme de petits blocs un peu à l'avance
let AC=null,quand=0;const son=()=>{if(!AC){AC=new AudioContext({sampleRate:44100});quand=0}if(AC.state!=='running')AC.resume()};
let av=performance.now();const boucle=()=>{const n=performance.now();E.tic(Math.min(.2,(n-av)/1000));av=n;if(AC&&AC.state==='running'){if(quand<AC.currentTime+.02)quand=AC.currentTime+.06;while(quand<AC.currentTime+.22){E.audio(2048,mpc);const b=AC.createBuffer(2,2048,44100);b.copyToChannel(new Float32Array(mem.buffer,E.gauche(),2048),0);b.copyToChannel(new Float32Array(mem.buffer,E.droite(),2048),1);const s=AC.createBufferSource();s.buffer=b;s.connect(AC.destination);s.start(quand);quand+=2048/44100}}};setInterval(boucle,15);
const tail=()=>{ech=Math.min(2,Math.max(.6,cv.clientWidth*devicePixelRatio/1280));cv.width=1280*ech;cv.height=628*ech};new ResizeObserver(tail).observe(cv);tail();
const im=()=>{dessiner();for(let i=0;i<16;i++){const c=E.pad(i),r=(c>>16&127)*2,v=(c>>8&127)*2,b=(c&127)*2;pads[i].style.background=`rgb(${38+r*.85|0},${36+v*.85|0},${42+b*.85|0})`;pads[i].style.boxShadow=`0 0 14px rgba(${r},${v},${b},.8)`}ql.forEach(({b,idx})=>{if(idx()>=0)b.firstChild.style.transform=`rotate(${(E.get(idx())-.5)*270}deg)`});requestAnimationFrame(im)};im();
$('mes').onchange=async ev=>{$('etat').textContent=LG==='en'?'Reading your files…':'Lecture de tes fichiers…';for(const f of ev.target.files)disque.set(`${RAC}/Musique/Mes fichiers/${f.name}`,[new Uint8Array(await f.arrayBuffer())]);await new Promise(r=>setTimeout(r,30));await scan();$('etat').textContent=LG==='en'?'Filed under Music.':'C’est rangé dans Musique.'};
$('etat').textContent='';window.SIM={E,str,set tab(i){tab=i;maj()}};
})().catch(e=>{document.getElementById('etat').textContent='Le simulateur n’a pas pu démarrer : '+e.message});
