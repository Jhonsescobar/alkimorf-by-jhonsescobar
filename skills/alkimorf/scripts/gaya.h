// Alkimorf - by : Jhonsescobar
// gaya.h : enam materi. Satu gaya = dua fungsi:
//   dasar(h,o,d,x,y,C)  -> warna linear per sinar (boleh melacak sinar lagi)
//   akhir(x,y,C,B)      -> membaca hasil dasar B untuk efek berbasis layar (tenun, titik cetak)
#pragma once
#include "lacak.h"
struct Ctx{Cam c;Pose P;Dunia D;float t;int W,H;float pix;const std::vector<Hit>*G;Pose bay[5];float bz[5];};
static const int NGAYA=6;
static inline v3 langitStudio(v3 d,float t){ // lingkungan pantul untuk krom
    float y=d.y;v3 a=mix(hex(0x2a1140),hex(0xff5a3c),ss(-.55f,.02f,y));a=mix(a,hex(0xd9907a),ss(-.02f,.10f,y));a=mix(a,hex(0x59c6e8),ss(.10f,.42f,y));a=mix(a,hex(0x16206e),ss(.40f,.95f,y));
    float b=ss(.86f,.93f,sinf(atan2f(d.x,d.z)*3+.6f+t*.25f))*ss(.05f,.2f,y)*ss(.95f,.6f,y);a=a*.66f;a+=V(1.7f)*b;a+=hex(0xff3ea5)*(1.1f*ss(.8f,1.f,sinf(atan2f(d.x,d.z)*2-1.2f))*ss(-.5f,.0f,y)*ss(.5f,.1f,y));return a;}
