// Alkimorf - by : Jhonsescobar
// subjek_pelari.h : subjek contoh. Ganti file ini untuk subjek lain; cukup sediakan
// struct Pose, buatPose(t), petaSubjek(p,pose), infoSubjek(p,pose,hit), titikTulang(t,k,u), KOTAK_MIN/MAX.
#pragma once
#include "inti.h"
static const float LANGKAH=2.f/3.f; static float LAJU=5.0f;// satu siklus (2 langkah), meter/detik
static const v3 KOTAK_MIN={-.75f,-.02f,-1.75f},KOTAK_MAX={.75f,2.15f,.95f};
struct Ruas{v3 a,ba;float r1,r2,l2,rr,a2,il2,L;int id,g;}; // g: 0 kain (menyatu), 1 terpisah, 2 syal
struct Pose{Ruas R[40];int n;v3 kepala,kf,ku,kr;v3 tas;float yaw;v3 j[24];};
static void tambah(Pose&P,v3 a,v3 b,float r1,float r2,int id,int g){Ruas&q=P.R[P.n++];q.a=a;q.ba=b-a;q.r1=r1;q.r2=r2;q.l2=dot(q.ba,q.ba);q.rr=r1-r2;q.a2=q.l2-q.rr*q.rr;q.il2=1.f/q.l2;q.L=sqrtf(q.l2);q.id=id;q.g=g;}
static inline float dRuas(const Ruas&q,v3 p){ // kerucut membulat (rumus Inigo Quilez)
    v3 pa=p-q.a;float y=dot(pa,q.ba),z=y-q.l2;v3 c=pa*q.l2-q.ba*y;float x2=dot(c,c),y2=y*y*q.l2,z2=z*z*q.l2,k=(q.rr>0?1.f:-1.f)*q.rr*q.rr*x2;
    if((z>0?1.f:-1.f)*q.a2*z2>k)return sqrtf(x2+z2)*q.il2-q.r2; if((y>0?1.f:-1.f)*q.a2*y2<k)return sqrtf(x2+y2)*q.il2-q.r1; return(sqrtf(x2*q.a2*q.il2)+y*q.rr)*q.il2-q.r1;}
static inline v3 ayun(float a,float l){return V(0,-cosf(a)*l,sinf(a)*l);} // a>0 = ke depan
static Pose buatPose(float t){
    Pose P;P.n=0;float w=TAU*t/LANGKAH;float pin[2]={w,w+PI};v3 kn[2],an[2],to[2],pr[2];float ymin=9;
    float yawP=.16f*sinf(w),yawB=-.26f*sinf(w);
    for(int s=0;s<2;s++){float p=pin[s];float th=.24f+.80f*sinf(p);float k=.26f+1.62f*powf(.5f+.5f*cosf(p-.38f),1.7f);float sh=th-k;float sd=s?1.f:-1.f;
        pr[s]=V(sd*.095f*cosf(yawP),0,-sd*.095f*sinf(yawP));kn[s]=pr[s]+ayun(th,.43f)+V(sd*.012f,0,0);an[s]=kn[s]+ayun(sh,.43f);
        float ft=sh+PI/2-.10f-.55f*powf(.5f+.5f*sinf(p+PI*.95f),2)+ .28f*ss(.3f,1.f,sinf(p)); // telapak
        to[s]=an[s]+V(0,-cosf(ft)*.17f-.0f,sinf(ft)*.17f);ymin=std::min(ymin,std::min(an[s].y-.105f,to[s].y-.055f));}
    float py=std::max(-ymin,.86f+.055f*powf(.5f-.5f*cosf(2*w-.5f),1.f));v3 H=V(0,py,0);
    float ln=.20f+.03f*sinf(2*w);v3 up=norm(V(.02f*sinf(w),cosf(ln),sinf(ln)));v3 pg=H+up*.06f,dd=H+up*.40f,le=H+up*.56f;
    tambah(P,pg,H+up*.20f,.145f,.137f,ID_CELANA,0);tambah(P,H+up*.20f,dd,.140f,.172f,ID_JAKET,0);
    v3 rx=V(cosf(yawB),0,-sinf(yawB)),sh0=dd+up*.055f;tambah(P,sh0-rx*.135f,sh0+rx*.135f,.098f,.098f,ID_JAKET,0);
    for(int s=0;s<2;s++){v3 a=H+pr[s];kn[s]+=H;an[s]+=H;to[s]+=H;tambah(P,a,kn[s],.108f,.070f,ID_CELANA,0);tambah(P,kn[s],an[s],.072f,.044f,ID_CELANA,0);
        v3 d=norm(to[s]-an[s]);v3 dn=norm(cross(V(1,0,0),d));if(dn.y>0)dn=dn*-1.f;v3 he=an[s]-d*.035f+dn*.045f;tambah(P,he,to[s]+d*.02f,.056f,.040f,ID_SEPATU,1);tambah(P,he+dn*.030f-d*.015f,to[s]+d*.035f+dn*.018f,.040f,.030f,ID_SOL,1);
        P.j[s*3]=a;P.j[s*3+1]=kn[s];P.j[s*3+2]=an[s];}
    for(int s=0;s<2;s++){float p=pin[1-s],sd=s?1.f:-1.f;float ar=.02f+.86f*sinf(p);v3 a=sh0+rx*(sd*.195f);v3 e=a+ayun(ar,.285f)+V(sd*.055f,0,0);float fa=ar+1.72f+.32f*sinf(p);v3 h=e+ayun(fa,.25f)+V(-sd*(.05f+.05f*sinf(p)),0,0);
        tambah(P,a,e,.078f,.056f,ID_JAKET,0);tambah(P,e,h,.058f,.044f,ID_JAKET,0);v3 d=norm(h-e);tambah(P,h+d*.035f,h+d*.085f+V(-sd*.01f,0,0),.046f,.040f,ID_SARUNG,1);P.j[6+s*3]=a;P.j[7+s*3]=e;P.j[8+s*3]=h;}
    tambah(P,le-up*.05f,le+up*.10f,.075f,.068f,ID_JAKET,0);tambah(P,le+V(0,.02f,-.075f),le+V(0,.045f,.01f),.088f,.080f,ID_JAKET,0);
    v3 K=le+up*.20f+V(0,.02f,.035f);P.kepala=K;float ky=-.05f*sinf(w);P.kf=norm(V(sinf(ky),-.02f,cosf(ky)));P.kr=norm(cross(V(0,1,0),P.kf));P.ku=cross(P.kf,P.kr);
    for(int s=-1;s<2;s+=2){v3 e=K+P.kr*(.118f*s);tambah(P,e,e+P.kr*(.022f*s),.052f,.046f,ID_SARUNG,1);if(s>0)tambah(P,e+P.ku*.03f,e+P.ku*.17f-P.kf*.05f,.009f,.005f,ID_KACA,1);}
    P.tas=dd+norm(cross(V(1,0,0),up))*(-1.f)*0.f+V(0,-.03f,-.195f);
    v3 b=le+V(.02f,.045f,-.10f);float r=.050f;for(int j=0;j<9;j++){float f=(j+1)/9.f;v3 n=b+V(.040f*sinf(w-j*.75f)*f+.012f,-.012f+.052f*sinf(2*w-j*.95f)*f-.018f*f,-.118f);float r2=.050f-.030f*f;tambah(P,b,n,r,r2,ID_SYAL,2);b=n;r=r2;}
    P.j[12]=pg;P.j[13]=dd;P.j[14]=K;P.j[15]=b;return P;}
