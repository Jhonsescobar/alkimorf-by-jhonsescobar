"""Alkimorf: campur suara dengan musik (musik mengecil saat ada suara).
by : Jhonsescobar
python3 campur.py folder_kerja   (butuh suara_bersih.wav dan musik.wav)"""
import sys,subprocess
import numpy as np
from scipy.io import wavfile
from scipy.signal import butter,sosfilt
d=sys.argv[1]
_,v=wavfile.read(d+'/suara_bersih.wav');_,m=wavfile.read(d+'/musik.wav')
v=v/32768.;m=m/32768.;n=len(v);m=m[:n]
if len(m)<n: m=np.pad(m,((0,n-len(m)),(0,0)))
e=np.sqrt(np.maximum(0,sosfilt(butter(1,30,'low',fs=48000,output='sos'),v*v)))
a=np.clip((e-.01)/.05,0,1);a=np.clip(sosfilt(butter(1,2.2,'low',fs=48000,output='sos'),a)*1.3,0,1)
x=np.tanh((m*(.62-.42*a)[:,None]+v[:,None])*1.05)/np.tanh(1.05)
f=int(.35*48000);x[-f:]*=np.linspace(1,0,f)[:,None]**.5
wavfile.write(d+'/campur.wav',48000,(np.clip(x,-1,1)*32767).astype(np.int16))
subprocess.run(['ffmpeg','-v','error','-y','-i',d+'/campur.wav','-af','loudnorm=I=-14:TP=-1.5:LRA=7','-ar','48000',d+'/final.wav'],check=True)
print(d+'/final.wav')