// ---------- 1 NEON HUJAN
static const unsigned NEON[6]={0xff2a6d,0x05d9e8,0xffb000,0xff3df0,0x39ff88,0x3d6bff};
static v3 kabutNeon(v3 d){float y=d.y;v3 a=mix(hex(0xb0306e)*.62f,hex(0x2a1a6a)*.55f,ss(-.02f,.22f,y));return mix(a,hex(0x05061a),ss(.15f,.7f,y));}
static v3 neon(const Hit&h,v3 o,v3 d,const Ctx&C,int ked){
    if(h.id==ID_LANGIT)return kabutNeon(d);
    v3 c=V(0),L1=norm(V(.85f,.35f,.35f)),L2=norm(V(-.8f,.45f,-.45f));v3 c1=hex(0x10b8ff)*1.9f,c2=hex(0xff2a78)*3.4f;
    if(h.id>=10){v3 al=h.id==ID_JAKET?hex(0x191b2c):h.id==ID_CELANA?hex(0x0c0d16):h.id==ID_HELM?hex(0xd9dde8)*.20f:h.id==ID_SYAL?hex(0xff5a1f)*.8f:h.id==ID_TAS?hex(0xf2c200)*.45f:h.id==ID_SEPATU?hex(0xe8e8f0)*.28f:hex(0x20222e);
        float ker=h.id==ID_JAKET||h.id==ID_CELANA?.45f:.22f;v3 n=h.n;if(h.id==ID_JAKET||h.id==ID_CELANA){float w=fbm(h.u*h.s*26,h.v*1.6f+h.s*40)-.5f;n=norm(n+V(w*.45f,w*.7f,w*.3f));}
        float a=cl(dot(n,L1)),b=cl(dot(n,L2)),fz=powf(1-cl(-dot(n,d)),3.f);v3 r=refl(d,n);
        c=al*(c1*a+c2*b+kabutNeon(n)*1.1f+V(.10f,.10f,.17f))*(.35f+.65f*h.ao);float g=ker<.3f?60.f:16.f;c+=(c1*powf(cl(dot(r,L1)),g)+c2*powf(cl(dot(r,L2)),g))*(ker<.3f?1.5f:.35f);c+=(c1*cl(.15f+dot(n,L1))+c2*cl(.25f+dot(n,L2)))*(fz*.8f*h.ao);
        if(h.id==ID_KACA){float l=ss(.35f,.5f,h.u)*ss(.66f,.5f,h.u);c=hex(0x05d9e8)*(1.0f+4.5f*l)+c*.4f;}
        if(h.id==ID_SOL)c=hex(0xff2a78)*2.6f;
        if(h.id==ID_JAKET&&h.s>.2f&&h.s<.32f&&h.u>.44f&&h.u<.56f)c=hex(0x05d9e8)*3.4f;
        if(h.id==ID_CELANA){float q=fabsf(fr(h.v/TAU+.25f)-.5f);if(q<.022f)c=hex(0xff2a78)*3.f;}
        if(h.id==ID_TAS&&fabsf(h.u-.5f)<.05f)c=hex(0xffb000)*4.f;}
    else if(h.id==ID_GEDUNG){int no=(int)h.s;v3 base=hex(0x0b0d20)*(.6f+.6f*h2(no,3));float fx=h.u/.95f,fy=h.v/1.25f;int ix=(int)floorf(fx),iy=(int)floorf(fy);float u=fr(fx),v=fr(fy);bool sisi=fabsf(h.n.y)<.5f;
        c=base*(.5f+.8f*cl(1-h.v/9.f))+hex(NEON[no%6])*(.05f*expf(-fabsf(h.v-4)*.35f));
        if(sisi&&h.v>2.6f){float w=ss(.12f,.16f,u)*ss(.88f,.84f,u)*ss(.2f,.24f,v)*ss(.86f,.82f,v);float k=h2(ix,iy,no);v3 wc=k>.93f?hex(NEON[(ix+iy+no)%6]):mix(hex(0xffa850),hex(0x86c8ff),h2(iy,ix,no+7));c+=wc*(w*(k>.62f?.12f+.75f*powf(h2(iy,no,ix),2)*(.55f+.45f*(fr(v*7)>.25f)):.02f));}
        if(sisi&&h.v<2.5f){float lb=h.u/2.6f;int il=(int)floorf(lb);float q=fr(lb);float s=ss(.06f,.09f,q)*ss(.94f,.91f,q);float k=h2(il,no,9);v3 kn=hex(NEON[(il+no)%6]);
            if(k>.45f){v3 dl=mix(hex(0xffb466),kn,.35f)*(.55f+.5f*k);float rak=fr(h.v/.42f)<.10f?.25f:1.f;float br=.45f+.55f*(h2((int)(h.u*9),(int)(h.v/.42f),no)>.35f);c+=dl*(s*ss(.75f,.8f,h.v)*ss(2.05f,2.f,h.v)*rak*br*.9f);if(h.v<.75f)c+=dl*(s*.10f);}
            else c+=V(.05f,.055f,.075f)*(s*(.5f+.5f*(fr(h.v*7)>.2f))*ss(2.1f,2.05f,h.v));
            if(h.v>2.08f&&h.v<2.42f)c+=kn*(s*(k>.3f?.75f:.12f)*(.5f+.5f*(fr(h.u*2.2f)>.3f)));}
        if(sisi&&h2(no,8)>.45f&&fabsf(h.v-2.55f)<.028f)c+=hex(NEON[(no+2)%6])*2.4f;if(sisi&&h2(no,12)>.6f&&h.u<.10f&&h.v>2.6f)c+=hex(NEON[(no+4)%6])*2.6f;}
    else if(h.id==ID_PAPAN){int no=(int)h.s;v3 k=hex(NEON[no%6]);float fl=h1(no)>.8f?(.7f+.3f*(fr(sinf(floorf(C.t*12)*7.7f+no)*91)>.3f)):1.f;if(fabsf(h.n.z)>.5f){float a=bacaPapan(no,h.u,h.v);float e=std::max(fabsf(h.u-.5f)*2,0.f),q=std::max(e,1-(1-fabsf(h.v-.5f)*2)*2.7f);c=k*(.10f+4.2f*a*fl+3.4f*ss(.90f,.94f,q)*ss(1.f,.97f,q));}else c=k*.8f;}
    else if(h.id==ID_LANTAI){float wx=h.p.x,wz=h.p.z+C.D.gz;float wzl=wz-PJ*floorf(wz/PJ);float pd=ss(.40f,.62f,fbm(wx*.55f+3,wzl*.42f));v3 as=hex(0x0d0e1a)*(.6f+.7f*noise(wx*38,wzl*38));
        float gar=fabsf(wx+1.5f)<.055f&&fr(wzl/3.25f)<.55f?1.f:0.f;as+=V(.30f,.32f,.40f)*gar*(1-.6f*pd);float sh=bayang(h.p+V(0,.004f,0),norm(V(.3f,1.f,.25f)),C.P);c=as*(.5f+.9f*sh);
        if(ked==0){float rp=0;v3 g=V(0);for(int q=0;q<3;q++){float cx=floorf(wx*1.6f)+q%2,cz=floorf(wzl*1.6f)+q/2;float a=h2((int)cx,(int)cz,3),b=h2((int)cx,(int)cz,5);v3 e=V(wx-(cx+a)/1.6f,0,wzl-(cz+b)/1.6f);float l=len(e),ph=fr(C.t*1.5f+a*3);rp=sinf((l-ph*.45f)*70)*expf(-fabsf(l-ph*.45f)*22)*(1-ph);g+=e*(rp/(l+.02f));}
            float far=expf(-h.t*.10f);v3 n=norm(V((noise(wx*9,wzl*5)-.5f)*(.10f-.075f*pd)+g.x*.12f*pd*far,1,(noise(wx*9+40,wzl*5)-.5f)*(.16f-.12f*pd)+g.z*.12f*pd*far));
            v3 r=refl(d,n);if(r.y<.01f)r.y=.01f;r=norm(r);Hit k=lacak(h.p+V(0,.003f,0),r,C.P,C.D);v3 rc=neon(k,h.p,r,C,1);float F=mix(.10f,.42f,pd)+.55f*powf(1-cl(-d.y),4.f);c+=rc*cl(F,0,.92f);}}
    float f=1-expf(-h.t*.032f);return mix(c,kabutNeon(V(d.x,std::max(d.y,.0f),d.z)),f);}
