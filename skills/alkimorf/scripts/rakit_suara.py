"""Alkimorf: video bersuara dengan subtitel, label gaya, dan layar enam pilihan.
by : Jhonsescobar
python3 rakit_suara.py folder_kerja [--still 2,9.5,30]"""
import sys,os,json,subprocess,argparse,re,tempfile
import numpy as np,cv2
from PIL import Image,ImageDraw,ImageFont
import atlas,rakit
from rakit import GAYA,PLAT
D=os.path.dirname(os.path.abspath(__file__));A=os.path.join(D,'..','assets')
V=os.path.abspath(sys.argv[1])
W,H,FPS=1080,1920,30
J=json.load(open(V+'/waktu.json'));FR,DUR,S,GRID,C0=J['fr'],J['dur'],J['S'],J['grid'],J['c0']
JUDUL,AJAKAN=J['judul'],J['ajakan']
F=lambda f,z:ImageFont.truetype(A+'/'+f,z)
DG=lambda z:F('DelaGothicOne-Regular.ttf',z);DM=lambda z:F('DMMono-Medium.ttf',z)
NAMA=[g[0] for g in GAYA]
TXT=[tuple(g[2]) for g in GAYA];AKS=[(5,217,232),(255,164,27),(255,196,90),(190,30,130),(216,64,31),(214,40,92)]
def ease(u): return 1-(1-min(1,max(0,u)))**3
# ---------- subtitel: kelompok kata + waktu per kata dari jumlah suku kata
kata=[]
for k,s,a,b in FR:
    w=s.split();n=[max(1,len(re.findall('[aiueo]',x.lower()))) for x in w];c=np.cumsum([0]+n)/sum(n)
    for i,x in enumerate(w): kata.append((x,a+(b-a)*c[i],a+(b-a)*c[i+1],k))
grup=[];cur=[]
for i,(x,a,b,k) in enumerate(kata):
    cur.append((x,a,b,k))
    akhir=i==len(kata)-1 or kata[i+1][3]!=k
    if akhir or x[-1] in '.?:' or (x[-1]==',' and len(cur)>=3) or len(cur)>=6 or (len(cur)>=4 and i+2<len(kata) and kata[i+1][0][-1] not in '.?:,' and kata[i+2][3]==k):
        grup.append(cur);cur=[]
cache={}
def lapis(key,buat):
    if key not in cache: cache[key]=buat()
    return cache[key]
def buat_sub(gi,aktif,g):
    ws=[w[0] for w in grup[gi]];ft=DG(52);sp=ft.getlength(' ')
    baris=[[]];lb=0
    for i,w in enumerate(ws):
        l=ft.getlength(w)
        if baris[-1] and lb+sp+l>820: baris.append([]);lb=0
        lb+=(sp if baris[-1] else 0)+l;baris[-1].append(i)
    lebar=[sum(ft.getlength(ws[i]) for i in b)+sp*(len(b)-1) for b in baris]
    bw=int(max(lebar))+64;bh=len(baris)*76+40
    im=Image.new('RGBA',(bw,bh),(0,0,0,0));d=ImageDraw.Draw(im);d.rounded_rectangle((0,0,bw-1,bh-1),22,fill=PLAT[g]+(244,))
    for j,b in enumerate(baris):
        x=(bw-lebar[j])/2;y=20+j*76
        for i in b:
            col=AKS[g] if i==aktif else TXT[g]
            d.text((x,y),ws[i],font=ft,fill=col+(255,));x+=ft.getlength(ws[i])+sp
    return np.array(im)
def chip(teks,ft,bg,fg,pad=(30,16)):
    b=ft.getbbox(teks);w=int(ft.getlength(teks))+pad[0]*2;asc,des=ft.getmetrics();h=int(b[3]-b[1])+pad[1]*2
    im=Image.new('RGBA',(w,h),(0,0,0,0));d=ImageDraw.Draw(im);d.rectangle((0,0,w,h),fill=bg+(255,) if len(bg)==3 else bg);d.text((pad[0],pad[1]-b[1]),teks,font=ft,fill=fg+(255,));return np.array(im)
