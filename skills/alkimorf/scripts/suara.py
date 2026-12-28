"""Alkimorf: dari rekaman suara + naskah menjadi jadwal video.
by : Jhonsescobar
python3 suara.py naskah.txt rekaman.wav folder_kerja
Hasil di folder_kerja: jadwal.txt, waktu.json, suara_bersih.wav"""
import sys,os,re,json,subprocess
import numpy as np
from scipy.io import wavfile
from scipy.signal import butter,sosfilt

def baca_naskah(f):
    judul,ajakan,bag=['ALKIMORF'],'',[]
    for l in open(f,encoding='utf-8'):
        l=l.strip()
        if not l: continue
        if l.startswith('JUDUL:'): judul=[x.strip() for x in l[6:].split('|')][:2]
        elif l.startswith('AJAKAN:'): ajakan=l[7:].strip()
        elif l.startswith('['):
            m=re.match(r'\[gaya (\d)\]',l); bag.append([int(m.group(1)) if m else 'penutup',[]])
        else:
            bag[-1][1]+=[x.strip() for x in re.findall(r'[^.,?!:]+[.,?!:]*',l) if x.strip()]
    if not bag: sys.exit('naskah kosong: pakai penanda [gaya 0] .. [gaya 5] dan [penutup]')
    return judul,ajakan,bag

