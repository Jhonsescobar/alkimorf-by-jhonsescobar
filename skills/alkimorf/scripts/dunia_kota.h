// Alkimorf - by : Jhonsescobar
// dunia_kota.h : lantai, gedung dan papan nama. Berulang setiap PJ meter supaya video bisa loop.
#pragma once
#include "inti.h"
static const int NG=20;static const float SEL=6.5f,PJ=NG*SEL;
struct Kotak{v3 a,b;int id,no;};
struct Dunia{std::vector<Kotak>K;float gz;};
static unsigned char*ATLAS=0;static int AW=128,AH=384,AN=8;
static Dunia buatDunia(float gz){Dunia D;D.gz=gz;int k0=(int)floorf((gz-60)/SEL),k1=(int)ceilf((gz+75)/SEL);
    for(int k=k0;k<=k1;k++)for(int s=0;s<2;s++){int m=((k%NG)+NG)%NG;float a=h2(m,s,1),b=h2(m,s,2),c=h2(m,s,3);float z=k*SEL-gz,x=4.9f+1.5f*a,hh=6+20*b*b+4*c;float sd=s?1.f:-1.f;
        Kotak q;q.a=V(s?x:-x-9,0,z);q.b=V(s?x+9:-x,hh,z+SEL-.5f-1.2f*c);q.id=ID_GEDUNG;q.no=m*2+s;D.K.push_back(q);
        if(h2(m,s,4)<.92f){float y=2.7f+2.6f*h2(m,s,5),w=1.05f+.5f*h2(m,s,6),H=w*2.7f;Kotak g;g.a=V(s?x-.25f-w:-x+.25f,y,z+.6f);g.b=V(s?x-.25f:-x+.25f+w,y+H,z+.78f);g.id=ID_PAPAN;g.no=m*2+s;D.K.push_back(g);}}
    return D;}
static bool lacakDunia(v3 o,v3 d,const Dunia&D,float tmax,Hit&h){bool ok=false;v3 i=V(1/(fabsf(d.x)<1e-6f?1e-6f:d.x),1/(fabsf(d.y)<1e-6f?1e-6f:d.y),1/(fabsf(d.z)<1e-6f?1e-6f:d.z));
    if(d.y<-1e-4f){float t=-o.y*i.y;if(t>0&&t<tmax){tmax=t;h.t=t;h.id=ID_LANTAI;h.n=V(0,1,0);ok=true;}}
    int no=0;for(auto&k:D.K){v3 a=(k.a-o)*i,b=(k.b-o)*i;float tx=std::min(a.x,b.x),ty=std::min(a.y,b.y),tz=std::min(a.z,b.z);float tn=std::max(tx,std::max(ty,tz)),tf=std::min(std::max(a.x,b.x),std::min(std::max(a.y,b.y),std::max(a.z,b.z)));
        if(tn<tf&&tn>.01f&&tn<tmax){tmax=tn;h.t=tn;h.id=k.id;no=k.no;h.s=(float)k.no;h.n=tn==tx?V(d.x>0?-1:1,0,0):tn==ty?V(0,d.y>0?-1:1,0):V(0,0,d.z>0?-1:1);v3 p=o+d*tn;
            if(k.id==ID_PAPAN){h.u=cl((p.x-k.a.x)/(k.b.x-k.a.x));if(h.n.z<0)h.u=h.u;else h.u=1-h.u;h.u=1-h.u;h.v=1-(p.y-k.a.y)/(k.b.y-k.a.y);}
            else{h.u=fabsf(h.n.x)>.5f?p.z-k.a.z:p.x-k.a.x;h.v=p.y;}ok=true;}}
    if(ok)h.p=o+d*h.t;return ok;}
static inline float bacaPapan(int no,float u,float v){if(!ATLAS)return 0;int n=no%AN;int x=(int)(cl(u,0,.999f)*AW),y=(int)(cl(v,0,.999f)*AH);return ATLAS[n*AW*AH+y*AW+x]/255.f;}
