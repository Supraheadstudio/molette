# Dictionnaire de 512 motifs de lumière (10 x 10) pour l'aperçu des pochettes : appris sur des images variées. Écrit src/motifs.inc
import numpy as np,glob,sys
from PIL import Image
def blocs(im,rng):
    o=[];im=im.convert('L')
    for t in(300,220,150,420):
        s=min(im.size);q=im.crop(((im.width-s)//2,(im.height-s)//2,(im.width+s)//2,(im.height+s)//2)).resize((t//2,t//2),Image.LANCZOS);a=np.asarray(q,float);n=t//20
        for dy in(0,5):
            for dx in(0,3):
                b=a[dy:,dx:];h,w=b.shape[0]//10,b.shape[1]//10;b=b[:h*10,:w*10].reshape(h,10,w,10).transpose(0,2,1,3).reshape(-1,100);o.append(b)
    return np.concatenate(o)
rng=np.random.default_rng(1);X=[]
import skimage.data as D
for n in('astronaut','camera','chelsea','coffee','rocket','page','text','brick','grass','gravel','immunohistochemistry','retina','hubble_deep_field','logo','moon','coins','clock','cat'):
    try:X.append(blocs(Image.fromarray(np.asarray(getattr(D,n)())[...,:3] if np.asarray(getattr(D,n)()).ndim==3 else np.asarray(getattr(D,n)())),rng))
    except Exception as e:print(n,str(e)[:60])
for f in sys.argv[1:]:X.append(blocs(Image.open(f).convert('RGB'),rng))
X=np.concatenate(X);X=X-X.mean(1,keepdims=True);X=np.concatenate([X,X.reshape(-1,10,10)[:,:,::-1].reshape(-1,100),-X]);e=np.sqrt((X**2).mean(1));X=X[e>4];p=np.minimum(e[e>4],40);X=X[rng.choice(len(X),40000,p=p/p.sum())].astype('f4')
C=np.concatenate([np.zeros((1,100),'f4'),X[rng.choice(len(X),511,replace=False)]])
for it in range(25):
    d=(X**2).sum(1)[:,None]-2*X@C.T+(C**2).sum(1)[None];k=d.argmin(1)
    for j in range(1,512):
        m=k==j;C[j]=X[m].mean(0) if m.any() else X[rng.integers(len(X))]
print('erreur',np.sqrt(d.min(1).mean()/100),'sans motif',np.sqrt((X**2).mean()))
C=np.clip(np.round(C),-127,127).astype(int);open('src/motifs.inc','w').write('static const int8_t MOTIFS[512][100] = {\n'+',\n'.join('{'+','.join(map(str,r))+'}' for r in C)+'};\n')
