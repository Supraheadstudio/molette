# Dessine l'écran de Molette pour la MPC : images, TUI.json et Q-Links.json. python3 ecran.py
import json,math,os,re,shutil,sys
from PIL import Image,ImageDraw,ImageFont,ImageFilter
import numpy as np
ICI=os.path.dirname(os.path.abspath(__file__));SDK=os.path.dirname(os.path.dirname(ICI));LG='en' if 'en' in sys.argv else 'fr';OUT=ICI+('/skins_en' if LG=='en' else '/skins')
import subprocess
STYLE=next((a for a in('metal','mono') if a in sys.argv),'nuit');METAL=STYLE=='metal';MONO=STYLE=='mono' # nuit : la première version
if STYLE!='nuit':OUT=f'/tmp/{STYLE}_{LG}'
else:
    for a in('metal','mono'):subprocess.run([sys.executable,os.path.abspath(__file__),LG,a],check=True,stdout=subprocess.DEVNULL)
EN={'Apparence':'Look','Pochettes':'Covers','Effets':'Effects','Son':'Sound','Lecture':'Playback','Réglages':'Settings','Visuels':'Visuals','À propos':'About','APPARENCE':'LOOK','Métal brossé':'Brushed metal','Craie · 2001':'Chalk · 2001','Braise · 2003':'Ember · 2003','Nacre · 2005':'Pearl · 2005','Auto':'Auto','Pads lumineux':'Pad lights','EFFETS':'EFFECTS','Intensité':'Intensity','Durée effet':'FX length','Dosage':'Mix','VERROU':'LATCH','TOUT COUPER':'ALL OFF','PLAY et STOP de la MPC':'MPC PLAY and STOP','Pads actifs':'Pads on','GENRES':'GENRES','ARTISTES':'ARTISTS','ALBUMS':'ALBUMS','TITRE':'TITLE','DURÉE':'TIME','ARTISTE':'ARTIST','ALBUM':'ALBUM','ÉGALISEUR':'EQUALISER','Vitesse':'Speed','Minuterie de veille':'Sleep timer','Titres':'Tracks','Neutre':'Flat','Basses':'Bass','Aigus':'Treble','Rock':'Rock','Électro':'Electro','Voix':'Vocal','Sourire':'Smile','Nuit':'Night','Perso':'Custom','Non':'Off','1 heure':'1 hour','Fin du titre':'End of song','Suivre le Play de la MPC':'Follow the MPC Play','Pads : 16 départs':'Pads: 16 start points','Relire le disque':'Rescan drive','Lecture…':'Reading…','Touche l’écran pour animer':'Tap the screen to animate','espace':'space','effacer':'delete','vider':'clear','Bibliothèque':'Library','Favoris':'Favourites','Ajouts récents':'Recently added','Plus écoutés':'Most played','File d’attente':'Queue','POCHETTES':'COVERS','BIBLIO':'LIBRARY','VISUEL':'VISUAL','SON':'SOUND','À PROPOS':'ABOUT'}
def tt(t):return EN.get(t,t) if LG=='en' else t
shutil.rmtree(OUT,ignore_errors=True);os.makedirs(OUT)
FP={300:'Light',400:'Regular',600:'SemiBold',700:'Bold',900:'Black'}
K,F2,G,D,V,L,W='#1B1B1B','#262629','#353535','#442369','#9B63FF','#D1D0EA','#F0F0F0';N='#0B0A0F';MU='#9A97AC'
if MONO:W=L=V='#241D14';MU='#40382A';D=(36,29,20,84);F2=(36,29,20,22);G=(36,29,20,84) # encre sur écran monochrome
S=4
# indices des paramètres, lus dans le code pour ne jamais se décaler
src=open(ICI+'/src/coeur.hpp').read();m=re.search(r'enum P \{(.*?)\};',src,re.S).group(1);I={};k=-1
for e in m.replace('\n',' ').split(','):
    e=e.strip()
    if not e:continue
    if '=' in e:
        a,b=[x.strip() for x in e.split('=')];k=eval(b,{},I);I[a]=k
    else:k+=1;I[e]=k
