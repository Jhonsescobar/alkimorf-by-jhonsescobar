# Alkimorf - by : Jhonsescobar
"""Merakit video: menjalankan mesin, menempel label, lalu menulis 9:16 dan 4:5 dalam satu kali jalan.
Contoh:  python3 rakit.py --jadwal jadwal_contoh.txt --musik musik.wav --keluar hasil
Uji cepat: tambahkan --still 1.2,6,10  (hanya membuat PNG lembar contoh)"""
import argparse,os,subprocess,sys,tempfile
import numpy as np,cv2
from PIL import Image,ImageDraw,ImageFont
import atlas
D=os.path.dirname(os.path.abspath(__file__));A=os.path.join(D,'..','assets')
GAYA=[("NEON HUJAN","jalan basah, lampu kota",(255,255,255),(5,217,232)),("TITIK LIDAR","dunia dari pindaian laser",(255,246,200),(255,164,27)),("TENUN","setiap piksel adalah benang",(250,238,208),(240,170,60)),
      ("KROM CAIR","tubuh dari logam cair",(26,10,60),(110,30,110)),("GRAVIR","garis ukir uang kertas",(15,59,58),(216,64,31)),("RISO KRONO","tiga tinta, jejak waktu",(29,79,196),(214,40,92))]
JUDUL="ALKIMORF"
def baca_jadwal(f):
    dur=0;s=[]
    for l in open(f):
        p=l.split()
        if not p:continue
        if p[0]=='DUR':dur=float(p[1])
        if p[0]=='GAYA':s.append((float(p[1]),int(p[2])))
    return dur,s
def bangun():
    b=os.path.join(tempfile.gettempdir(),'mesin_alkimorf')
    subprocess.run(['g++','-Ofast','-march=native','-fopenmp',os.path.join(D,'mesin.cpp'),'-o',b],check=True);return b
class Label:
    def __init__(s,W):
        s.k=W/1080;s.F=lambda f,z:ImageFont.truetype(os.path.join(A,f),int(z*s.k));s.c={}
    def huruf(s,teks,f,z):
        q=(teks,f,z)
        if q not in s.c:
            ft=s.F(f,z);L=[]
            for i,c in enumerate(teks):
                x=ft.getlength(teks[:i+1])-ft.getlength(c);im=Image.new('L',(int(z*1.5*s.k),int(z*1.5*s.k)));ImageDraw.Draw(im).text((int(z*.1*s.k),int(z*.05*s.k)),c,font=ft,fill=255);L.append((x-z*.1*s.k,np.array(im)))
            s.c[q]=(L,ft.getlength(teks))
        return s.c[q]
    def tulis(s,fr,teks,f,z,x,y,w,t,keluar=9,jeda=.022,tengah=False):
        L,lb=s.huruf(teks,f,z);x=(fr.shape[1]-lb)/2 if tengah else x*s.k;y*=s.k
        for i,(dx,m) in enumerate(L):
            u=np.clip((t-i*jeda)/.30,0,1);u=1-(1-u)**4;v=np.clip((keluar-i*.008)/.12,0,1);h=m.shape[0];of=int((1-u)*h*.95)+int((1-v)*-h*.95)
            g=np.zeros_like(m)
            if of>=h or of<=-h or u==0:continue
            if of>=0:g[of:]=m[:h-of]
            else:g[:h+of]=m[-of:]
            X=int(x+dx);Y=int(y);a0=max(0,X);a1=min(fr.shape[1],X+g.shape[1])
            if a1<=a0:continue
            r=fr[Y:Y+h,a0:a1].astype(np.float32);al=g[:r.shape[0],a0-X:a1-X,None].astype(np.float32)/255;fr[Y:Y+h,a0:a1]=(r*(1-al)+np.array(w,np.float32)*al).astype(np.uint8)
PLAT=[(12,10,30),(8,10,18),(92,15,28),(255,226,240),(241,230,204),(255,210,31)]
def plat(fr,k,x0,y0,x1,y1,w,u,v):
    a=1-(1-np.clip(u/.28,0,1))**4;b=np.clip(1-v/.12,0,1);p=x0+(x1-x0)*b;q=x0+(x1-x0)*a
    if q-p>1:cv2.rectangle(fr,(int(p*k),int(y0*k)),(int(q*k),int(y1*k)),w,-1)