def main():
    naskah,rekaman,out=sys.argv[1:4];os.makedirs(out,exist_ok=True)
    judul,ajakan,bag=baca_naskah(naskah)
    tmp=out+'/asal48.wav'
    subprocess.run(['ffmpeg','-v','error','-y','-i',rekaman,'-ac','1','-ar','48000','-c:a','pcm_s16le',tmp],check=True)
    sr,a=wavfile.read(tmp);a=a/32768.;os.remove(tmp)
    # cari jeda (ambang mengikuti kerasnya rekaman)
    hop=int(sr*.01)
    db=np.array([10*np.log10(np.mean(a[i:i+hop*2]**2)+1e-12) for i in range(0,len(a)-hop*2,hop)])
    q=db<np.percentile(db,95)-28
    jeda=[];i=0
    while i<len(q):
        if q[i]:
            j=i
            while j<len(q) and q[j]: j+=1
            if j-i>=10: jeda.append((i*.01,j*.01))
            i=j
        else: i+=1
    bunyi=np.where(~q)[0];t0,t1=bunyi[0]*.01,bunyi[-1]*.01
    ph=[(k,s) for k,(_,p) in enumerate(bag) for s in p];n=len(ph)
    suku=np.array([max(1,len(re.findall('[aiueo]',s.lower()))) for _,s in ph],float)
    kuat=np.array([1.0 if s[-1] in '.?!:' else .4 for _,s in ph])
    laju=suku.sum()/(t1-t0-sum(e-s for s,e in jeda if s>t0 and e<t1))
    def bicara(x,y): return y-x-sum(max(0,min(e,y)-max(s,x)) for s,e in jeda)
    # pemrograman dinamis: cocokkan ujung tiap frasa dengan jeda
    C=[(s,e,e-s) for s,e in jeda if s>t0 and e<t1]
    C+=[(x,x,0) for x in np.arange(t0+.5,t1,.1) if not any(s-.15<x<e+.15 for s,e in jeda)]
    C.sort();C.append((t1,t1,1));m=len(C);INF=1e18
    F=np.full((n,m),INF);B=np.zeros((n,m),int)
    def biaya(i,d,c):
        exp=suku[i]/laju;v=((d-exp)/(.18*exp+.2))**2
        if i<n-1: v+=(4*kuat[i] if c[2]==0 else -min(c[2],.5)*6*kuat[i])
        return v
    for j in range(m-1):
        d=bicara(t0,C[j][0])
        if d<suku[0]/laju*2.5: F[0,j]=biaya(0,d,C[j])
    for i in range(1,n):
        for j in (range(m) if i<n-1 else [m-1]):
            for k in range(j):
                if F[i-1,k]>=INF: continue
                L=C[j][0]-C[k][1]
                if L<.2 or L>suku[i]/laju*2.5+1: continue
                v=F[i-1,k]+biaya(i,bicara(C[k][1],C[j][0]),C[j])
                if v<F[i,j]: F[i,j]=v;B[i,j]=k
    if F[n-1,m-1]>=INF: sys.exit('naskah tidak cocok dengan rekaman: cek apakah teksnya sama dengan yang dibaca')
    j=m-1;path=[]
    for i in range(n-1,-1,-1): path.append(j);j=B[i,j]
    path=path[::-1];T=[];s=t0
    for j in path: T.append((s,C[j][0]));s=C[j][1]
    # rapatkan jeda panjang
    batas={}
    for i in range(n-1):
        batas[round(T[i][1],2)]=.40 if ph[i+1][0]!=ph[i][0] else (.26 if ph[i][1][-1] in '.?!:' else .17)
    potong=[]
    for s,e in jeda:
        lim=batas.get(round(s,2),.13)
        if e-s>lim and s>.3 and e<t1: potong.append((s+lim*.6,e-lim*.4))
    keep=[];cur=0
    for s,e in potong: keep.append((cur,s));cur=e
    keep.append((cur,len(a)/sr))
    fd=int(.008*sr);bagian=[]
    for s,e in keep:
        g=a[int(s*sr):int(e*sr)].copy();r=np.linspace(0,1,fd);g[:fd]*=r;g[-fd:]*=r[::-1];bagian.append(g)
    y=np.concatenate(bagian)
    peta=lambda t:t-sum(max(0,min(e,t)-s) for s,e in potong)
    fr=[[ph[i][0],ph[i][1],round(peta(T[i][0]),3),round(peta(T[i][1]),3)] for i in range(n)]
    # jadwal gaya, semua jatuh di ketukan (kelipatan 1/3 detik)
    Bt=1/3;DUR=float(np.ceil((fr[-1][3]+.9)/(2*Bt))*2*Bt)
    mulai=[next(f[2] for f in fr if f[0]==k) for k in range(len(bag))]
    S=[];c0=grid=1e9
    for k,(g,_) in enumerate(bag):
        t=0.0 if k==0 else round(max(0,mulai[k]-.2)/Bt)*Bt
        if g!='penutup': S.append((t,g));continue
        P=[f for f in fr if f[0]==k]
        c0=round(max(0,P[min(1,len(P)-1)][2]-.1)/Bt)*Bt
        S+=[(t,0)] if c0-t>.5 else []
        S+=[(c0+i*Bt,i) for i in range(6)]+[(c0+6*Bt,0)]
        grid=max(c0+6*Bt,P[-1][2]-.15)
    DUR=float(max(DUR,np.ceil((max(t for t,_ in S)+1.5)/(2*Bt))*2*Bt))
    # kamera: satu kunci per frasa, kata tertentu memilih sudut khusus
    pola=[(4.6,.90,.92,40),(5.4,.75,.96,42),(5.6,2.30,1.00,42),(5.2,1.20,.95,38),(4.6,1.50,1.00,40)]
    khusus=[(r'sepatu|pijak|kaki|langkah',(4.6,.60,.85,42)),(r'gedung|langit|menara',(5.0,.45,1.55,46)),(r'lantai|jalan|bawah',(4.5,2.60,.35,42))]
    K=[(0.0,.30,5.6,.62,.98,42)]
    for i,f in enumerate(fr):
        t=f[2]*.4+f[3]*.6
        if t-K[-1][0]<.5 or t>DUR-.8: continue
        jr,ti,tg,fov=pola[i%len(pola)]
        for rx,v in khusus:
            if re.search(rx,f[1].lower()): jr,ti,tg,fov=v;break
        K.append((t,.30+6.2832*t/DUR*1.02,jr,ti,tg,fov))
    K.append((DUR,.30+6.2832,5.6,.62,.98,42))
    # kecepatan lari dibuat pas satu atau beberapa putaran kota (130 m) bila bisa
    LAJU=130*max(1,round(5*DUR/130))/DUR
    if abs(LAJU-5)>.8: LAJU=5.0;print('catatan: durasi ini tidak bisa loop mulus, kecepatan tetap 5 m/dtk')
    with open(out+'/jadwal.txt','w') as f:
        f.write(f'DUR {DUR:.4f}\nLAJU {LAJU:.5f}\n')
        for t,g in S: f.write(f'GAYA {t:.4f} {g}\n')
        for k in K: f.write('KAM '+' '.join(f'{v:.4f}' for v in k)+'\n')
    json.dump(dict(fr=fr,dur=DUR,S=S,grid=min(grid,DUR+9),c0=min(c0,DUR+9),judul=judul,ajakan=ajakan),open(out+'/waktu.json','w'),ensure_ascii=False)
    v=sosfilt(butter(2,75,'high',fs=sr,output='sos'),y)
    env=np.sqrt(np.maximum(0,sosfilt(butter(1,12,'low',fs=sr,output='sos'),v*v)))
    thr=10**(-18/20);v=v*np.where(env>thr,(np.maximum(env,thr)/thr)**(-.45),1);v*=.8/np.abs(v).max()
    v=np.pad(v,(0,max(0,int(DUR*sr)-len(v))))[:int(DUR*sr)]
    wavfile.write(out+'/suara_bersih.wav',sr,(v*32767).astype(np.int16))
    print(f'jeda dipotong {len(a)/sr-len(y)/sr:.2f} dtk, video {DUR:.2f} dtk')
    for f in fr: print(f'{f[2]:6.2f}-{f[3]:6.2f}  {f[1]}')
if __name__=='__main__': main()