// ---------- 2 TITIK LIDAR
static v3 lidar(const Hit&h,v3 o,v3 d,const Ctx&C){v3 lt=hex(0x04060d);if(h.id==ID_LANGIT)return lt;
    bool sub=h.id>=10;v3 S=sub?V(1.2f,1.25f,3.2f):V(0,1.9f,0);v3 q=h.p-S;float r=len(q),el=asinf(cl(q.y/r,-1,1)),az=atan2f(q.x,q.z);
    float dE=sub?.0072f:.0135f,dA=sub?.0052f:.0070f;float ij=el/dE+(sub?C.t*2.4f:0),ia=az/dA;int je=(int)floorf(ij);ia+=h2(je,5)*1.f;
    float fz=std::max(.12f,-dot(h.n,d));float px=h.t*C.pix;float me=dE*r,ma=dA*r;v3 sd=q*(1/r);float ce=std::max(.10f,sqrtf(std::max(0.f,1-powf(dot(h.n,V(-sd.x*sd.y,1-sd.y*sd.y,-sd.z*sd.y)*(1/sqrtf(std::max(1e-3f,1-sd.y*sd.y)))),2))));
    float a=(fr(ij)-.5f)*me/std::max(ce,.2f),b=(fr(ia)-.5f)*ma;float R=std::max(px*(sub?1.35f:1.15f),sub?.0032f:.004f);float l=sqrtf(a*a+b*b);float dot_=ss(R+px*.9f,R-px*.2f,l);
    float sp=std::min(me/std::max(ce,.2f),ma)/px;dot_=mix(.30f,dot_,ss(1.6f,3.4f,sp));if(!sub&&h2(je,(int)floorf(ia),(int)(C.t*15))>.93f)dot_=0;
    float hgt=cl(h.p.y/ (sub?1.95f:11.f));v3 col=sub?mix(mix(hex(0xff2e63),hex(0xffa41b),ss(0,.5f,hgt)),hex(0xfff6c8),ss(.45f,1,hgt)):mix(mix(hex(0x3a2bd6),hex(0x12b5cb),ss(0,.35f,hgt)),hex(0x7dffb2),ss(.3f,1.f,hgt));
    float sw=fr(C.t*.75f);float R0=sw*34;float hd=sqrtf(h.p.x*h.p.x+h.p.z*h.p.z);float gel=expf(-fabsf(hd-R0)*.9f)*(hd<R0?1.f:.0f);
    float I=sub?(.55f+1.2f*fz+(h.id==ID_KACA?2.2f:0)+(h.id==ID_SOL?1.6f:0)):(.42f+2.6f*gel)*expf(-h.t*.018f);v3 dasar=sub?col*.045f*fz:V(0);if(h.id==ID_PAPAN)I*=1+2.4f*bacaPapan((int)h.s,h.u,h.v);return lt+dasar+col*(dot_*I);}
