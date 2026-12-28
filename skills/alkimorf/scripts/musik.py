# Alkimorf - by : Jhonsescobar
"""Musik loop 180 bpm (satu ketuk = satu langkah kaki). Tekstur suara berganti di tiap gaya.
python3 musik.py jadwal_contoh.txt musik.wav"""
import sys,math,numpy as np
from scipy.signal import butter,sosfilt,fftconvolve
from scipy.io import wavfile
from rakit import baca_jadwal
sr=48000;D,S=baca_jadwal(sys.argv[1]);N=int(round(sr*D));BT=1/3;rng=np.random.default_rng(5);X=np.zeros((2,N));RV=np.zeros((2,N))
tt=lambda d:np.arange(int(d*sr))/sr;f=lambda m:440*2**((m-69)/12)
def bp(x,a,b):return sosfilt(butter(2,[a,b],'band',fs=sr,output='sos'),x)
def lp(x,a):return sosfilt(butter(2,a,'low',fs=sr,output='sos'),x)
def put(s,t,g=1,p=0,r=.2):
    k=(np.arange(len(s))+int(round((t%D)*sr)))%N;a=(p+1)*math.pi/4
    for c,h in enumerate((math.cos(a),math.sin(a))):np.add.at(X[c],k,s*g*h);np.add.at(RV[c],k,s*g*h*r)
ns=lambda d:rng.normal(size=int(d*sr))
def kick():t=tt(.38);return np.tanh(2.2*np.sin(2*math.pi*(46*t+13*(1-np.exp(-t*30))))*np.exp(-t*9))
def snare():t=tt(.28);return bp(ns(.28),900,9000)*np.exp(-t*17)*1.1+np.sin(2*math.pi*190*t)*np.exp(-t*26)*.7
def hat(d=30):t=tt(.12);return bp(ns(.12),7000,16000)*np.exp(-t*d)
def reese(m,d):
    t=tt(d);x=sum(2*((f(m)*q*t+p)%1)-1 for q,p in((1,0),(1.007,.3),(.993,.6),(.5,.1)))/3;n=len(t);a=lp(x,260);b=lp(x,1100);w=.5+.5*np.sin(2*math.pi*1.5*t-1.2);return np.tanh((a*(1-w)+b*w)*1.5)*np.minimum(1,t/.01)*np.minimum(1,(d-t)/.03)
def saw(m,d,c=2600):t=tt(d);x=sum(2*((f(m)*q*t+i*.21)%1)-1 for i,q in enumerate((1,1.006,.994,1.011,.989)))/5;return lp(x,c)*np.minimum(1,t/.25)*np.minimum(1,(d-t)/.3)
def fm(m,d=.5,i=3,r=3.01,k=9):t=tt(d);w=2*math.pi*f(m);return np.sin(w*t+i*np.exp(-t*k*1.4)*np.sin(w*r*t))*np.exp(-t*k)*np.minimum(1,t/.002)
def wus(d,naik=True):t=tt(d);u=t/d;x=ns(d);e=u**2.5 if naik else (1-u)**2.2;return (bp(x,300,1800)*(1-u)+bp(x,1500,9000)*u)*e
def boom():t=tt(1.4);return np.sin(2*math.pi*(36*t+10*(1-np.exp(-t*14))))*np.exp(-t*3.2)
def langkah(g,i):
    if g==0:t=tt(.22);return bp(ns(.22),700,6000)*np.exp(-t*22)*np.minimum(1,t/.006)*.8
    if g==1:return fm(98+(i%3)*5,.12,1,2,40)*.5
    if g==2:t=tt(.1);return sum(np.sin(2*math.pi*q*t)*np.exp(-t*c) for q,c in((620,55),(1480,80),(2350,110)))*.8
    if g==3:t=tt(.35);return np.sin(2*math.pi*(420*t+260*t*t*3))*np.exp(-t*14)*.8
    if g==4:t=tt(.16);return bp(ns(.16),2500,8000)*np.sin(math.pi*np.minimum(1,t/.16))**2*.9
    t=tt(.18);return (np.sin(2*math.pi*92*t)*np.exp(-t*22)+bp(ns(.18),1500,5000)*np.exp(-t*60)*.7)
AK=[(38,(62,65,69,76)),(34,(58,62,65,69)),(31,(58,62,67,70)),(41,(60,65,69,72)),(33,(57,62,64,69)),(38,(62,65,69,74))];SK=[74,76,77,81,84,86,88,89]
P=[(0,.9),(2.5,.7),(4,0),(6.5,.8),(8,.9),(10.5,.7)]
for k,(t0,g) in enumerate(S):
    t1=S[k+1][0] if k+1<len(S) else D
    if t1-t0>1:
        ro,ch=AK[g];n=int(round((t1-t0)/BT));put(boom(),t0,.55,0,.3);put(wus(.7,False),t0,.16,.2,.4);put(wus(1.0),t1-1.0,.20,-.2,.4)
        for m in ch:put(saw(m,t1-t0+.2,3200 if g in(0,3) else 1900),t0,.040,rng.uniform(-.7,.7),.6)
        for a,b in[(q+o,b) for o in range(0,n,12) for q,b in((0,4),(4,2.5),(6.5,1.5),(8,4)) if q+o<n]:put(reese(ro+(0 if a%12!=6.5 else 3),min(b,n-a)*BT-.02),t0+a*BT,.27,0,.05)
        for i in range(n):
            t=t0+i*BT;put(langkah(g,i),t,.17,-.35 if i%2 else .35,.35)
            for j in(0,.5):put(hat(28 if j else 45),t+j*BT,.075 if j else .05,.3,.08)
            if i%4==2:put(snare(),t,.34,0,.22)
            if i in(9,11):put(snare(),t+BT*.5,.12,.3,.2)
        for a in[q+o for o in range(0,n,12) for q,_ in P if q!=4 and q+o<n]:
            if True:put(kick(),t0+a*BT,.52,0,.03)
        for i in range(n*2):
            if g in(1,4) or i%4!=3:
                m=SK[(i*3+g*2+(i//8))%8] if g!=2 else [74,77,81,77,86,81][i%6];put(fm(m+(12 if g==1 else 0),.45,[2.5,1.2,4,2,1.5,3][g],[2.01,7.02,1.41,3.5,5,1.0][g],[8,14,12,5,13,10][g]),t0+i*BT/2,.075,.6*math.sin(i*1.9),.5)
    else:
        put(kick(),t0,.55,0,.05);put(snare(),t0+BT/2,.22,0,.25);put(langkah(g,0),t0,.25,0,.4);put(reese(AK[g][0],BT-.02),t0,.30,0,.05)
        for m in AK[g][1]:put(fm(m+12,.4,3,2,7),t0,.07,rng.uniform(-.6,.6),.5)
put(wus(2.0),D-2.0,.22,0,.4)
t=tt(1.6);ir=np.stack([bp(ns(1.6),300,8000)*np.exp(-t*4) for _ in(0,1)]);ir/=np.sqrt((ir**2).sum(1,keepdims=True))
for c in(0,1):
    w=fftconvolve(RV[c],ir[c]);X[c,:]+=w[:N]*.7;X[c,:len(w)-N]+=w[N:]*.7
x=np.tanh(X*1.5/np.percentile(np.abs(X),99.7)*.62);x*=.84/np.abs(x).max();wavfile.write(sys.argv[2],sr,(x.T*32767).astype(np.int16))
