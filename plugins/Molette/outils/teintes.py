import numpy as np,sys
from PIL import Image
import skimage.data as D
X=[]
for f in sys.argv[1:]:X.append(np.asarray(Image.open(f).convert('YCbCr').resize((64,64)),float).reshape(-1,3)[:,1:])
for n in('astronaut','chelsea','coffee','rocket','retina','hubble_deep_field','immunohistochemistry'):
    try:X.append(np.asarray(Image.fromarray(getattr(D,n)()).convert('YCbCr').resize((64,64)),float).reshape(-1,3)[:,1:])
    except Exception as e:print(n,e)
r=np.random.default_rng(2);X=np.concatenate(X);X=np.concatenate([X[r.choice(len(X),26000)]]+[np.asarray(Image.fromarray(r.integers(0,256,(1,14000,3),'uint8'),'RGB').convert('YCbCr'),float).reshape(-1,3)[:,1:]]);C=X[r.choice(len(X),64,replace=False)];C[0]=128
for _ in range(40):
    k=((X[:,None]-C[None])**2).sum(2).argmin(1)
    for j in range(1,64):
        if (k==j).any():C[j]=X[k==j].mean(0)
C=np.round(C).astype(int);C=C[np.argsort(np.arctan2(C[:,1]-128,C[:,0]-128))]
open('src/teintes.inc','w').write('static const uint8_t TEINTES[64][2] = {'+','.join('{%d,%d}'%tuple(c) for c in C)+'};\n')