static inline float smn(float a,float b,float k){float h=std::max(k-fabsf(a-b),0.f)/k;return std::min(a,b)-h*h*k*.25f;}
static inline float dTas(v3 p,const Pose&P){v3 q=p-P.tas;q={fabsf(q.x),fabsf(q.y),fabsf(q.z)};q=q-V(.095f,.15f,.045f);v3 m={std::max(q.x,0.f),std::max(q.y,0.f),std::max(q.z,0.f)};return len(m)+std::min(std::max(q.x,std::max(q.y,q.z)),0.f)-.035f;}
static inline float dHelm(v3 p,const Pose&P){v3 q=p-P.kepala;q=V(dot(q,P.kr)*1.12f,dot(q,P.ku),dot(q,P.kf)*.94f);float d=len(q)-.132f;v3 c=q-V(0,-.062f,.048f);return smn(d,len(c)-.082f,.05f)*.93f;}
static inline float petaSubjek(v3 p,const Pose&P){float a=9,b=9,c=9;for(int i=0;i<P.n;i++){const Ruas&q=P.R[i];float d=dRuas(q,p);if(q.g==0)a=smn(a,d,.045f);else if(q.g==1)b=std::min(b,d);else c=smn(c,d,.02f);}
    return std::min(std::min(a,b),std::min(c,std::min(dTas(p,P),dHelm(p,P))));}
static void infoSubjek(v3 p,const Pose&P,Hit&h){float b=9;int k=-1;for(int i=0;i<P.n;i++){float d=dRuas(P.R[i],p);if(d<b){b=d;k=i;}}
    float dh=dHelm(p,P),dt=dTas(p,P);
    if(dh<b&&dh<=dt){v3 q=p-P.kepala;v3 l=norm(V(dot(q,P.kr),dot(q,P.ku),dot(q,P.kf)));float az=atan2f(l.x,l.z);bool kc=fabsf(az)<1.18f-.35f*fabsf(l.y+.02f)&&l.y>-.30f+.10f*fabsf(az)&&l.y<.34f-.06f*fabsf(az);h.id=kc?ID_KACA:ID_HELM;h.u=l.y*.5f+.5f;h.v=az;h.s=.28f;return;}
    if(dt<b){v3 q=p-P.tas;h.id=ID_TAS;h.u=q.y/.38f+.5f;h.v=q.x*8;h.s=.38f;return;}
    const Ruas&q=P.R[k];v3 pa=p-q.a;h.id=q.id;h.u=cl(dot(pa,q.ba)*q.il2);h.s=q.L;v3 ax=q.ba*(1.f/q.L);v3 e=norm(fabsf(ax.x)<.9f?cross(ax,V(1,0,0)):cross(ax,V(0,1,0)));v3 f=cross(ax,e);h.v=atan2f(dot(pa,f),dot(pa,e));}
// titik di tubuh pada waktu t, untuk partikel yang lepas dari subjek
static v3 titikTulang(float t,int k,float u){static thread_local float lt=-9;static thread_local Pose P;if(t!=lt){P=buatPose(t);lt=t;}const Ruas&q=P.R[k%P.n];return q.a+q.ba*u;}