def tempel(fr,t,lab,S,dur):
    i=max(k for k,(a,_) in enumerate(S) if a<=t+1e-6);a,g=S[i];b=S[i+1][0] if i+1<len(S) else dur;n,ket,w1,w2=GAYA[g];u=t-a
    if b-a<1:   # potongan cepat: judul bersama
        a0=min(x for k,(x,_) in enumerate(S) if (S[k+1][0] if k+1<len(S) else dur)-x<1 and x>1);_,lb=lab.huruf(JUDUL,'DelaGothicOne-Regular.ttf',100);lb/=lab.k;plat(fr,lab.k,540-lb/2-26,1452,540+lb/2+26,1592,PLAT[g],t-a0+.1,dur-t)
        lab.tulis(fr,JUDUL,'DelaGothicOne-Regular.ttf',100,0,1446,w1,t-a0,dur-t-.04,tengah=True);return
    c=f"{g+1:02d}/{len(GAYA):02d}  {ket}";k=lab.k;l1=lab.huruf(n,'DelaGothicOne-Regular.ttf',90)[1]/k;l2=lab.huruf(c,'DMMono-Medium.ttf',30)[1]/k
    plat(fr,k,60,1482,60+l1+48,1606,PLAT[g],u-.30,b-t);plat(fr,k,60,1428,60+l2+44,1482,w2,u-.40,b-t)
    lab.tulis(fr,c,'DMMono-Medium.ttf',30,82,1433,PLAT[g],u-.46,b-t-.02,.007);lab.tulis(fr,n,'DelaGothicOne-Regular.ttf',90,82,1476,w1,u-.36,b-t-.02)
def main():
    p=argparse.ArgumentParser();p.add_argument('--jadwal',required=True);p.add_argument('--musik');p.add_argument('--keluar',default='hasil');p.add_argument('--lebar',type=int,default=1080);p.add_argument('--fps',type=int,default=30);p.add_argument('--still');p.add_argument('--tanpa-label',action='store_true');o=p.parse_args()
    W=o.lebar;H=W*16//9;dur,S=baca_jadwal(o.jadwal);b=bangun();at=os.path.join(tempfile.gettempdir(),'atlas.raw');atlas.buat(os.path.join(A,'DelaGothicOne-Regular.ttf'),at);lab=Label(W)
    def jalan(f0,f1):return subprocess.Popen([b,str(W),str(H),str(o.fps),o.jadwal,at,str(f0),str(f1),'1'],stdout=subprocess.PIPE)
    def ambil(q):
        r=q.stdout.read(W*H*3);return np.frombuffer(r,np.uint8).reshape(H,W,3).copy() if len(r)==W*H*3 else None
    if o.still:
        L=[]
        for t in map(float,o.still.split(',')):
            f=int(round(t*o.fps));q=jalan(f,f+1);fr=ambil(q);q.wait()
            if not o.tanpa_label:tempel(fr,t,lab,S,dur)
            L.append(fr)
        cv2.imwrite(o.keluar+'.png',cv2.cvtColor(np.hstack(L),cv2.COLOR_RGB2BGR));return
    n=int(round(dur*o.fps));h5=W*5//4;y5=(H-h5)//2
    def enc(nama,h):
        m=['-i',o.musik,'-map','0:v','-map','1:a','-c:a','aac','-b:a','256k','-shortest'] if o.musik else []
        return subprocess.Popen(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s',f'{W}x{h}','-r',str(o.fps),'-i','-',*m,'-c:v','libx264','-preset','veryfast','-b:v','15M','-maxrate','20M','-bufsize','30M','-pix_fmt','yuv420p','-colorspace','bt709','-color_primaries','bt709','-color_trc','bt709','-movflags','+faststart',nama],stdin=subprocess.PIPE)
    e1,e2=enc(o.keluar+'_9x16.mp4',H),enc(o.keluar+'_4x5.mp4',h5);q=jalan(0,n)
    for i in range(n):
        fr=ambil(q)
        if fr is None:sys.exit(f'mesin berhenti di frame {i}')
        if not o.tanpa_label:tempel(fr,i/o.fps,lab,S,dur)
        e1.stdin.write(fr.tobytes());e2.stdin.write(fr[y5:y5+h5].tobytes())
        if i%60==0:print(i,'/',n,flush=True)
    for e in(e1,e2):
        e.stdin.close()
        if e.wait():sys.exit('ffmpeg gagal')
    print('SELESAI')
if __name__=='__main__':main()