def tempel(fr,im,x,y,al=1.0,skala=1.0):
    if al<=0: return
    if abs(skala-1)>.005: 
        nim=cv2.resize(im,None,fx=skala,fy=skala,interpolation=cv2.INTER_LINEAR);x-=(nim.shape[1]-im.shape[1])/2;y-=(nim.shape[0]-im.shape[0])/2;im=nim
    x,y=int(x),int(y);h,w=im.shape[:2];a0,b0=max(0,x),max(0,y);a1,b1=min(fr.shape[1],x+w),min(fr.shape[0],y+h)
    if a1<=a0 or b1<=b0: return
    s=im[b0-y:b1-y,a0-x:a1-x];al_=s[...,3:].astype(np.float32)*(al/255)
    r=fr[b0:b1,a0:a1].astype(np.float32);fr[b0:b1,a0:a1]=(r+(s[...,:3]-r)*al_).astype(np.uint8)
def subtitel(fr,t,g,yb):
    for gi,gr in enumerate(grup):
        a=gr[0][1]-.06;b=grup[gi+1][0][1]-.06 if gi+1<len(grup) else DUR-.45
        b=min(b,gr[-1][2]+.5)
        if a<=t<b:
            akt=0
            for i,w in enumerate(gr):
                if t>=w[1]-.03: akt=i
            im=lapis(('s',gi,akt,g),lambda:buat_sub(gi,akt,g));u=ease((t-a)/.18)
            tempel(fr,im,(fr.shape[1]-im.shape[1])/2,yb-im.shape[0]+(1-u)*24,u)
def atas(fr,t,g,y0,mulai,selesai):
    tj=min(4.35,S[1][0]) if len(S)>1 else 4.35
    if t<tj:
        for j,(s,dl) in enumerate((x,i*.22) for i,x in enumerate(JUDUL)):
            im=lapis(('j',j),lambda:chip(s,DG(82),PLAT[0] if j==0 else (5,217,232),(255,255,255) if j==0 else PLAT[0]))
            u=ease((t-.05-dl)/.4);v=ease((t-tj+.4)/.35)
            tempel(fr,im,(W-im.shape[1])/2-(1-u)*500+v*900,y0+j*124,min(u*1.4,1-v))
        return
    cepat=C0-.01<=t<C0+2-.01
    if t>=GRID: return
    k=g;n=lapis(('n',k),lambda:chip(NAMA[k],DG(70),PLAT[k],TXT[k]))
    no=lapis(('no',k),lambda:chip(f'{k+1:02d}/06',DM(32),AKS[k],PLAT[k] if k!=3 else (255,255,255),(18,12)))
    u=ease((t-mulai-.28)/.3) if not cepat else 1;v=ease((t-selesai+.16)/.16) if not cepat and selesai<C0 else 0
    tempel(fr,no,64-(1-u)*300,y0,u*(1-v));tempel(fr,n,64-(1-u)*700,y0+no.shape[0],u*(1-v))
    # penanda kemajuan enam gaya
    for i in range(6 if u>.5 else 0):
        x=64+i*62;y=y0+no.shape[0]+n.shape[0]+16
        cv2.rectangle(fr,(x-2,y-2),(x+52,y+10),(0,0,0),-1);cv2.rectangle(fr,(x,y),(x+50,y+8),AKS[k] if i<=k else (130,130,130),-1)
def kisi(fr,t,cells,idx):
    h=fr.shape[0];ch=h//3;u=t-GRID;keluar=ease((t-(DUR-.45))/.4)
    base=fr.copy();g6=fr.copy()
    for k in range(6):
        c=cells[k][idx];y=(c.shape[0]-ch)//2;cx,cy=(k%2)*540,(k//2)*ch
        a=ease((u-k*.07)/.28)
        if a<=0: continue
        dx=int((1-a)*(-540 if k%2==0 else 540))
        x0=cx+dx;s0,s1=max(0,-x0),min(540,W-x0)
        if s1>s0: g6[cy:cy+ch,x0+s0:x0+s1]=c[y:y+ch,s0:s1]
        if a>.95:
            lb=lapis(('g',k),lambda:chip(f'{k+1}  {NAMA[k]}',DG(34),PLAT[k],TXT[k],(20,12)));tempel(g6,lb,cx+18,cy+18)
    cv2.line(g6,(540,0),(540,h),(8,8,10),6)
    for j in (1,2): cv2.line(g6,(0,j*ch),(W,j*ch),(8,8,10),6)
    fr[:]=cv2.addWeighted(g6,1-keluar,base,keluar,0)
    if AJAKAN and u>.7 and keluar<1:
        im=lapis('komen',lambda:chip(AJAKAN,DM(36),(255,255,255),(12,12,20),(28,18)))
        tempel(fr,im,(W-im.shape[1])/2,2*ch-im.shape[0]-10,ease((u-.7)/.3)*(1-keluar))