// ---------- 3 TENUN : dasar memberi warna datar, akhir menenun
static const unsigned BENANG[7]={0x170a10,0x5c0f1c,0xb3202c,0xe39a2d,0xf4e6c6,0x1f3a5f,0x2f7f78};
static v3 tenunDasar(const Hit&h,v3 o,v3 d,const Ctx&C){auto B=[](int i){return hex(BENANG[i]);};
    if(h.id==ID_LANGIT){float a=atan2f(d.x,d.z),e=asinf(d.y);float u=a*9,v=e*13+C.t*.0f;float k=fabsf(fr(u)-.5f)+fabsf(fr(v)-.5f);int j=((int)floorf(v)%2+2)%2;return k<.10f?B(3):k<.24f?B(j?1:5):B(0);}
    if(h.id>=10&&-dot(h.n,d)<.24f)return B(0);
    float l=dot(h.n,norm(V(.55f,.6f,.5f)));
    if(h.id>=10){int lv=l*h.ao>.42f?2:l*h.ao>.02f?1:0;static const int T[9][3]={{2,3,4},{5,6,6},{3,4,4},{3,4,4},{5,6,6},{2,2,3},{3,4,4},{2,2,3},{5,6,6}};int k=h.id-10;
        if(h.id==ID_JAKET){float s=fr(h.u*h.s*11.f);if(s<.22f&&h.u>.01f&&h.u<.99f)return B(2);float z=fabsf(fr(h.v/TAU*8)-.5f)*2;if(s>.40f&&s<.86f&&fabsf((s-.63f)/.23f)<1-z)return B(lv?2:1);}
        if(h.id==ID_CELANA){float s=fr(h.u*h.s*9.f);if(s<.16f&&h.u>.01f&&h.u<.99f)return B(lv?4:3);}
        if(h.id==ID_SYAL&&fr(h.u*2)<.5f)return B(lv?4:3);return B(T[k][lv]);}
    if(h.id==ID_LANTAI){float wz=h.p.z+C.D.gz,wx=h.p.x;float sh=bayang(h.p+V(0,.004f,0),norm(V(.35f,1,.3f)),C.P);float v=fr(wz/1.3f),u=fr(wx/1.3f+.5f);float k=fabsf(u-.5f)+fabsf(v-.5f);v3 c=fabsf(wx)>3.2f?(fr(wz/.65f)<.5f?B(2):B(0)):k<.12f?B(3):k<.20f?B(0):k<.30f?B(2):v<.06f?B(3):B(1);return sh<.5f?mix(c,B(0),.72f):c;}
    int no=(int)h.s;if(h.id==ID_PAPAN)return bacaPapan(no,h.u,h.v)>.4f?B(3):B(1);
    int pl=no%4;int a=pl==0?5:pl==1?0:pl==2?0:5,b=pl==0?0:pl==1?1:pl==2?5:1;float u=h.u/1.1f,v=h.v/1.1f;int m=((int)floorf(v))%4;if(m==0){float z=fabsf(fr(u*1.f)-.5f)*2;return fr(v)<z?B(b):B(a);}if(m==2){float k=fabsf(fr(u)-.5f)+fabsf(fr(v)-.5f);return k<.12f?B(3):k<.38f?B(b):B(a);}return fr(v)<.18f?B(b):l>0.1f?B(a):mix(B(a),B(0),.5f);}
