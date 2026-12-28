# Alkimorf - by : Jhonsescobar
"""Membuat atlas teks papan nama (8 kata, huruf menurun) menjadi berkas mentah 128x384 per kata."""
import sys
from PIL import Image,ImageDraw,ImageFont
KATA=["KOPI","MIE","24JAM","SERVIS","WARNET","PULSA","NASI","TAMBAL"]
def buat(font,keluar,kata=KATA):
    W,H=128,384;out=b""
    for w in (kata*8)[:8]:
        im=Image.new("L",(W,H));d=ImageDraw.Draw(im);n=len(w);kot=(H-44)/n;s=int(min(kot*.92,92));f=ImageFont.truetype(font,s)
        for i,c in enumerate(w):
            b=d.textbbox((0,0),c,font=f);d.text((W/2-(b[0]+b[2])/2,22+kot*(i+.5)-(b[1]+b[3])/2),c,font=f,fill=255)
        out+=im.tobytes()
    open(keluar,"wb").write(out)
if __name__=="__main__":buat(sys.argv[1],sys.argv[2])
