set -e
cd "$(dirname "$0")"; ../../../.sdk-tools/zigenv/bin/python -m ziglang c++ -target wasm32-wasi -mexec-model=reactor -std=c++17 -O2 -DMOLETTE_WEB -fno-exceptions -w -s -I../src web.cpp ../src/libs.cpp -o molette.wasm
node prep.js; for w in 300:Light 400:Regular 600:SemiBold 700:Bold; do python3 -m fontTools.subset ../../../tools/fonts/TitilliumWeb-${w#*:}.ttf --unicodes='U+20-17F,U+2010-2026,U+B7' --flavor=woff2 --output-file=/home/claude/site/f${w%:*}.woff2 2>/dev/null; done; du -sh /home/claude/site
python3 - <<'F'
import os,json,shutil
os.chdir('/home/claude/site')
from PIL import Image
for i in range(8):Image.open(f'img/v{i}.png').convert('RGB').save(f'/tmp/v{i}.jpg',quality=88);shutil.move(f'/tmp/v{i}.jpg',f'img/v{i}.png') # le navigateur reconnaît le JPEG
ix={};o=open('paquet.bin','wb')
for d,_,fs in sorted(os.walk('.')):
    for f in sorted(fs):
        q=os.path.relpath(os.path.join(d,f),'.')
        if q.endswith(('.png','.mp3','.jpg','.txt')) or q in('molette.bin','bibliotheque.bin'):b=open(q,'rb').read();ix[q]=[o.tell(),len(b)];o.write(b);os.remove(q)
o.close();json.dump(ix,open('paquet.json','w'));shutil.rmtree('img');shutil.rmtree('en')
F
ls -la /home/claude/site