static v3 tenunAkhir(int x,int y,const Ctx&C,const std::vector<v3>&B){const float S=C.W/150.f;int ix=(int)(x/S),iy=(int)(y/S);float u=x/S-ix-.5f,v=y/S-iy-.5f;int cx=std::min(C.W-1,(int)((ix+.5f)*S)),cy=std::min(C.H-1,(int)((iy+.5f)*S));v3 c=B[(size_t)cy*C.W+cx];
    bool lus=((ix+iy)&3)!=0;                       // kepar 3/1: benang pakan dominan
    if(!lus)c=mix(c,hex(BENANG[0]),.55f);float a=lus?v:u,b=lus?u:v;float gel=sinf(a*PI);(void)gel;
    float tb=.47f-.05f*b*b*4;float pr=1-powf(fabsf(a)/tb,2.4f);if(pr<0)return hex(0x0a0406)*.5f;float ser=h2(lus?x:y,(int)((a+.5f)*S*.7f)+iy*31,ix*7);float pil=.5f+.5f*sinf((a*2.6f+b*1.4f)*TAU);
    float sin=powf(cl(pr),.6f)*(.62f+.30f*(1-b*b*2.2f))+.16f*pil*pr+.14f*(ser-.5f);float lip=1+.16f*sinf(x*.0052f+y*.0021f+C.t*1.3f)+.10f*sinf(y*.0061f-x*.002f-C.t*.9f);float var=.90f+.2f*h2(iy,3)*(lus?1:0)+.1f*h2(ix,8);return c*(sin*lip*var*1.32f)+V(.05f)*powf(cl(pr),6)*pil*(lip-.7f);}
// ---------- 4 KROM CAIR
static v3 krom(const Hit&h,v3 o,v3 d,const Ctx&C,int ked){
    auto lat=[&](v3 q){v3 a=mix(hex(0xffc9a3),hex(0xf28bb1),ss(-.02f,.20f,q.y));a=mix(a,hex(0x6d6fe0),ss(.14f,.60f,q.y));float s=len(norm(q)-norm(V(-.25f,.18f,-1.f)));float m=len(norm(q)-norm(V(.55f,.20f,.9f)));a+=hex(0xfff0d0)*(1.3f*ss(.235f,.230f,std::min(s,m))+.5f*expf(-std::min(s,m)*5));return a;};
    if(h.id==ID_LANGIT||h.id==ID_GEDUNG||h.id==ID_PAPAN)return lat(d);
    float T=C.t;
    if(h.id>=10){v3 p=h.p;v3 n=h.n;float k=9.f;v3 w=V(sinf(p.y*k*1.7f+T*5+sinf(p.z*k)),sinf(p.z*k*1.3f-T*4+sinf(p.x*k*1.4f)),sinf(p.x*k*1.6f+T*4.5f+sinf(p.y*k*1.1f)));n=norm(n+w*.10f+V(sinf(p.y*47-T*9),sinf(p.z*41+T*7),sinf(p.x*43))*.022f);
        v3 r=refl(d,n);v3 c=langitStudio(r,T);float F=powf(1-cl(-dot(n,d)),3.2f);float ph=dot(n,d)*5.5f+p.y*2.4f+T*.8f;v3 ir=V(.5f+.5f*cosf(ph),.5f+.5f*cosf(ph+2.1f),.5f+.5f*cosf(ph+4.2f));
        c=c*mix(V(.88f,.90f,.97f),ir*1.3f+V(.25f),.30f+.35f*F);if(r.y<0&&h.p.y<1.2f)c=mix(c,c*V(1.05f,.75f,.9f),.4f);c=c*(.22f+.78f*h.ao)+lat(r)*(.35f*F);if(h.id==ID_KACA)c=c*.25f+hex(0x12061e)*.6f+V(1.6f)*powf(cl(dot(r,norm(V(.4f,.7f,.6f)))),40);return c;}
    float x=h.p.x,z=h.p.z;float a=0,b=0;for(int i=0;i<5;i++){float te=(floorf((T)/(LANGKAH*.5f))-i)*(LANGKAH*.5f);float ag=T-te;if(ag<0)continue;int s=((int)roundf(te/(LANGKAH*.5f))%2+2)%2;float cx=s?.10f:-.10f,cz=.18f-LAJU*ag;float dx=x-cx,dz=z-cz,l=sqrtf(dx*dx+dz*dz)+1e-3f;float R=ag*2.0f;float w=cosf((l-R)*16)*expf(-powf((l-R)*2.6f,2))*expf(-ag*1.1f)*.36f;a+=w*dx/l;b+=w*dz/l;}
    float zz=z+C.D.gz;zz=zz-PJ*floorf(zz/PJ);float f=1/(1+h.t*.10f);a+=(.05f*sinf(x*3.1f+zz*TAU*.8f/6.5f*4+T*2)+.03f*sinf(x*7-T*3))*f;b+=(.06f*sinf(zz*TAU/3.25f*2+x*1.7f)+.03f*sinf(zz*TAU/3.25f*5-x*3+T*2))*f;
    v3 n=norm(V(a,1,b));v3 r=refl(d,n);r.y=fabsf(r.y)+.004f;r=norm(r);v3 c;if(ked==0){Hit k=lacak(h.p+V(0,.004f,0),r,C.P,C.D);c=k.id>=10?krom(k,h.p,r,C,1):lat(r);}else c=lat(r);
    float F=.72f+.28f*powf(1-cl(-d.y),2);return mix(c*V(.92f,.84f,.98f)*F,lat(V(d.x,0,d.z)),1-expf(-h.t*.02f));}
