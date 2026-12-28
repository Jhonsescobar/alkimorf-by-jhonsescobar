// Alkimorf - by : Jhonsescobar
// lacak.h : menggabungkan subjek dan dunia menjadi satu Hit per piksel.
#pragma once
#include "subjek_pelari.h"
#include "dunia_kota.h"
static bool kotak(v3 o,v3 d,v3 a,v3 b,float&t0,float&t1){v3 i=V(1/(fabsf(d.x)<1e-6f?1e-6f:d.x),1/(fabsf(d.y)<1e-6f?1e-6f:d.y),1/(fabsf(d.z)<1e-6f?1e-6f:d.z));v3 p=(a-o)*i,q=(b-o)*i;t0=std::max(std::max(std::min(p.x,q.x),std::min(p.y,q.y)),std::min(p.z,q.z));t1=std::min(std::min(std::max(p.x,q.x),std::max(p.y,q.y)),std::max(p.z,q.z));return t1>std::max(t0,0.f);}
static bool lacakSubjek(v3 o,v3 d,const Pose&P,float tmax,Hit&h,bool info=true){float a,b;if(!kotak(o,d,KOTAK_MIN,KOTAK_MAX,a,b))return false;float t=std::max(a,.01f);b=std::min(b,tmax);
    for(int i=0;i<80&&t<b;i++){float e=petaSubjek(o+d*t,P);if(e<.0006f*t){h.t=t;h.p=o+d*t;if(info){const float q=.0012f;v3 p=h.p;float A=petaSubjek(p+V(q,-q,-q),P),B=petaSubjek(p+V(-q,-q,q),P),C=petaSubjek(p+V(-q,q,-q),P),E=petaSubjek(p+V(q,q,q),P);
            h.n=norm(V(A-B-C+E,-A-B+C+E,-A+B-C+E));infoSubjek(p,P,h);h.ao=cl(.25f+7.f*petaSubjek(p+h.n*.05f,P)+3.f*petaSubjek(p+h.n*.13f,P));}return true;}t+=e*.92f;}return false;}
static Hit lacak(v3 o,v3 d,const Pose&P,const Dunia&D){Hit h;h.id=ID_LANGIT;h.t=1e4f;h.ao=1;h.u=h.v=h.s=0;h.n=d*-1.f;h.p=o+d*200.f;Hit g=h;if(lacakSubjek(o,d,P,1e4f,g))return g;if(lacakDunia(o,d,D,150.f,g)){g.ao=1;return g;}return h;}
static float bayang(v3 p,v3 l,const Pose&P){float a,b;if(!kotak(p,l,KOTAK_MIN,KOTAK_MAX,a,b))return 1;float t=std::max(a,.03f),r=1;for(int i=0;i<34&&t<b;i++){float e=petaSubjek(p+l*t,P);if(e<.002f)return 0;r=std::min(r,14*e/t);t+=std::max(e,.012f);}return cl(r);}