P=lambda n,i=0:f'Parameter {I[n]+i}'
def toile(w,h,c=(0,0,0,0)):return Image.new('RGBA',(int(w*S),int(h*S)),c)
def fin(im,n):
    im=im.resize((im.width//S,im.height//S),Image.LANCZOS);im.save(f'{OUT}/{n}');return n
def police(w,h):return ImageFont.truetype(f'{SDK}/tools/fonts/TitilliumWeb-{FP[w]}.ttf',int(h*S*.76))
def rr(d,b,r,**k):
    if 'width' in k:k['width']=int(k['width']*S)
    d.rounded_rectangle([x*S for x in b],r*S,**k)
def tx(d,x,y,t,h,c,w=600,a='mm'):
    t=tt(t);d.text((x*S,y*S),t,font=police(w,h),fill=c,anchor=a)
def pol(d,x,y,p,c):d.polygon([((x+a)*S,(y+b)*S) for a,b in p],fill=c)
# ---- pictogrammes
def lire(d,x,y,c,k=1):pol(d,x,y,[(-9*k,-12*k),(13*k,0),(-9*k,12*k)],c)
def pause(d,x,y,c,k=1):
    for a in(-9,3):rr(d,(x+a*k,y-11*k,x+(a+6)*k,y+11*k),1.5,fill=c)
def suiv(d,x,y,c,k=1,s=1):
    for a in(-11,1):pol(d,x,y,[(s*a*k,-9*k),(s*(a+11)*k,0),(s*a*k,9*k)],c)
    rr(d,tuple(sorted((x+s*12*k,x+s*15*k))[:1])+(y-9*k,)+tuple(sorted((x+s*12*k,x+s*15*k))[1:])+(y+9*k,),1,fill=c)
def etoile(d,x,y,r,plein,c):
    p=[((x+r*(1 if i%2==0 else .42)*math.sin(i*math.pi/5))*S,(y-r*(1 if i%2==0 else .42)*math.cos(i*math.pi/5))*S) for i in range(10)]
    if plein:d.polygon(p,fill=c)
    else:d.line(p+p[:2],fill=c,width=int(2.4*S),joint='curve')
def alea(d,x,y,c):
    w=int(2.6*S)
    for s in(-1,1):d.line([((x-15)*S,(y+8*s)*S),((x-7)*S,(y+8*s)*S),((x+5)*S,(y-8*s)*S),((x+11)*S,(y-8*s)*S)],fill=c,width=w,joint='curve');pol(d,x+10,y-8*s,[(0,-6),(8,0),(0,6)],c)
def boucle(d,x,y,c,un=0):
    w=int(2.6*S);d.arc([(x-14)*S,(y-10)*S,(x+14)*S,(y+10)*S],200,335,fill=c,width=w);d.arc([(x-14)*S,(y-10)*S,(x+14)*S,(y+10)*S],20,155,fill=c,width=w);pol(d,x+13,y-4,[(-7,-1),(6,-2),(1,7)],c);pol(d,x-13,y+4,[(7,1),(-6,2),(-1,-7)],c)
    if un:d.ellipse([(x+7)*S,(y+2)*S,(x+21)*S,(y+16)*S],fill=V);tx(d,x+14,y+8.5,'1',16,W,700)
# ---- métal brossé sombre et violet, creux, gel
def degrade(w,h,a,b):
    a,b=[np.array([int(c[i:i+2],16) for i in(1,3,5)],float) for c in(a,b)];t=np.linspace(0,1,h)[:,None,None];x=a+(b-a)*t+np.random.default_rng(3).uniform(-.6,.6,(h,w,1));return Image.fromarray(np.clip(np.broadcast_to(x,(h,w,3)),0,255).astype('uint8')).convert('RGBA')
def brosse(w,h,amp=7,gr=5):
    n=np.random.default_rng(gr).normal(0,1,(h,w+400));c=np.cumsum(n,1);x=(c[:,240:]-c[:,:-240])[:,:w]/15.5;y=(c[:,40:]-c[:,:-40])[:,:w]/6.3;return (x*.75+y*.4)*amp
def metal(w=1280,h=628,a='#5d5570',m='#3a3448',b='#292433',amp=6):
    q=[np.array([int(c[i:i+2],16) for i in(1,3,5)],float) for c in(a,m,b)];t=np.linspace(0,1,h)[:,None,None];x=np.where(t<.22,q[0]+(q[1]-q[0])*(t/.22),q[1]+(q[2]-q[1])*((t-.22)/.78));x=x+brosse(w,h,amp)[...,None]*np.array([1,.95,1.08]);x[0]+=40;x[1]+=16;x[-1]-=14
    return Image.fromarray(np.clip(x,0,255).astype('uint8')).convert('RGBA')
def poser(bg,f,x=0,y=0,w=1280,h=628):
    im=toile(w,h);f(ImageDraw.Draw(im));im=im.resize((w,h),Image.LANCZOS);bg.alpha_composite(im,(x,y))
def creux(d,b,r,c='#0d0b13'):
    x0,y0,x1,y1=b;rr(d,(x0-1,y0-1,x1+1,y1+2),r+1,fill='#766d8c');rr(d,(x0-1.5,y0-1.5,x1+1.5,y1+.6),r+1,fill='#0a080e');rr(d,(x0,y0+1.5,x1,y1),r,fill=c)
def gel(w,h,on=0,r=None,ec=1):
    if not METAL:
        o=toile(w,h);rr(ImageDraw.Draw(o),(1,1,w-1,h-1),min(12,h/2-1),fill=D if on else F2,outline=V if on else (36,29,20,120) if MONO else None,width=1.5);return o
    """bouton bombé : métal au repos, gel violet quand il est actif"""
    r=min(13,h/2-1) if r is None else r;H,WW=int(h*ec*2),int(w*ec*2);y=np.linspace(0,1,H)[:,None,None];q=[np.array(c,float) for c in(((205,170,255),(150,92,250),(98,48,196),(150,105,240)) if on else ((130,126,140),(86,82,96),(60,57,69),(82,78,92)))]
    x=np.where(y<.48,q[0]+(q[1]-q[0])*(y/.48),q[2]+(q[3]-q[2])*((y-.48)/.52))
    if not on:x=x+brosse(WW,H,4,8)[...,None]
    im=Image.fromarray(np.clip(np.broadcast_to(x,(H,WW,3)),0,255).astype('uint8')).convert('RGBA').resize((int(w*S),int(h*S)),Image.BICUBIC);m=Image.new('L',im.size,0);ImageDraw.Draw(m).rounded_rectangle([1.5*S,1.5*S,(w-1.5)*S,(h-2)*S],r*S,fill=255);o=toile(w,h);d=ImageDraw.Draw(o);rr(d,(.5,1.5,w-.5,h-.2),r+1,fill=(150,140,175,120));rr(d,(.5,.5,w-.5,h-1.2),r+1,fill='#16121d');o.paste(im,(0,0),m);rr(ImageDraw.Draw(o),(2.4,2.4,w-2.4,h-3),r-1,outline=(255,255,255,70 if on else 38),width=1);return o
# ---- une seule charte pour tous les écrans : le corps du modèle, et des écrans au même cadre, au même en-tête, aux mêmes marges
GA,DR,PL=(12,8,804,620),(816,8,1268,620),(12,8,1268,620) # écran de gauche, écran de droite, pleine largeur
FI='#241d14' if MONO else '#2b2833' # filets
metal().convert('RGB').save(f'{OUT}/metal.png')
def ecran(n,pans,f=None,trou=0):
    """cadre noir arrondi, filet d'en-tête à 67 ; en monochrome l'intérieur est transparent, la teinte du modèle passe dessous"""
    im=toile(1280,628);d=ImageDraw.Draw(im)
    for(x0,y0,x1,y1),t in pans:
        rr(d,(x0-.8,y0,x1+.8,y1+1.4),20.5,fill=(255,255,255,40));rr(d,(x0,y0,x1,y1),20,fill='#08080a');rr(d,(x0+8,y0+8,x1-8,y1-8),12,fill=(0,0,0,0) if MONO or trou else N)
        if MONO and not trou:
            z=np.zeros((628,1280,4),'uint8');yy,xx=np.mgrid[0:628,0:1280];b_=np.minimum(np.minimum(xx-x0-8,x1-8-xx),np.minimum(yy-y0-8,y1-8-yy));z[...,3]=np.clip(1-b_/26,0,1)**2*60*(b_>=0);im.alpha_composite(Image.fromarray(z).resize(im.size,Image.BICUBIC))
        d=ImageDraw.Draw(im)
        if not trou:d.line([((x0+8)*S,67*S),((x1-8)*S,67*S)],fill=FI,width=int((2 if MONO else 1)*S))
        if t:tx(d,x0+(58 if x0<20 else 24),41,t,30,'#F0F0F0' if trou else W,700,'lm')
    if f:f(d)
    fin(im.crop((0,0,816*S,628*S)) if n=='p1' else im,f'{n}.png')
Image.fromarray(np.concatenate([np.full((16,16,3),c,'uint8') for c in [(195,205,185)]*3+[(216,96,44)]*2+[(0,0,0)]*9])).save(f'{OUT}/lcd.png')
ecran('p1',[(GA,'')]);ecran('p8',[(PL,'Apparence')]);ecran('p4',[(PL,'Visuels')],trou=1)
ecran('p2',[(PL,'Pochettes')],lambda d:rr(d,(20,531,1260,532),0,fill=FI))
# bibliothèque
CX=lambda j:212+348*j
def f3(d):
    v=lambda x,a,b_:d.line([(x*S,a*S),(x*S,b_*S)],fill=FI,width=S);h=lambda y,a,b_:d.line([(a*S,y*S),(b_*S,y*S)],fill=FI,width=S)
    v(205,68,612);h(292,205,1260);v(555,68,292);v(903,68,292);h(322,205,1260);h(98,205,1260);h(322,20,205)
    for i,t in enumerate(('GENRES','ARTISTES','ALBUMS')):tx(d,CX(i)+16,83,t,21,MU,600,'lm')
    for x,t,a in((228,'TITRE','lm'),(672,'DURÉE','rm'),(698,'ARTISTE','lm'),(958,'ALBUM','lm')):tx(d,x,307,t,21,MU,600,a)
ecran('p3',[(PL,'Bibliothèque')],f3)
# son
SX=lambda i:84+134*i
def f5(d):
    for i,t in enumerate(('60','250','1k','4k','12k')):tx(d,SX(i)+32,442,t,24,L,600)
    for y,t in((126,'+12'),(268,'0'),(410,'-12')):tx(d,772,y,t,20,MU,400,'rm')
    tx(d,840,98,'Vitesse',24,W,600,'lm');tx(d,840,324,'Minuterie de veille',24,W,600,'lm')
    for y in(176,296,470):rr(d,(824,y,1260,y+1),0,fill=FI)
ecran('p5',[(GA,'Son'),(DR,'Lecture')],f5)
# les pads : même disposition que sur la machine, pad 1 en bas à gauche
PX,PY,PW,PH=30,77,190,132;tp=lambda on:gel(PW-8,PH-8,on,12);to=tp(0)
def f7(d):
    for y,t in((154,'Intensité'),(248,'Durée effet'),(342,'Dosage')):tx(d,840,y,t,24,W,600,'lm')
ecran('p7',[(GA,'Effets'),(DR,'')],f7);b=Image.open(f'{OUT}/p7.png')
for i in range(16):
    x,y=PX+PW*(i%4),PY+PH*(3-i//4);im=to.copy();d=ImageDraw.Draw(im);tx(d,18,18,str(i+1),20,'#D8D2EA' if METAL else MU,700);b.alpha_composite(im.resize((PW-8,PH-8),Image.LANCZOS),(x,y))
b.save(f'{OUT}/p7.png');fin(tp(1),'pad_on.png')
# ---- molette (460 x 460)
R=460
def molette_nuit():
    im=toile(R,R);d=ImageDraw.Draw(im);c=R/2
    d.ellipse([4*S,4*S,(R-4)*S,(R-4)*S],fill='#121018',outline='#37323f',width=int(1.6*S));d.ellipse([(c-78)*S,(c-78)*S,(c+78)*S,(c+78)*S],fill=K,outline='#3d3747',width=int(1.6*S))
    L='#D1D0EA';tx(d,c,54,'MENU',30,L,700);suiv(d,c-176,c,L,1.15,-1);suiv(d,c+176,c,L,1.15);lire(d,c-13,R-54,L,.95);pause(d,c+17,R-54,L,.95);fin(im,'molette.png')
def molette():
    c=R/2;Y,X=np.mgrid[0:R*2,0:R*2]/2-c+.25;ra=np.hypot(X,Y);an=np.arctan2(X,-Y);rg=np.random.default_rng(9);fi=np.interp(ra,np.linspace(0,c+2,900),np.convolve(rg.normal(0,1,900),np.ones(3)/3,'same'))
    k=.5+.5*np.cos(2*(an-.62));k=k**1.5;v=62+74*k+16*np.cos(4*an+.4)+fi*5+12*(1-ra/c);o=np.zeros((R*2,R*2,4),'uint8');o[...,:3]=np.clip(v[...,None]*np.array([.93,.86,1.1]),0,255);o[...,3]=np.clip((c-6-ra)*2,0,1)*255
    im=toile(R,R);d=ImageDraw.Draw(im);d.ellipse([2*S,2*S,(R-2)*S,(R-2)*S],fill='#0c0a11');d.ellipse([4.5*S,5.5*S,(R-4.5)*S,(R-3)*S],fill='#8a80a2');im.alpha_composite(Image.fromarray(o).resize(im.size,Image.BICUBIC))
    # bouton central creusé
    d=ImageDraw.Draw(im);d.ellipse([(c-83)*S,(c-83)*S,(c+83)*S,(c+83)*S],fill='#0c0a11');d.ellipse([(c-81)*S,(c-80)*S,(c+81)*S,(c+83)*S],fill='#8a80a2');q=np.zeros((324,324,4),'uint8');yy,xx=np.mgrid[0:324,0:324]/2-81+.25;rq=np.hypot(xx,yy);vv=78+yy*.42+brosse(324,324,3,4);q[...,:3]=np.clip(vv[...,None]*np.array([.93,.86,1.1]),0,255);q[...,3]=np.clip((80-rq)*2,0,1)*255;im.alpha_composite(Image.fromarray(q).resize((162*S,162*S),Image.BICUBIC),(int((c-81)*S),int((c-81)*S)));d=ImageDraw.Draw(im)
    for dy,L_ in((1.6,'#1a1622'),(0,'#F4F1FF')):tx(d,c,54+dy,'MENU',30,L_,700);suiv(d,c-176,c+dy,L_,1.15,-1);suiv(d,c+176,c+dy,L_,1.15);lire(d,c-13,R-54+dy,L_,.95);pause(d,c+17,R-54+dy,L_,.95)
    fin(im,'molette.png')
    # halo quand ça joue
    im=toile(R,R);d=ImageDraw.Draw(im);d.ellipse([6*S,6*S,(R-6)*S,(R-6)*S],outline=(155,99,255,255),width=int(5*S));im=im.resize((R,R),Image.LANCZOS);fl=im.filter(ImageFilter.GaussianBlur(9));fl.alpha_composite(im.filter(ImageFilter.GaussianBlur(1)));fl.save(f'{OUT}/halo.png')
    # reflet qui suit le doigt
    y,x=np.mgrid[0:R//2,0:R//2]*2-c+1;r=np.hypot(x,y);fr=[]
    for i in range(25):
        a=np.degrees(np.arctan2(x,-y))-i*15;a=(a+180)%360-180;m=np.clip(1-np.abs(a)/34,0,1)**1.5*np.clip((r-86)/12,0,1)*np.clip((222-r)/9,0,1)*(165 if i<24 else 0);o=np.zeros((R//2,R//2,4),'uint8');o[...,:3]=(176,128,255);o[...,3]=m;fr.append(o)
    Image.fromarray(np.concatenate(fr)).save(f'{OUT}/doigt.png')
    im=toile(156,156);d=ImageDraw.Draw(im);d.ellipse([2*S,2*S,154*S,154*S],fill=(155,99,255,90));fin(im,'ok_on.png')
    for n,w,h in(('app_m',150,82),('app_c',82,150)):im=toile(w,h);rr(ImageDraw.Draw(im),(6,6,w-6,h-6),34,fill=(155,99,255,70));fin(im,n+'.png')
molette_nuit();MOL=[Image.open(f'{OUT}/molette.png').convert('RGBA')];molette();MOL.append(Image.open(f'{OUT}/molette.png').convert('RGBA'))
if not METAL:molette_nuit()
def vide(n,w,h,k=1):Image.new('RGBA',(w,h*k),(0,0,0,0)).save(f'{OUT}/{n}')
vide('vide.png',8,8);vide('vide2.png',8,16)
# ---- modèles par année : mêmes coloris que l'appli du téléphone
SK=[('Nocturne · 2026',None)]+[('Craie · 2001',c) for c in('#f1f0ea','#e3e8ea','#ece3d2')]+[('Braise · 2003',c) for c in('#eceae4','#2b2b2e')]+[('Nacre · 2005',c) for c in('#f4f4f1','#19191b','#b7323a','#cfd9dc')]+[('Graphite · 2007',c) for c in('#55585c','#b9bdc0','#2f4b63','#6a4046','#3f5a48')]+[('Métal brossé',None)]
def modeles():
    corps,roues=[np.asarray(degrade(1280,628,'#222126','#17161a').convert('RGB').resize((320,157),Image.BICUBIC))],[];c=R/2;Y,X=np.mgrid[0:R*2,0:R*2]/2-c+.25;ra=np.hypot(X,Y);hx=lambda v:'#%02x%02x%02x'%tuple(int(x) for x in np.clip(v,0,255));y,x=np.mgrid[0:157,0:320];u,v=x/319,y/156
    for k_,(n,t) in enumerate(SK[1:15]):
        q=np.array([int(t[i:i+2],16) for i in(1,3,5)],float);cl=q@[.3,.59,.11]>140;gr=n[0]=='G';mix=lambda a,k:hx(q*(1-k)+a*k)
        f=1+.17*np.clip(1-(u+v*.2)/.45,0,1)-.22*np.clip((u+v*.2-.65)/.5,0,1)+np.random.default_rng(2).normal(0,.012,(1,320)) if gr else 1.03-.1*v
        corps.append(np.clip(q*f[...,None]+(0 if gr or cl else 10*(1-v)[...,None])+np.random.default_rng(1).uniform(-.5,.5,(157,320,1)),0,255).astype('uint8'))
        im=toile(R,R);d=ImageDraw.Draw(im);E=lambda a,**k:d.ellipse([(c-a)*S,(c-a)*S,(c+a)*S,(c+a)*S],**k);lg='#8a9097'
        if n[0]=='C': # 2001 : anneau de touches autour d'une roue mécanique
            E(c-4,fill=mix(255,.25),outline=mix(0,.22),width=int(1.4*S));E(161,fill=mix(0,.045),outline=mix(0,.24),width=int(1.4*S))
            for a in(45,135,225,315):p,o=math.sin(math.radians(a)),-math.cos(math.radians(a));d.line([((c+p*(c-6))*S,(c+o*(c-6))*S),((c+p*162)*S,(c+o*162)*S)],fill=mix(0,.24),width=int(3*S))
        elif gr:E(c-4,fill='#1d1e20',outline='#0b0b0c',width=int(1.5*S));lg='#e9e9e6'
        else:
            E(c-4,fill=mix(255,.46) if cl else mix(255,.13) if q.max()<80 else '#f0efec',outline=mix(0,.2),width=int(1.4*S))
            if q.max()<80:lg='#d9d9dc'
        def modele(k,al,m):
            o=np.zeros((R*2,R*2,4),'uint8');o[...,:3]=np.where(k>0,255,0)[...,None];o[...,3]=np.abs(k)*al*m;im.alpha_composite(Image.fromarray(o).resize(im.size,Image.BICUBIC))
        modele(np.clip(-(X*.35+Y)/c,-1,1),16 if gr else 22,np.clip((c-5-ra)*2,0,1)*np.clip((ra-80)*2,0,1));d=ImageDraw.Draw(im);E(80,fill=mix(0,.28));E(78.5,fill=hx(q));modele(np.clip(Y/78,-1,1),30,np.clip((78-ra)*2,0,1));d=ImageDraw.Draw(im)
        if n[0]!='B':
            p,g_,h_=(36,193,22) if n[0]=='C' else (54,176,30);tx(d,c,p,'MENU',h_,lg,700);suiv(d,c-g_,c,lg,.95 if n[0]=='C' else 1.1,-1);suiv(d,c+g_,c,lg,.95 if n[0]=='C' else 1.1);lire(d,c-13,R-p,lg,.85);pause(d,c+17,R-p,lg,.85)
        else:      # 2003 : les quatre touches passent au-dessus de la roue
            rg=toile(R,64);e=ImageDraw.Draw(rg);co='#d8602c'
            for i in range(4):
                a=c+(i-1.5)*92;e.ellipse([(a-30)*S,2*S,(a+30)*S,62*S],fill=mix(255,.3 if cl else .1),outline=mix(0,.25),width=int(1.4*S))
                if i in(0,3):suiv(e,a,32,co,.95,-1 if i==0 else 1)
                elif i==1:tx(e,a,31,'MENU',19,co,700)
                else:lire(e,a-8,32,co,.75);pause(e,a+13,32,co,.75)
            fin(rg,f'rang{k_-3}.png')
        roues.append(np.asarray(im.resize((R,R),Image.LANCZOS)))
    Image.fromarray(np.concatenate(corps+corps[:1])).save(f'{OUT}/corps.png');Image.fromarray(np.concatenate(roues)).save(f'{OUT}/roues.png')
modeles()
# ---- surbrillances
def lum(n,w,h,r=7):
    if not METAL:im=toile(w,h);d=ImageDraw.Draw(im);rr(d,(.5,.5,w-.5,h-.5),4 if MONO else r,fill=D,outline=V if MONO else None,width=1.4);rr(d,(0,8,4.5,h-8),2,fill=V);fin(im,n);return
    y=np.linspace(0,1,int(h*S))[:,None,None];q=[np.array(c,float) for c in((158,108,246),(112,62,206),(92,46,182),(116,70,210))];x=np.where(y<.5,q[0]+(q[1]-q[0])*y*2,q[2]+(q[3]-q[2])*(y*2-1));im=Image.fromarray(np.broadcast_to(x,(int(h*S),int(w*S),3)).astype('uint8')).convert('RGBA');m=Image.new('L',im.size,0);ImageDraw.Draw(m).rounded_rectangle([0,0,w*S-1,h*S-1],r*S,fill=255);im.putalpha(m);rr(ImageDraw.Draw(im),(.6,.6,w-.6,h-.6),r,outline=(210,180,255,110),width=1);fin(im,n)
lum('li_pleine.png',728,62);lum('li_div.png',392,62);lum('li_col.png',300,46,6);lum('li_tab.png',996,47,6);lum('li_src.png',176,47,6);lum('li_carte.png',540,46,6);lum('li_rech.png',752,56)
def cadre(n,w,h,r=6):im=toile(w,h);rr(ImageDraw.Draw(im),(1.2,1.2,w-1.2,h-1.2),r,outline=W,width=2.4);fin(im,n)

cadre('cu_src.png',176,47);cadre('cu_col.png',300,46);cadre('cu_tab.png',996,47)
# ---- ascenseurs : 41 images d'un curseur
def asc(n,w,h,t):
    fr=41;im=Image.new('RGBA',(w*S,h*fr*S),(0,0,0,0));d=ImageDraw.Draw(im)
    for i in range(fr):
        y=i*h;rr(d,(w/2-3,y+2,w/2+3,y+h-2),3,fill=(36,29,20,60) if MONO else '#25222e');p=(1-i/(fr-1))*(h-4-t);rr(d,(w/2-4.5,y+2+p,w/2+4.5,y+2+p+t),4.5,fill=V)
    fin(im,n)
asc('asc_l.png',40,264,44);asc('asc_c.png',40,190,46);asc('asc_t.png',40,286,56)
# ---- boutons
def btn(n,w,h,f,on=0,plat=0):
    im=gel(w,h,on) if not plat or on else toile(w,h);d=ImageDraw.Draw(im)
    f(d,w/2,h/2,W if on else L);return fin(im,n)
def paire(n,w,h,f,g=None,plat=0):btn(n+'0.png',w,h,f,0,plat);btn(n+'1.png',w,h,g or f,1,plat)
paire('fav',92,66,lambda d,x,y,c:etoile(d,x,y+1,17,0,c),lambda d,x,y,c:etoile(d,x,y+1,17,1,c));paire('ale',92,66,alea)
im=Image.new('RGBA',(92*S,66*3*S),(0,0,0,0))
for i in range(3):im.paste(gel(92,66,i>0),(0,66*i*S));d=ImageDraw.Draw(im);boucle(d,46,66*i+33,W if i else L,i==2)
fin(im,'rep.png')
for n,w,h in(('t',56,56),('tf',78,64)):
    btn(n+'_prec.png',w,h,lambda d,x,y,c:suiv(d,x,y,c,1,-1),0,0);btn(n+'_suiv.png',w,h,lambda d,x,y,c:suiv(d,x,y,c,1),0,0);btn(n+'_lire.png',w,h,lambda d,x,y,c:lire(d,x,y,c,1.3),0,0);btn(n+'_pause.png',w,h,lambda d,x,y,c:pause(d,x,y,c,1.2),0,0)
btn('plus.png',58,44,lambda d,x,y,c:(d.line([((x-9)*S,y*S),((x+9)*S,y*S)],fill=c,width=3*S),d.line([(x*S,(y-9)*S),(x*S,(y+9)*S)],fill=c,width=3*S)));btn('fermer.png',56,56,lambda d,x,y,c:[d.line([((x-9)*S,(y-9*a)*S),((x+9)*S,(y+9*a)*S)],fill=c,width=3*S) for a in(-1,1)],0,1)
paire('titres',150,60,lambda d,x,y,c:tx(d,x,y-1,'Titres',26,c))
for i in range(9):
    t=['Neutre','Basses','Aigus','Rock','Électro','Voix','Sourire','Nuit','Perso'][i];paire(f'eq{i}_',144 if i<5 else 182,58,lambda d,x,y,c:tx(d,x,y-1,t,25,c))
for i,t in enumerate(('Non','15 min','30 min','1 heure','Fin du titre')):paire(f've{i}_',130 if i<3 else 198,54,lambda d,x,y,c:tx(d,x,y-1,t,22,c))
def bascule(n,t,w):
    for on in(0,1):
        im=toile(w,56);d=ImageDraw.Draw(im);rr(d,(0,12,58,44),16,fill=V if on else G);x=42 if on else 16;d.ellipse([(x-12)*S,16*S,(x+12)*S,40*S],fill='#F0F0F0');tx(d,72,27,t,25,W if on else L,600,'lm');fin(im,f'{n}{on}.png')
bascule('suivre','PLAY et STOP de la MPC',404);bascule('pads','Pads actifs',404)
btn('scan.png',404,56,lambda d,x,y,c:tx(d,x,y-1,'Relire le disque',24,c));btn('scan1.png',404,56,lambda d,x,y,c:tx(d,x,y-1,'Lecture…',24,c),1)
for i in range(4):paire(f'bq{i}_',95,58,lambda d,x,y,c:tx(d,x,y-1,'ABCD'[i],32,c,700))
for i,t in enumerate(('÷4','÷2','x1','x2','x4')):paire(f'du{i}_',76,54,lambda d,x,y,c:tx(d,x,y-1,t,25,c,700))
for n,t,w in(('ver','VERROU',198),('tap','TAP',198),('cou','TOUT COUPER',198)):paire(n,w,80,lambda d,x,y,c:tx(d,x,y-1,t,25,c,700))
btn('ep_lire.png',198,80,lambda d,x,y,c:lire(d,x,y,c,1.3));btn('ep_pause.png',198,80,lambda d,x,y,c:pause(d,x,y,c,1.3),1)
q=np.zeros((20*512,20,3),'uint8')
for k in range(512):q[k*20:k*20+20]=[(k>>6)*255//7,(k>>3&7)*255//7,(k&7)*255//7]
Image.fromarray(q).save('/tmp/mos_vieux.png')
def apercu():
    import re
    n=lambda f:[int(x) for x in re.findall(r'-?\d+',open(ICI+'/src/'+f).read().split('=',1)[1])]
    t=np.array(n('teintes.inc')).reshape(64,2);p=np.zeros((1024*12,12,3),'uint8')
    for k in range(64):
        for y in range(16):p[(k*16+y)*12:(k*16+y+1)*12]=Image.new('YCbCr',(1,1),(y*17,int(t[k][0]),int(t[k][1]))).convert('RGB').getpixel((0,0))
    Image.fromarray(p).save(f'{OUT}/mos.png');z=1-abs(np.arange(12)-5.5)/6;a=np.tile((np.outer(z,z)*255).astype('uint8'),(1024,1));Image.fromarray(np.dstack([p,a])).save(f'{OUT}/mou.png')
    m=np.array(n('motifs.inc'),'float32').reshape(512,10,10);q=np.zeros((512*20,20,4),'uint8')
    for k in range(512):
        z=np.asarray(Image.fromarray(np.pad(m[k],1,mode='edge')).resize((24,24),Image.BICUBIC))[2:22,2:22];q[k*20:k*20+20,:,:3]=np.where(z>0,255,0)[...,None];q[k*20:k*20+20,:,3]=np.clip(abs(z)*255/128,0,255)
    Image.fromarray(q).save(f'{OUT}/motifs.png')
apercu()
# clavier
for i in range(29):
    t='ABCDEFGHIJKLMNOPQRSTUVWXYZ'[i] if i<26 else ('espace','effacer','vider')[i-26];w=146 if i==26 else 71
    paire(f'cl{i}_',w,90,lambda d,x,y,c:tx(d,x,y-2,t,34 if i<26 else 20,c))
# sidebar, icônes de tête
im=toile(26,26);lire(ImageDraw.Draw(im),12,13,V,.8);fin(im,'e_lire.png');im=toile(26,26);pause(ImageDraw.Draw(im),13,13,V,.8);fin(im,'e_pause.png')
im=toile(26,30);d=ImageDraw.Draw(im);d.line([(8*S,6*S),(18*S,15*S),(8*S,24*S)],fill=MU,width=int(2.6*S),joint='curve');fin(im,'chev.png')
im=toile(34,30);d=ImageDraw.Draw(im);pol(d,0,0,[(4,11),(10,11),(18,4),(18,26),(10,19),(4,19)],MU);d.arc([14*S,7*S,28*S,23*S],-55,55,fill=MU,width=int(2.4*S));fin(im,'volume.png')
im=toile(742,44);rr(ImageDraw.Draw(im),(1,1,741,43),10,outline=V,width=2);fin(im,'cadre.png')
im=toile(560,456);d=ImageDraw.Draw(im);rr(d,(1,1,559,455),14,fill='#E4E2D2' if MONO else '#15131b',outline=V,width=2);dt='#BDB9A4' if MONO else D;rr(d,(2,2,558,64),13,fill=dt);rr(d,(2,48,558,64),0,fill=dt);fin(im,'carte.png')
im=toile(1000,54);d=ImageDraw.Draw(im);rr(d,(280,2,720,52),25,fill=D,outline=V,width=1.5);tx(d,500,26,'Touche l’écran pour animer',26,W);fin(im,'inviter.png')
# ---- visuels : les scènes de l'appli Molette, prises en boucles de 8 temps (art/visuels)
for i in range(8):shutil.copy(f'{ICI}/art/visuels/v{i}.png',f'{OUT}/v{i}.png')
def eclat():
    y,x=np.mgrid[0:157,0:320];r=np.hypot((x-159.5)/160,(y-78)/92);o=[]
    for i in range(16):v=(i/15)**1.4;a=np.clip(1-r,0,1)**1.8*120*v;q=np.zeros((157,320,4),'uint8');q[...,:3]=(214,190,255);q[...,3]=a;o.append(q)
    Image.fromarray(np.concatenate(o)).save(f'{OUT}/eclat.png')
    v=np.zeros((190,1244,4),'uint8');v[...,3]=(np.linspace(0,1,190)[:,None]**.8*225).astype('uint8');Image.fromarray(v).save(f'{OUT}/voile.png');Image.fromarray(v[::-1][:,:]).resize((1244,80)).save(f'{OUT}/voile_h.png')
eclat()
for i in range(8):
    b_=Image.open(f'{ICI}/art/visuels/t{i}.png').convert('RGBA').resize((92*S,46*S),Image.LANCZOS)
    for on in(0,1):
        im=toile(100,54);rr(ImageDraw.Draw(im),(0,0,100,54),8,fill='#C9A6FF' if on else '#5a5169');m=Image.new('L',b_.size,0);ImageDraw.Draw(m).rounded_rectangle((0,0,b_.width-1,b_.height-1),6*S,fill=255);im.paste(b_,(4*S,4*S),m);fin(im,f'sc{i}_{on}.png')
paire('auto',206,54,lambda d,x,y,c:tx(d,x,y-1,'Auto',25,c));paire('spp',70,50,lambda d,x,y,c:d.line([((x+7)*S,(y-11)*S),((x-6)*S,y*S),((x+7)*S,(y+11)*S)],fill=c,width=int(4*S),joint='curve'));paire('sps',70,50,lambda d,x,y,c:d.line([((x-7)*S,(y-11)*S),((x+6)*S,y*S),((x-7)*S,(y+11)*S)],fill=c,width=int(4*S),joint='curve'));paire('lum',206,54,lambda d,x,y,c:tx(d,x,y-1,'Pads lumineux',24,c))
# ---- planches de pochettes : 8 pochettes génériques, le reste est rempli par le plugin avec les vraies
def generiques():
    C=256;o=[];SS=240*4//200
    for i in range(8):
        im=Image.new('RGB',(240*4,240*4),['#171420','#241537','#1d1a26','#2d1a46','#141219','#33204d','#1a1722','#26163b'][i]);d=ImageDraw.Draw(im);c=['#9B63FF','#D1D0EA','#7a4bd0','#b48cff'][i%4];SS=4;q=lambda *v:[a*SS for a in v]
        if i==0:
            for r in range(20,150,16):d.ellipse(q(120-r,120-r,120+r,120+r),outline=c,width=3*SS)
        if i==1:d.ellipse(q(50,50,190,190),fill=c);d.ellipse(q(82,36,214,168),fill='#241537')
        if i==2:
            for k in range(9):h=30+(k*73%120);d.rectangle(q(26+k*21,206-h,38+k*21,206),fill=c)
        if i==3:
            for k in range(8):d.line([(x*SS,(40+k*22+12*math.sin(x/28+k*.7))*SS) for x in range(0,241,3)],fill=c,width=4*SS)
        if i==4:d.polygon(q(120,40,206,196,34,196),outline=c,width=6*SS);d.ellipse(q(98,130,142,174),fill=c)
        if i==5:
            for a in range(7):
                for b_ in range(7):r=4+7*abs(math.sin(a*.9+b_*.6));d.ellipse(q(36+a*28-r,36+b_*28-r,36+a*28+r,36+b_*28+r),fill=c)
        if i==6:d.rectangle(q(0,120,240,122),fill=c);d.pieslice(q(50,50,190,190),180,360,fill=c)
        if i==7:
            for k in range(6):d.rectangle(q(28+k*15,28+k*15,212-k*15,212-k*15),outline=c,width=3*SS)
        o.append(im.resize((C,C),Image.LANCZOS))
    return o
g=generiques()
for b_ in(0,1):
    pl=Image.new('RGB',(256,256*45),'#050507')
    for i in range(45):pl.paste(g[(45*b_+i)%8],(0,256*i))
    pl.save(f'{OUT}/pochettes_{"ab"[b_]}.png')
# les vues de côté et le reflet sont faits par le code du plugin lui-même (outils/planches.cpp)
os.makedirs('/tmp/pl',exist_ok=True);os.system(f'cd {ICI}/src && g++ -std=c++17 -O2 -w -I. ../outils/planches.cpp libs.cpp -o /tmp/planches && /tmp/planches {OUT}')
# ================================================================ écran
def ent(nom,typ,data,b,c=(),foc='No',vis='Always',rem=()):
    q={"version":2 if c else 1,"acceptsHWFocus":foc,"showWhenDataModelInvalid":"Show","whenVisible":vis,"boundsType":"Absolute","bounds":' '.join(f'{x:g}' for x in b)}
    if c:q["additionalInvalidatingHandles"]=list(c)
    return{"version":2,"componentData":{"version":1,"name":nom,"type":typ,"data":data},"handle remapping":{"version":1,"map":[{"key":a,"value":z} for a,z in rem]},"bounds":q}
def img(f,b,c=()):return ent(f[:-4],'Image',{"version":2,"imageType":"Regular","colour":"0","image":f},b,c)
def film(f,k,h,b,c=()):return ent(f[:-4],'Image',{"version":2,"imageType":"FilmStrip","colour":"0","image":f,"numFrames":k,"handleName":h},b,c)
def lab(h,b,ht=26,col=W,st='SemiBold',j='left',c=(),t=None):
    d={"version":1,"textStyle":{"version":1,"font":{"version":1,"name":"Titillium Web","style":st,"height":float(ht)},"colour":'ff'+col[1:].lower(),"justification":f"{j} verticallyCentred","case":"Original"},"type":"Text" if t else "Value","handleName":h}
    if t:d["text"]=tt(t)
    return ent('texte','Label',d,b,c)
def bou(on,off,h,b,c=(),i=1,g=1,nom='bouton'):return ent(nom,'Button',{"version":2,"onImage":on,"offImage":off,"buttonId":i,"numButtonsInGroup":g,"handleName":h,"gestureBehaviour":"Instant"},b,c)
def cmd(i,b,c=(),on='vide.png',off='vide.png'):return bou(on,off,P('CMD'),b,c,i,64,f'commande {i}')
def kno(f,k,h,b,c=(),s='Vertical',foc='No'):return ent(f[:-4],'Knob',{"version":3,"knobType":"FilmStrip","filmStrip":f,"numFrames":k,"invert":False,"dragOrientation":s,"handleName":h},b,c,foc)
def sli(h,b,c=(),d='Horizontal',bi=False,bg='2a2733'):return ent('reglette','Slider',{"version":2,"sliderType":"ColourBar","direction":d,"backgroundColour":"ff"+bg,"outlineColour":"ff"+bg,"valueColour":"ff9b63ff","isBipolar":bi,"handleName":h},b,c)
def si(n,i,k,j=0):return f'IndexedEnabling/{i}/{k}/{P(n,j)}'
def entre(n,a,b,k,j=0):return f'RangedEnabling/{a}/{b}/{k}/{P(n,j)}'
CID=dict(menu=0,prec=1,suiv=2,ok=3,play=4,lig=5,plus=13,fav=14,ale=15,rep=16,flow=17,centre=25,carte=26,ferme=34,g=35,tab=50,src=57,scan=62)
FOY={'DEF':'ENT','FNO':'ENF','BNO':'ENB','CRV':'ENV','FXI':'FXV','VOL':'JOU','SKN':'JOU'}
def foyer(cible,b):return ent('defilement','foyer'+cible,{"version":1,"handleName":"Data"},b,(),'Yes',rem=[('Data',P(cible))])
def grande(h,b,c=()):
    """une pochette nette : deux planches de 45, le deuxième paramètre dit laquelle"""
    return [film(f'pochettes_{"ab"[k]}.png',45,P(h),b,list(c)+[si(h[:-1]+'B',k,3)]) for k in(0,1)]
def mosaique(n,act,x,y,p,c=()):return [film(f,k,P(q,16*j+i),(x+p*i-m,y+p*j-m,p+2*m,p+2*m),list(c)+[si(act,1,2)]) for f,k,q,m in(('mos.png',1024,n,0),('mou.png',1024,n,p//2),('motifs.png',512,n+'M',0)) for j in range(16) for i in range(16)]
E=lambda i:si('ECR',i,8)
# 1. la molette
SKR=entre('SKN',1,14,16)
def fond(n,pans,mono=1):
    """fond commun : corps du modèle, teinte LCD sous chaque écran, puis le cadre"""
    o=[film('corps.png',16,P('SKN'),(0,0,1280,628)),img('metal.png',(0,0,1280,628),[si('SKN',15,16)])]
    if mono:o+=[film('lcd.png',14,P('SKF'),(a+6,b_+6,c_-a-12,d_-b_-12),[si('LCD',1,2)]) for a,b_,c_,d_ in pans]
    return o+[img(n+'.png',(0,0,816 if n=='p1' else 1280,628))]
t1=fond('p1',[GA])+[foyer('DEF',(20,16,776,596)),img('e_lire.png',(34,29,26,26),[si('JOU',1,2)]),lab(P('TIT'),(70,18,480,48),30,W,'Bold'),lab(P('CPT'),(560,18,166,48),24,MU,'Regular','right'),
 img('plus.png',(732,20,58,44),[E(1)]),cmd(CID['plus'],(728,16,68,52),[E(1)]),img('plus.png',(732,20,58,44),[E(4)]),cmd(CID['plus'],(728,16,68,52),[E(4)])]
for i in range(8):
    y=74+66*i;s=si('SELI',i,9)
    t1+=[img('li_div.png',(28,y,392,62),[E(0),s]),lab(P('RL',i),(48,y,286,62),30,W,c=[E(0)]),lab(P('RR',i),(300,y,86,62),22,MU,'Regular','right',[E(0)]),img('chev.png',(388,y+16,26,30),[E(0),s]),
     img('li_pleine.png',(28,y,728,62),[E(1),s]),lab(P('RL',i),(48,y,480,62),28,W,c=[E(1)]),lab(P('RR',i),(500,y,238,62),23,MU,'Regular','right',[E(1)]),
     img('li_pleine.png',(28,y,728,62),[E(2),s]),film('mini.png',91,P('CR',i),(36,y+4,54,54),[E(2),entre('CR',0,89,91,i)]),lab(P('RL',i),(106,y+2,620,34),27,W,c=[E(2)]),lab(P('RR',i),(106,y+32,620,28),22,MU,'Regular',c=[E(2)])]
t1+=grande('PVF',(432,74,356,356),[E(0)])+[film('reflet.png',91,P('PVC'),(432,432,356,110),[E(0)])]
t1+=[kno('asc_l.png',41,P('ASC'),(754,74,40,528),[entre('ECR',1,2,8)])]
t1+=grande('CNF',(40,86,320,320),[E(3)])+[film('reflet.png',91,P('CNP'),(40,407,320,90),[E(3)])]+mosaique('MP','MZP',40,86,20,[E(3)])
t1+=[lab(P('N1'),(380,84,404,46),35,W,'Bold',c=[E(3)]),lab(P('N2'),(380,126,404,46),35,W,'Bold',c=[E(3)]),lab(P('NAR'),(380,180,404,38),28,L,c=[E(3)]),lab(P('NAL'),(380,218,404,34),24,MU,'Regular',c=[E(3)]),lab(P('NRG'),(380,252,404,32),22,MU,'Regular',c=[E(3)]),
 bou('fav1.png','fav0.png',P('FAV'),(380,322,92,66),[E(3)]),bou('ale1.png','ale0.png',P('ALE'),(484,322,92,66),[E(3)]),film('rep.png',3,P('REP'),(588,322,92,66),[E(3)]),cmd(CID['rep'],(588,322,92,66),[E(3)]),
 img('cadre.png',(33,486,742,44),[E(3),si('MOD',1,2)]),img('cadre.png',(33,562,742,44),[E(3),si('MOD',0,2)]),
 sli(P('POS'),(44,490,720,36),[E(3)]),lab(P('T0'),(44,528,140,30),23,L,c=[E(3)]),lab(P('T1'),(624,528,140,30),23,L,j='right',c=[E(3)]),img('volume.png',(44,569,34,30),[E(3)]),sli(P('VOL'),(92,568,590,32),[E(3)]),lab(P('VOL'),(690,564,76,40),23,L,j='right',c=[E(3)])]
for i in range(4):
    y=74+60*i;t1+=[img('li_rech.png',(28,y,752,56),[E(4),si('SELI',i,9)]),lab(P('RL',i),(46,y,430,56),27,W,c=[E(4)]),lab(P('RR',i),(484,y,284,56),22,MU,'Regular','right',[E(4)])]
pos=[(28+75.2*(i%10),322+96*(i//10),71) for i in range(26)]+[(28+75.2*6,514,146),(28+75.2*8,514,71),(28+75.2*9,514,71)]
for i,(x,y,w) in enumerate(pos):t1.append(bou(f'cl{i}_1.png',f'cl{i}_0.png',P('KEY'),(round(x),y,w,90),[E(4)],i,32,f'touche {i}'))
t1+=[lab(P('RL'),(60,230,696,50),34,W,'Bold','horizontallyCentred',[E(5)]),lab(P('RL',1),(60,286,696,40),26,L,'Regular','horizontallyCentred',[E(5)]),lab(P('RL',2),(60,324,696,40),26,L,'Regular','horizontallyCentred',[E(5)])]
for i in range(8):t1+=[cmd(CID['lig']+i,(24,74+66*i,398,64),[E(0)]),cmd(CID['lig']+i,(24,74+66*i,728,64),[entre('ECR',1,2,8)])]
for i in range(4):t1.append(cmd(CID['lig']+i,(24,74+60*i,760,58),[E(4)]))
mx,my=812,84;c=R/2
t1+=[img('halo.png',(mx,my,R,R),[si('JOU',1,2),si('SKN',0,16)]),img('molette.png',(mx,my,R,R)),film('roues.png',14,P('SKF'),(mx,my,R,R),[SKR]),img('rang0.png',(mx,12,R,64),[si('SKN',4,16)]),img('rang1.png',(mx,12,R,64),[si('SKN',5,16)]),
 film('doigt.png',25,P('DOI'),(mx,my,R,R)),
 ent('anneau','XYPad',{"version":1,"xPositionHandle":"ResetOnGestureEnd/"+P('MX'),"yPositionHandle":"ResetOnGestureEnd/"+P('MY'),"image":"vide.png"},(mx,my,R,R)),
 cmd(CID['ok'],(mx+c-78,my+c-78,156,156),(),'ok_on.png')]
BR=entre('SKN',4,5,16);t1+=[cmd(CID[a],(mx+c+(i-1.5)*92-44,8,88,72),[BR]) for i,a in enumerate(('prec','menu','play','suiv'))]
# 2. Cover Flow
def tete(titre=1,x1=1244,x0=560,ic=1):
    """à droite de l'en-tête : le morceau et le temps, partout au même endroit"""
    return ([img('e_lire.png',(34,29,26,26),[si('JOU',1,2)])] if ic else [])+([lab(P('N1'),(x0,18,x1-x0-84,48),24,W,'SemiBold','right'),lab(P('T0'),(x1-78,18,78,48),24,MU,'Regular','right')] if titre else [])
# Cover Flow : quatre phases entre deux albums. Les pochettes de côté sont copiées à leur taille réelle ; seules les deux qui tournent sont étirées.
XC,YC,CT,CL_,PASF,BORD=640,98,256,104,72,142
def pose(u):
    """u = distance au centre, en albums : (planche, x, largeur)"""
    a=abs(u)
    if a>=1:x=XC+(BORD+PASF*(a-1))*(1 if u>0 else -1);return('d' if u>0 else 'g',x if u>0 else x-CL_,CL_)
    w=CT+(CL_-CT)*a;c=(BORD+CL_/2)*a**.9*(1 if u>0 else -1);return('c' if a<=.5 else 'd' if u>0 else 'g',XC+c-w/2,w)
t2=fond('p2',[PL])+[foyer('FNO',(20,16,1240,596))]+tete()
for f in range(4):
    PH_=si('PHA',f,4);l=[]
    for i in range(11):
        u=i-5-f/4;q,x,w=pose(u);x,w=round(x),round(w)
        if x<24 or x+w>1256:continue
        l.append((abs(u),i,q,x,w))
    for a,i,q,x,w in sorted(l,reverse=True):
        for b_ in(0,1):t2.append(film(('pochettes_' if q=='c' else f'cote_{q}_')+'ab'[b_]+'.png',45,P('CF',i),(x,YC,w,CT),[PH_,si('CFB',b_,3,i)]))
        if i in(5,6) and q=='c':t2.append(film('reflet.png',91,P('CRF',i-5),(x,YC+CT+1,w,88),[PH_]))
t2+=[lab(P('FT'),(320,452,640,42),31,W,'Bold','horizontallyCentred'),lab(P('FA'),(320,490,640,30),24,MU,'Regular','horizontallyCentred'),sli(P('FPO'),(330,560,620,26)),
 ent('glisser','XYPad',{"version":1,"xPositionHandle":"ResetOnGestureEnd/"+P('FLX'),"yPositionHandle":"ResetOnGestureEnd/"+P('FLY'),"image":"vide.png"},(20,72,1240,424))]
t2+=mosaique('MF','MZF',XC-CT//2,YC,16,[si('PHA',0,4)])+[img('tf_prec.png',(32,540,78,64)),img('tf_lire.png',(116,540,78,64),[si('JOU',0,2)]),img('tf_pause.png',(116,540,78,64),[si('JOU',1,2)]),img('tf_suiv.png',(200,540,78,64)),cmd(CID['prec'],(28,534,84,76)),cmd(CID['play'],(112,534,86,76)),cmd(CID['suiv'],(198,534,86,76)),bou('titres1.png','titres0.png',P('FCA'),(1098,542,150,60))]
CA=si('FCA',1,2);t2+=[img('carte.png',(360,74,560,456),[CA]),lab(P('FT'),(384,78,464,36),27,W,'Bold',c=[CA]),lab(P('FA'),(384,110,464,26),21,L,'Regular',c=[CA]),img('fermer.png',(858,78,56,56),[CA])]
for i in range(8):y=144+47*i;t2+=[img('li_carte.png',(370,y,540,46),[CA,si('FSEL',i,9)]),lab(P('CL',i),(390,y,420,46),25,W,c=[CA]),lab(P('CD',i),(800,y,94,46),22,MU,'Regular','right',[CA])]
t2+=[ent('carte','Button',{"version":2,"onImage":"vide.png","offImage":"vide.png","buttonId":63,"numButtonsInGroup":64,"handleName":P('CMD'),"gestureBehaviour":"Instant"},(360,74,560,456),[CA]),cmd(CID['ferme'],(850,72,70,68),[CA])]+[cmd(CID['carte']+i,(366,143+47*i,548,48),[CA]) for i in range(8)]
# 3. la bibliothèque
t3=fond('p3',[PL])+[foyer('BNO',(20,16,1240,596))]+tete()+[lab(P('TVE'),(262,18,290,48),22,MU,'Regular'),*grande('CNF',(38,334,148,148)),sli(P('POS'),(28,492,168,28)),lab(P('T0'),(28,520,84,24),21,L),lab(P('T1'),(112,520,84,24),21,L,j='right')]
for i,q in enumerate(('prec','play','suiv')):
    x=26+58*i;t3+=[img('t_prec.png',(x,548,56,56))] if i==0 else [img('t_suiv.png',(x,548,56,56))] if i==2 else [img('t_lire.png',(x,548,56,56),[si('JOU',0,2)]),img('t_pause.png',(x,548,56,56),[si('JOU',1,2)])]
    t3.append(cmd(CID[q],(x-1,546,58,64)))
for i,t in enumerate(('Bibliothèque','Favoris','Ajouts récents','Plus écoutés','File d’attente')):y=74+49*i;t3+=[img('li_src.png',(24,y,176,47),[si('LSR',i,6)]),lab(P('VOL'),(38,y,160,47),24,W,t=t),cmd(CID['src']+i,(20,y,184,49)),img('cu_src.png',(24,y,176,47),[si('CUZ',0,6),si('CUL',i,7)])]
for j,(tx_,se,sc) in enumerate((('LTG','LSG','SG'),('LTA','LSA','SA'),('LTB','LSB','SB'))):
    x=CX(j)
    for i in range(4):y=99+48*i;t3+=[img('li_col.png',(x,y+1,300,46),[si(se,i,5)]),lab(P(tx_,i),(x+16,y,280,48),24,W),cmd(CID['g']+5*j+i,(x-2,y,302,48)),img('cu_col.png',(x,y+1,300,46),[si('CUZ',j+1,6),si('CUL',i,7)])]
    t3.append(kno('asc_c.png',41,P(sc),(x+301,100,40,190)))
for i in range(6):y=324+48*i;t3+=[img('li_tab.png',(212,y,996,47),[si('LSM',i,7)]),lab(P('TT',i),(228,y,376,47),25,W),lab(P('TD',i),(600,y,72,47),22,L,'Regular','right'),lab(P('TR',i),(698,y,250,47),22,L,'Regular'),lab(P('TL',i),(958,y,246,47),22,MU,'Regular'),cmd(CID['tab']+i,(210,y,1000,48)),img('cu_tab.png',(212,y,996,47),[si('CUZ',4,6),si('CUL',i,7)])]
t3.append(kno('asc_t.png',41,P('SM'),(1212,324,40,286)))
t3=[e for e in t3 if e['componentData']['type']!='Button']+[e for e in t3 if e['componentData']['type']=='Button']
# 4. le visuel : le même cadre, l'image dedans
t4=[film('corps.png',16,P('SKN'),(0,0,1280,628)),img('metal.png',(0,0,1280,628),[si('SKN',15,16)]),foyer('CRV',(20,16,1240,596))]+[film(f'v{i}.png',48,P('IMG'),(18,14,1244,600),[si('SCN',i,8)]) for i in range(8)]+[film('eclat.png',16,P('HAL'),(18,14,1244,600)),img('voile_h.png',(18,14,1244,80)),img('voile.png',(18,424,1244,190)),img('p4.png',(0,0,1280,628)),
 lab(P('N1'),(38,488,540,46),36,W,'Bold'),lab(P('NAR'),(38,534,420,36),25,L,'Regular'),lab(P('SCT'),(38,568,300,30),22,'#B48CFF','Regular'),lab(P('T0'),(1166,18,78,48),24,L,'Regular','right')]+tete(0)
for i in range(8):t4.append(bou(f'sc{i}_1.png',f'sc{i}_0.png',P('SCN'),(602+106*(i%4),488+58*(i//4),100,54),(),i,8,f'scene {i}'))
t4+=[bou('spp1.png','spp0.png',P('LPR'),(602,430,70,50)),bou('sps1.png','sps0.png',P('LSU'),(1176,430,70,50)),lab(P('LNM'),(676,430,496,50),26,W,'Bold','horizontallyCentred')]
t4+=[bou('auto1.png','auto0.png',P('AUT'),(1040,488,206,54)),bou('lum1.png','lum0.png',P('LUM'),(1040,546,206,54))]
# 5. le son : l'égaliseur à gauche, la lecture à droite
t5=fond('p5',[GA,DR])+[foyer('VOL',(20,16,776,596))]+tete(1,780,330)
for i in range(5):x=SX(i);t5+=[lab(P('EQ',i),(x-14,80,92,30),22,L,j='horizontallyCentred'),sli(P('EQ',i),(x,116,64,304),(),'Vertical',True)]
for i in range(9):t5.append(bou(f'eq{i}_1.png',f'eq{i}_0.png',P('EQP'),(32+(152 if i<5 else 190)*(i%5 if i<5 else i-5),474 if i<5 else 540,144 if i<5 else 182,58),(),i,9,f'preset {i}'))
t5+=[lab(P('VIT'),(1140,78,104,40),24,W,j='right'),sli(P('VIT'),(840,118,404,46),bi=True),bou('suivre1.png','suivre0.png',P('SUI'),(840,182,404,54)),bou('pads1.png','pads0.png',P('PAD'),(840,238,404,54)),lab(P('LST'),(1040,304,204,40),22,L,j='right')]
for i in range(5):t5.append(bou(f've{i}_1.png',f've{i}_0.png',P('VEI'),((840+137*i if i<3 else 840+206*(i-3)),346 if i<3 else 406,130 if i<3 else 198,54),(),i,5,f'veille {i}'))
t5+=[lab(P('INF'),(840,478,404,28),22,W),lab(P('INF',1),(840,504,404,24),21,MU,'Regular'),bou('scan1.png','scan.png',P('CHA'),(840,544,404,56)),cmd(CID['scan'],(836,540,412,64))]
# 7. les pads d'effets
t7=fond('p7',[GA,DR])+[foyer('FXI',(20,16,776,596))]+tete(1,780,330)
for i in range(16):x,y=PX+PW*(i%4),PY+PH*(3-i//4);t7+=[img('pad_on.png',(x,y,PW-8,PH-8),[si('FXA',1,2,i)]),lab(P('FXN',i),(x+4,y+38,PW-16,42),27,W,'Bold','horizontallyCentred'),lab(P('FXS',i),(x+4,y+80,PW-16,28),21,'#BDB8CC','Regular','horizontallyCentred')]
t7+=[ent('pads','XYPad',{"version":1,"xPositionHandle":"ResetOnGestureEnd/"+P('FXX'),"yPositionHandle":"ResetOnGestureEnd/"+P('FXY'),"image":"vide.png"},(PX,PY,PW*4,PH*4)),
 lab(P('SCT'),(840,18,10,48),24,W,t='Réglages'),lab(P('FXP'),(1070,18,174,48),24,V,'Bold','right')]
t7[-2]['bounds']['bounds']='840 18 220 48';t7[-2]['componentData']['data']['textStyle']['font'].update(style='Bold',height=30.0)
for i in range(4):t7.append(bou(f'bq{i}_1.png',f'bq{i}_0.png',P('FXB'),(840+103*i,76,95,58),(),i,4,f'banque {i}'))
t7+=[sli(P('FXI'),(840,172,404,48)),lab(P('FXI'),(1144,138,100,32),23,L,j='right')]
for i in range(5):t7.append(bou(f'du{i}_1.png',f'du{i}_0.png',P('FXT'),(840+82*i,266,76,54),(),i,5,f'duree {i}'))
t7+=[sli(P('FXM'),(840,360,404,48)),lab(P('FXM'),(1144,326,100,32),23,L,j='right')]
for q in(('ver','FXV',840,430),('cou','FCO',1046,430),('tap','FTA',840,520)):t7.append(bou(q[0]+'1.png',q[0]+'0.png',P(q[1]),(q[2],q[3],198,80)))
t7+=[img('ep_lire.png',(1046,520,198,80),[si('JOU',0,2)]),img('ep_pause.png',(1046,520,198,80),[si('JOU',1,2)]),cmd(CID['play'],(1042,516,206,88))]
# 8. l'apparence : seize cartes, dessinées avec les vraies images
def cartes():
    f=lambda n:Image.open(f'{OUT}/{n}').convert('RGBA');co,ro=f('corps.png'),f('roues.png')
    for i,(n,t) in enumerate(SK):
        b=co.crop((0,157*i,320,157*i+157)).resize((1280,628),Image.BICUBIC) if i<15 else metal();lc=0<i<6;im=toile(1280,628);d=ImageDraw.Draw(im);k='#241d14' if lc else '#F0F0F0'
        rr(d,(12,8,804,620),20,fill='#08080a');rr(d,(20,16,796,612),12,fill=('#c3cdb9' if i<4 else '#d8602c') if lc else '#0B0A0F');rr(d,(28,78,756,136),6,fill='#9ba38f' if 0<i<4 else '#ac4d24' if lc else '#9B63FF');rr(d,(70,36,220,52),7,fill=k)
        for q in range(8):rr(d,(48,100+66*q,48+[190,260,220,170,300,210,240,280][q],114+66*q),7,fill=k)
        b.alpha_composite(im.resize((1280,628),Image.LANCZOS));b.alpha_composite(ro.crop((0,R*(i-1),R,R*i)) if 0<i<15 else MOL[i>0],(812,84))
        if i in(4,5):b.alpha_composite(f(f'rang{i-4}.png'),(812,12))
        b=b.resize((176*S,86*S),Image.LANCZOS);m=Image.new('L',b.size,0);ImageDraw.Draw(m).rounded_rectangle((0,0,b.width-1,b.height-1),8*S,fill=255)
        for on in(0,1):im=gel(300,124,on);im.paste(b,(62*S,8*S),m);tx(ImageDraw.Draw(im),150,108,n,23,W if on else L);fin(im,f'mo{i}_{on}.png')
cartes()
t8=fond('p8',[PL])+[foyer('SKN',(20,16,1240,596))]+tete()+[bou(f'mo{i}_1.png',f'mo{i}_0.png',P('SKN'),(32+305*(i%4),77+133*(i//4),300,124),(),i,16,f'modele {i}') for i in range(16)]
# 6. à propos : l'appli, le groupe, le QR code
LIEN='https://www.whiteritual.fr/links/';RG='#FF5049'
TXT={'fr':('Molette, offerte par White Ritual',[('C’est quoi ?','Un lecteur à molette pour ta MPC : albums, maquettes et exports, sans téléphone ni ordinateur. Gratuit, et le code est ouvert.'),('Qui parle ?','Ricardo, alias zNo. J’ai fondé White Ritual à Strasbourg en 2019 : darkwave et électro-rock, avec Lily, Cédric et Nicolas. Notre morceau Blue Shadow est déjà dans la machine.'),('Tu veux nous aider ?','Abonne-toi : c’est ce qui compte le plus. Et pour nous payer un café, prends un titre sur Bandcamp, c’est à peu près le même prix.')],'Écouter Blue Shadow','De l’album In & Out, 2022','Scanne et abonne-toi'),
'en':('Molette, a gift from White Ritual',[('What is it?','A click-wheel music player for your MPC: albums, demos and bounces, with no phone and no computer. Free, and open source.'),('Who is talking?','Ricardo, aka zNo. I founded White Ritual in Strasbourg, France, in 2019: darkwave and electro-rock, with Lily, Cedric and Nicolas. Our track Blue Shadow is already inside.'),('Want to help?','Follow us: that matters most. And to buy us a coffee, grab a track on Bandcamp, it costs about the same.')],'Play Blue Shadow','From the album In & Out, 2022','Scan and follow us')}[LG]
def couper(t,h,l,w):
    f=police(w,h);o=[];c=''
    for m in t.split(' '):
        # pas de signe double en début de ligne
        if m in(':','?','!',';') and c:c+=' '+m;continue
        if c and f.getlength(c+' '+m)>l*S:o.append(c);c=m
        else:c=(c+' '+m).strip()
    return o+[c]
def f6():
    import segno,io
    def f(d):
        y=100
        for l in couper(TXT[0],31,386,700):tx(d,392,y,l,31,W,700,'lm');y+=34
        y+=8
        for a,t in TXT[1]:
            tx(d,392,y,a,26,V,700,'lm');y+=31
            for l in couper(t,24,386,400):tx(d,392,y,l,24,L,400,'lm');y+=28
            y+=12
        assert y<612,('texte trop long',y)
        rr(d,(868,84,1216,480),14,fill='#FFFFFF');tx(d,1042,424,TXT[4],27,'#120b14',700);tx(d,1042,456,'whiteritual.fr/links',23,'#4a4452',600)
    ecran('p6',[(GA,'À propos'),(DR,'White Ritual')],f);b=Image.open(f'{OUT}/p6.png')
    p=Image.open(ICI+'/art/groupe.png').convert('RGB');p=p.crop((62,0,1087,1369));h=544;w=round(1025*h/1369);p=p.resize((w,h),Image.LANCZOS).crop(((w-352)//2,0,(w-352)//2+352,h));m=Image.new('L',(352*2,h*2),255);dm=ImageDraw.Draw(m);dm.rectangle((0,h*2-24,24,h*2),fill=0);dm.ellipse((0,h*2-48,48,h*2),fill=255);b.paste(p,(20,68),m.resize((352,h),Image.LANCZOS))
    q=segno.make(LIEN,error='m',micro=False);w=q.symbol_size(border=2)[0];k=312//w;o=io.BytesIO();q.save(o,kind='png',scale=k,border=2,dark='#000',light='#fff');o.seek(0);z=Image.open(o).convert('RGBA');b.paste(z,(868+(348-z.width)//2,92+(312-z.height)//2));b.save(f'{OUT}/p6.png');return w,k
print('QR',f6())
c_=Image.open(ICI+'/art/in_and_out.jpg').convert('RGB').resize((84,84),Image.LANCZOS)
for k_ in(0,1):
    im=gel(404,104,1) if not k_ else gel(404,104,0);d=ImageDraw.Draw(im);lire(d,372,51,W,1.1);tx(d,110,38,TXT[2],28,W,700,'lm');tx(d,110,68,TXT[3],22,L,400,'lm');im=im.resize((404,104),Image.LANCZOS);im.paste(c_,(10,9));im.save(f'{OUT}/ecouter{k_}.png')
t6=fond('p6',[GA,DR])+[foyer('VOL',(20,16,776,596))]+tete(0)+[cmd(56,(840,496,404,104),(),'ecouter1.png','ecouter0.png')]
# encre sombre sur les écrans monochromes de 2001 et 2003, sur toutes les pages sauf le visuel
def encre(l):
    o=[]
    for e in l:
        t=e['componentData']['type']
        if t not in('Label','Slider'):o.append(e);continue
        for v,h in enumerate([si('LCD',0,2),si('LCD',1,2)] if t=='Label' else [si('LCD',0,2),entre('SKN',1,3,16),entre('SKN',4,5,16)]):
            q=json.loads(json.dumps(e));b_=q['bounds'];b_['version']=2;b_['additionalInvalidatingHandles']=list(b_.pop('additionalInvalidatingHandles',[]))+[h];z=q['componentData']['data']
            if v and t=='Label':z['textStyle']['colour']='ff40382a' if z['textStyle']['colour'][2:]in(MU[1:].lower(),'bdb8cc') else 'ff241d14'
            elif v:z.update(backgroundColour='ff949c89' if v==1 else 'ffa84a21',outlineColour='ff949c89' if v==1 else 'ffa84a21',valueColour='ff241d14')
            o.append(q)
    return o
t1,t2,t3,t5,t6,t7,t8=map(encre,(t1,t2,t3,t5,t6,t7,t8))
BG={"version":1,"focussed":{"version":1,"colour":"0","image":""},"unfocussed":{"version":1,"colour":"0","image":""}}
def comp(c,col=0,act=()):
    bg=json.loads(json.dumps(BG))
    if col:bg['focussed']['colour']=bg['unfocussed']['colour']='ff1b1b1b'
    return{"version":2,"actions":list(act),"backgroundData":bg,"ignoreMousePresses":False,"disableCoarseDataWheel":False,"componentsData":c}
def tab(n,i,c,j=0):return{"version":1,"tabName":tt(n),"fnKeyIndex":i,"fnKeySubIndex":j,"componentDefinition":comp(c,1),"qlinkBoundsData":[]}
foy=lambda e:comp([kno('vide2.png',2,'Data',(0,0,1280,628)),ent('cadre de foyer','Focus',{"version":1,"backgroundColour":"00000000","outlineColour":"609b63ff","backgroundInset":2.0,"outlineThickness":1.0},(0,0,776,596),(),'No','WhenFocussed')],0,[{"version":1,"onAction":"Mouse Down","handler":"Q-Link","handleName":"Data","additionalData":""},{"version":1,"onAction":"Enter Pressed","handler":"Toggle Switch","handleName":P(e),"additionalData":""}])
rep=[{"key":P('DEF'),"value":[' ']*101},{"key":P('FGL'),"value":[' ']*101},{"key":P('FNO'),"value":[' ']*101},{"key":P('BNO'),"value":[' ']*101},{"key":P('CRV'),"value":[' ']*101}]
TUI={"pageData":{"version":1,"componentDefinitions":{"version":2,"importFiles":[],"localComponentDefinitions":[{"key":"foyer"+k,"value":foy(e)} for k,e in FOY.items()]},"replacementStrings":rep,"info":{"version":1,"type":"CompleteDescription"},"tabs":[tab('MOLETTE',0,t1),tab('APPARENCE',0,t8,1),tab('POCHETTES',1,t2),tab('BIBLIO',2,t3),tab('EFFETS',3,t7),tab('SON',4,t5),tab('VISUEL',4,t4,1),tab('À PROPOS',5,t6)]}}
if STYLE!='nuit':sys.exit()
# réunit les trois finitions, choisies par FAM : 0 = nuit, 1 = métal, 2 = encre sur écran monochrome
import filecmp;VAR={}
for f in sorted(os.listdir(OUT)):
    if not f.endswith('.png'):continue
    v=[f]
    for p,st in(('m_','metal'),('l_','mono')):
        a=f'/tmp/{st}_{LG}/{f}'
        if os.path.exists(a) and not filecmp.cmp(OUT+'/'+f,a,shallow=False):shutil.copy(a,OUT+'/'+p+f);v.append(p+f)
        else:v.append(f)
    if len(set(v))>1:VAR[f]=v
def tripler(l,mono=1):
    o=[]
    for e in l:
        k=[q for q in('image','onImage','offImage','filmStrip') if e['componentData']['data'].get(q) in VAR]
        if not k:o.append(e);continue
        noms=[[VAR[e['componentData']['data'][q]][v if mono or v<2 else 1] for q in k] for v in range(3)];v=0
        while v<3:
            w=v
            while w<2 and noms[w+1]==noms[v]:w+=1
            z=json.loads(json.dumps(e));b_=z['bounds']
            if (v,w)!=(0,2):b_['version']=2;b_['additionalInvalidatingHandles']=list(b_.pop('additionalInvalidatingHandles',[]))+[si('FAM',v,3) if v==w else entre('FAM',v,w,3)]
            for q,n in zip(k,noms[v]):z['componentData']['data'][q]=n
            o.append(z);v=w+1
    return o
for t_ in TUI['pageData']['tabs']:t_['componentDefinition']['componentsData']=tripler(t_['componentDefinition']['componentsData'],t_['tabName'] not in('VISUEL','VISUAL'))
# les images que plus aucune page n'utilise ne partent pas dans le plugin
js=json.dumps(TUI)
for f in os.listdir(OUT):
    if f.endswith('.png') and f'"{f}"' not in js:os.remove(f'{OUT}/{f}')
json.dump(TUI,open(OUT+'/TUI.json','w'),ensure_ascii=False,indent=1)
def ql(c):
    o=[13,9,5,1,14,10,6,2,15,11,7,3,16,12,8,4];m={i:-1 for i in range(1,17)}
    for q,x in zip(o,c):m[q]=I[x] if isinstance(x,str) and x in I else x if isinstance(x,int) else -1
    return{f'Q-Link {i}':m[i] for i in range(1,17)}
eq=[I['EQ']+i for i in range(5)];TB=[['DEF','VOL','POS','VIT']+eq[:4],['SKN','VOL','POS','VIT'],['FNO','VOL','POS','VIT']+eq[:4],['SG','SA','SB','SM','VOL','POS','VIT'],['FXI','FXM','FXT','VOL','VIT','POS']+eq[:2],['VOL','VIT']+[None,None]+eq,['VOL','POS','VIT'],['VOL','POS','VIT']];TS=[(1,1),(1,2),(2,1),(3,1),(4,1),(5,1),(5,2),(6,1)]
json.dump({"version":4,"info":{"version":1,"type":"CompleteDescription"},"Screen Mode Q-Links":{"version":4,"map":[{"Tab":TS[i][0],"SubTab":TS[i][1],"Bank Direction":"Column","Q-Links":ql(c)} for i,c in enumerate(TB)]},"Program Mode Q-Links":ql(['DEF','VOL','POS','VIT']+eq)},open(OUT+'/Q-Links.json','w'),indent=1)
t=0
for f in os.listdir(OUT):
    if f.endswith('.png'):w,h=Image.open(f'{OUT}/{f}').size;t+=w*h*4
print(len(os.listdir(OUT)),'fichiers,',round(t/1e6),'Mo une fois décodées,',[len(x) for x in(t1,t8,t2,t3,t7,t5,t4,t6)],'éléments')
# ---- vignette et icône du navigateur de sons
B=ICI+'/browser_images';os.makedirs(B,exist_ok=True)
def vignette():
    w,h=270,110;im=degrade(w*S,h*S,'#2b1745','#120d1c');d=ImageDraw.Draw(im);c=(214,55)
    d.ellipse([(c[0]-66)*S,(c[1]-66)*S,(c[0]+66)*S,(c[1]+66)*S],fill=D,outline=V,width=3*S);d.arc([(c[0]-52)*S,(c[1]-52)*S,(c[0]+52)*S,(c[1]+52)*S],-150,-40,fill=L,width=6*S);d.ellipse([(c[0]-23)*S,(c[1]-23)*S,(c[0]+23)*S,(c[1]+23)*S],fill='#120d1c',outline=V,width=2*S)
    tx(d,14,53,'MOLETTE',41,W,900,'lm');m=Image.new('L',im.size,0);ImageDraw.Draw(m).rounded_rectangle((0,0,w*S-1,h*S-1),8*S,fill=255);im.putalpha(m);im.resize((w,h),Image.LANCZOS).save(B+'/soundsmode.png')
    im=toile(64,64);d=ImageDraw.Draw(im);d.ellipse([S,S,63*S,63*S],fill=D,outline=V,width=3*S);d.line([(26*S,19*S),(39*S,32*S),(26*S,45*S)],fill=W,width=6*S,joint='curve');im.resize((64,64),Image.LANCZOS).save(B+'/trackedit.png')
vignette()