// ---------- 5 GRAVIR : garis ukir mengikuti bentuk
static inline float garis(float f,float df,float leb){float g=fabsf(fr(f)-.5f);return ss(leb*.5f+df*.75f,leb*.5f-df*.75f,g);} // leb 0..1 = porsi tinta
static v3 gravir(const Hit&h,v3 o,v3 d,const Ctx&C){v3 ker=hex(0xf1e6cc),ti=hex(0x0f3b3a),aks=hex(0xd8401f);float tb=0;v3 tw=ti;
    float px=h.t*C.pix;v3 L=norm(V(.6f,.65f,.55f));
    if(h.id==ID_LANGIT){float a=atan2f(d.x,d.z),e=asinf(d.y);v3 k=norm(C.P.kepala-C.c.o);float kx=dot(d,C.c.r)/dot(d,C.c.f)-dot(k,C.c.r)/dot(k,C.c.f),ky=dot(d,C.c.u)/dot(d,C.c.f)-dot(k,C.c.u)/dot(k,C.c.f);float r=sqrtf(kx*kx+ky*ky),th=atan2f(ky,kx);(void)a;(void)e;
        float w=r*46+.55f*sinf(th*18+C.t*1.2f+r*20)*ss(.08f,.3f,r);tb=garis(w,46*C.pix*1.5f,.20f+.10f*sinf(th*9-C.t))*ss(.13f,.16f,r);float w2=r*46+.55f*sinf(-th*18+C.t*.8f+r*14);tb=std::max(tb,.55f*garis(w2,46*C.pix*1.5f,.14f)*ss(.13f,.16f,r));tb*=.62f*ss(1.1f,.35f,r)+.12f;return mix(ker,ti,tb);}
    if(h.id>=10){float l=cl(dot(h.n,L)*.62f+.38f)*(.30f+.70f*h.ao);float to=1-l;if(h.id==ID_CELANA)to=to*.75f+.28f;if(h.id==ID_HELM||h.id==ID_SEPATU)to*=.72f;if(h.id==ID_SARUNG||h.id==ID_SOL)to=to*.6f+.42f;if(h.id==ID_SYAL)tw=aks;
        float ce=std::max(.25f,-dot(h.n,d));float jr=.0118f;float s=h.id==ID_HELM||h.id==ID_KACA?(h.p.y-C.P.kepala.y):h.u*h.s;s+=.006f*sinf(h.v*2.f+h.s*30);float f1_=s/jr,df=px/jr/ce;tb=garis(f1_,df,cl(.10f+to*.98f));
        if(to>.50f){float g=(h.p.x+h.p.y*1.1f+h.p.z*.8f)/(jr*1.05f);tb=std::max(tb,garis(g,px/jr/ce*1.6f,cl((to-.50f)*1.35f)));}
        if(h.id==ID_KACA){float e=ss(.55f,.62f,h.u)*ss(1.4f,.9f,fabsf(h.v+.35f));tb=1-.85f*e*garis(h.v*9,px*60,.5f);tw=ti*.6f;}
        float si=-dot(h.n,d);tb=std::max(tb,ss(.26f,.10f,si));return mix(ker*1.03f,tw,cl(tb));}
    if(h.id==ID_LANTAI){float wz=h.p.z+C.D.gz;float sh=bayang(h.p+V(0,.004f,0),norm(V(.6f,.75f,.5f)),C.P);float ce=std::max(.02f,-d.y);float jr=.075f;float to=.16f+.55f*(1-sh);float df=px/jr/ce;float k=garis(wz/jr+.25f*sinf(h.p.x*2.f),df,to);k=mix(k,to,ss(.35f,.9f,df));if(sh<.6f){float dj=px/.03f/std::max(.3f,ce);k=std::max(k,mix(garis(h.p.x/.03f+wz/.05f,dj/ce*.5f,.45f),.45f,ss(.4f,1.f,dj/ce*.5f)));}return mix(ker,ti,cl(k)*expf(-h.t*.028f));}
    int no=(int)h.s;float to=.20f+.42f*cl(.5f-.6f*dot(h.n,L))+.16f*h2(no,2);float f=h.v,jr=.11f;
    if(h.id==ID_PAPAN){float a=fabsf(h.n.z)>.5f?bacaPapan(no,h.u,h.v):0;float k=garis(h.p.y/.05f,px/.05f,.5f);k=mix(k,.5f,ss(.4f,1.f,px/.05f));return mix(mix(ker,aks,a),ti,a>.4f?0:.75f*k+.2f);}
    float u=fr(h.u/1.1f),v=fr(h.v/1.35f);bool jen=u>.22f&&u<.78f&&v>.2f&&v<.82f&&h.v>1.4f;if(jen){to=cl(to+.42f);f=h.v+h.u*.6f;}float df=px/jr/std::max(.25f,fabsf(dot(h.n,d)));float k=garis(f/jr,df,to);k=mix(k,to,ss(.35f,.85f,df));return mix(ker,ti,k*(.25f+.75f*expf(-h.t*.045f)));}