def hias(full,t,cells,idx):
    i=max(k for k,(a,_) in enumerate(S) if a<=t+1e-6);mulai,g=S[i];selesai=S[i+1][0] if i+1<len(S) else DUR
    out=[]
    for hh,key in ((1920,'a'),(1350,'b')):
        y=(1920-hh)//2;fr=full[y:y+hh].copy()
        if cells is not None and t>=GRID: kisi(fr,t,cells[key],idx) if True else None
        atas(fr,t,g,330 if hh==1920 else 50,mulai,selesai)
        gs=g
        subtitel(fr,t,gs,(1190 if hh==1920 else 810) if t>=GRID else (1570 if hh==1920 else 1310))
        out.append(fr)
    return out
def main():
    p=argparse.ArgumentParser();p.add_argument('folder');p.add_argument('--still');p.add_argument('--keluar',default=None);o=p.parse_args()
    b=rakit.bangun();at=tempfile.gettempdir()+'/atlas.raw';atlas.buat(A+'/DelaGothicOne-Regular.ttf',at)
    def jalan(jd,f0,f1,w=W,h=H): return subprocess.Popen([b,str(w),str(h),str(FPS),jd,at,str(f0),str(f1),'1'],stdout=subprocess.PIPE)
    def ambil(q,w=W,h=H):
        r=q.stdout.read(w*h*3);assert len(r)==w*h*3,'mesin berhenti';return np.frombuffer(r,np.uint8).reshape(h,w,3).copy()
    n=int(round(DUR*FPS));g0=int(np.ceil(GRID*FPS))
    def sel_grid(frames):
        cells={'a':[],'b':[]}
        base=[l for l in open(V+'/jadwal.txt') if not l.startswith('GAYA')]
        for k in range(6):
            jd=f'{V}/jd_g{k}.txt';open(jd,'w').write(''.join(base)+f'GAYA 0 {k}\n')
            L=[]
            for f0,f1 in frames:
                q=jalan(jd,f0,f1,540,960);L+=[ambil(q,540,960) for _ in range(f0,f1)];q.wait()
            cells['a'].append(L);cells['b'].append(L)
        return cells
    o.keluar=o.keluar or V+'/uji'
    if o.still:
        ts=[float(x) for x in o.still.split(',')];A_=[];B_=[]
        for t in ts:
            f=int(round(t*FPS));q=jalan(V+'/jadwal.txt',f,f+1);fr=ambil(q);q.wait()
            cells=sel_grid([(f,f+1)]) if t>=GRID else None
            a,b_=hias(fr,t,cells,0);A_.append(a);B_.append(b_)
        for nm,L in (('_916',A_),('_45',B_)):
            cv2.imwrite(o.keluar+nm+'.jpg',cv2.cvtColor(np.hstack([cv2.resize(x,None,fx=.4,fy=.4,interpolation=cv2.INTER_AREA) for x in L]),cv2.COLOR_RGB2BGR))
        return
    cells=sel_grid([(g0,n)]) if g0<n else None
    def enc(nama,h): return subprocess.Popen(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s',f'{W}x{h}','-r',str(FPS),'-i','-','-c:v','libx264','-preset','veryfast','-b:v','12M','-maxrate','18M','-bufsize','24M','-pix_fmt','yuv420p','-colorspace','bt709','-color_primaries','bt709','-color_trc','bt709','-movflags','+faststart',nama],stdin=subprocess.PIPE)
    e1,e2=enc(V+'/v916.tmp.mp4',1920),enc(V+'/v45.tmp.mp4',1350);q=jalan(V+'/jadwal.txt',0,n)
    for i in range(n):
        fr=ambil(q);a,b_=hias(fr,i/FPS,cells,i-g0 if i>=g0 else 0);e1.stdin.write(a.tobytes());e2.stdin.write(b_.tobytes())
        if i%90==0: print(i,'/',n,flush=True)
    for e in (e1,e2):
        e.stdin.close();assert e.wait()==0
    for a,b_ in (('v916','9x16'),('v45','4x5')):
        subprocess.run(['ffmpeg','-v','error','-y','-i',f'{V}/{a}.tmp.mp4','-i',V+'/final.wav','-map','0:v','-map','1:a','-c:v','copy','-c:a','aac','-b:a','256k','-shortest','-movflags','+faststart',f'{V}/hasil_{b_}.mp4'],check=True);os.remove(f'{V}/{a}.tmp.mp4')
    print('SELESAI')
main()