// ---------- 6 RISO KRONO : dasar menyimpan pekat tiga tinta (kuning, merah muda, biru)
static v3 risoDasar(const Hit&h,v3 o,v3 d,const Ctx&C){float K=0,M=0,B=0;v3 L=norm(V(.55f,.65f,.5f));
    v3 k=norm(V(0,1.45f,-.3f)-C.c.o);float kx=dot(d,C.c.r)/dot(d,C.c.f)-dot(k,C.c.r)/dot(k,C.c.f),ky=dot(d,C.c.u)/dot(d,C.c.f)-dot(k,C.c.u)/dot(k,C.c.f);float r=sqrtf(kx*kx+ky*ky);
    float mat=ss(.272f,.268f,r);
    if(h.id==ID_LANGIT||h.id==ID_GEDUNG||h.id==ID_PAPAN){K=mat;M=mat*cl(.10f+(.10f-ky)*2.1f);if(h.id==ID_LANGIT){B=.10f*cl(.4f+d.y);}else if(mat<.5f){int no=(int)h.s;float j=expf(-h.t*.03f);float u=fr(h.u/1.2f),v=fr(h.v/1.5f);float w=u>.25f&&u<.75f&&v>.25f&&v<.8f;B=(.30f+.45f*j*cl(.6f-.5f*dot(h.n,L)))*(w?.45f:1.f);K*=.0f;M=.10f+.25f*h2(no,4);if(h.id==ID_PAPAN){float a=fabsf(h.n.z)>.5f?bacaPapan(no,h.u,h.v):0;B=.15f;M=1-a;K=.9f;}}}
    if(h.id==ID_LANTAI){float wz=h.p.z+C.D.gz;float sh=bayang(h.p+V(0,.004f,0),norm(V(.4f,1,.2f)),C.P);K=.55f;M=.10f+.20f*(fr(wz/1.625f)<.5f);B=.12f+.80f*(1-sh);}
    float tm=h.id>=10?h.t:1e4f;
    for(int i=4;i>=0;i--){Hit g;g.id=0;g.ao=1;v3 oo=o-V(0,0,C.bz[i]);if(lacakSubjek(oo,d,C.bay[i],tm,g,true)){float l=cl(dot(g.n,L)*.6f+.4f);float a=(1-l)*.55f+.30f-.045f*i;K=0;if(i%2==0){M=a+.10f;B=.05f;}else{M=.04f;B=a+.05f;}float si=-dot(g.n,d);if(si<.28f){if(i%2==0)M=1;else B=.9f;}}}
    if(h.id>=10){float l=cl(dot(h.n,L)*.62f+.38f)*(.35f+.65f*h.ao);float to=1-l;K=0;M=0;B=0;switch(h.id){case ID_JAKET:M=.55f+.45f*to;B=ss(.45f,.95f,to)*.95f;K=.35f;if(h.u>.01f&&h.u<.99f&&fr(h.u*h.s*7)<.14f)M*=.1f,K=0;break;case ID_CELANA:B=.55f+.6f*to;M=.10f;break;case ID_HELM:K=.10f+.2f*to;M=ss(.4f,.9f,to)*.6f;B=ss(.5f,1.f,to)*.7f;break;case ID_KACA:B=1;M=.8f*ss(.6f,.3f,h.u);break;case ID_SYAL:K=1;M=.25f+.6f*to;break;case ID_TAS:K=1;B=.2f+.6f*to;break;case ID_SOL:M=1;B=.3f;break;default:B=.35f+.6f*to;K=.2f;}}
    return V(cl(K),cl(M),cl(B));}
static v3 risoAkhir(int x,int y,const Ctx&C,const std::vector<v3>&B){v3 ker=hex(0xf6f0e2);static const float an[3]={0.f,1.309f,.262f},ox[3]={4,-3,0},oy[3]={-3,4,0};static const unsigned T[3]={0xffd21f,0xff4a7d,0x1d4fc4};v3 c=ker*(.985f+.03f*h2(x/2,y/2,9));float per=C.W/108.f;
    for(int i=0;i<3;i++){float ax=ox[i]*C.W/1080.f+sinf(floorf(C.t*12)*3.1f+i)*.9f,ay=oy[i]*C.W/1080.f+cosf(floorf(C.t*12)*2.3f+i)*.9f;int X=(int)cl(x+ax,0,C.W-1),Y=(int)cl(y+ay,0,C.H-1);v3 q=B[(size_t)Y*C.W+X];float a=i==0?q.x:i==1?q.y:q.z;if(a<.015f)continue;float ca=cosf(an[i]),sa=sinf(an[i]);float u=(x*ca+y*sa)/per*TAU,v=(-x*sa+y*ca)/per*TAU;float s=.5f+.25f*(cosf(u)+cosf(v));float cov=a>.985f?1.f:ss(1-a-.10f,1-a+.10f,s);float bt=.90f+.10f*noise(x*.6f+i*50,y*.6f)-.55f*(h2(x,y,i+3)>.985f)-.12f*fbm(x*.012f+i*9,y*.012f);v3 t=hex(T[i]);c=c*mix(V(1),t,cov*bt);}
    return c;}
static inline v3 dasar(int g,const Hit&h,v3 o,v3 d,const Ctx&C){switch(g){case 0:return neon(h,o,d,C,0);case 1:return lidar(h,o,d,C);case 2:return tenunDasar(h,o,d,C);case 3:return krom(h,o,d,C,0);case 4:return gravir(h,o,d,C);default:return risoDasar(h,o,d,C);}}
static inline v3 akhir(int g,int x,int y,const Ctx&C,const std::vector<v3>&B){return g==2?tenunAkhir(x,y,C,B):g==5?risoAkhir(x,y,C,B):B[(size_t)y*C.W+x];}
static const bool HALUS[NGAYA]={true,false,false,true,true,false};   // supersampling tepi
static const float MEKAR[NGAYA]={.85f,.80f,0,.12f,0,0};              // bloom
static const bool FILM[NGAYA]={true,true,false,true,false,false};    // tonemap
