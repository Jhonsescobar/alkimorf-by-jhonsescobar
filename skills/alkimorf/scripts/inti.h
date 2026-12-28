// Alkimorf - by : Jhonsescobar
// inti.h : matematika, tipe data, noise. Tidak perlu diubah saat menambah gaya.
#pragma once
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
#include <string>
#include <omp.h>
struct v3{float x,y,z;};
static inline v3 V(float a,float b,float c){return{a,b,c};} static inline v3 V(float a){return{a,a,a};}
static inline v3 operator+(v3 a,v3 b){return{a.x+b.x,a.y+b.y,a.z+b.z};} static inline v3 operator-(v3 a,v3 b){return{a.x-b.x,a.y-b.y,a.z-b.z};}
static inline v3 operator*(v3 a,float s){return{a.x*s,a.y*s,a.z*s};} static inline v3 operator*(float s,v3 a){return a*s;} static inline v3 operator*(v3 a,v3 b){return{a.x*b.x,a.y*b.y,a.z*b.z};}
static inline v3&operator+=(v3&a,v3 b){a=a+b;return a;}
static inline float dot(v3 a,v3 b){return a.x*b.x+a.y*b.y+a.z*b.z;} static inline float len(v3 a){return sqrtf(dot(a,a));} static inline v3 norm(v3 a){return a*(1.f/(len(a)+1e-9f));}
static inline v3 cross(v3 a,v3 b){return{a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};} static inline v3 refl(v3 d,v3 n){return d-n*(2*dot(d,n));}
static inline float cl(float x,float a=0,float b=1){return x<a?a:x>b?b:x;} static inline float mix(float a,float b,float t){return a+(b-a)*t;} static inline v3 mix(v3 a,v3 b,float t){return a+(b-a)*t;}
static inline float ss(float a,float b,float x){x=cl((x-a)/(b-a));return x*x*(3-2*x);} static inline float fr(float x){return x-floorf(x);}
static const float PI=3.14159265f,TAU=6.2831853f;
static inline float h1(float n){return fr(sinf(n*12.9898f+4.1414f)*43758.547f);}
static inline unsigned ih(int a,int b,int c=0){unsigned h=a*374761393u+b*668265263u+c*2147483647u*3u;h=(h^(h>>13))*1274126177u;return h^(h>>16);}
static inline float h2(int a,int b,int c=0){return (ih(a,b,c)&0xffffff)/16777216.f;}
static inline float noise(float x,float y){int i=(int)floorf(x),j=(int)floorf(y);float u=x-i,v=y-j;u=u*u*(3-2*u);v=v*v*(3-2*v);return mix(mix(h2(i,j),h2(i+1,j),u),mix(h2(i,j+1),h2(i+1,j+1),u),v);}
static inline float fbm(float x,float y){return .5f*noise(x,y)+.27f*noise(x*2.03f+7,y*2.03f)+.15f*noise(x*4.1f,y*4.1f+3)+.08f*noise(x*8.3f,y*8.3f);}
static inline v3 hex(unsigned c){auto f=[](float x){return powf(x/255.f,2.2f);};return{f((c>>16)&255),f((c>>8)&255),f(c&255)};}
// id benda. 10 ke atas = subjek
enum{ID_LANGIT=0,ID_LANTAI=1,ID_GEDUNG=2,ID_PAPAN=3,ID_JAKET=10,ID_CELANA=11,ID_SARUNG=12,ID_HELM=13,ID_KACA=14,ID_SYAL=15,ID_SEPATU=16,ID_SOL=17,ID_TAS=18};
struct Hit{float t;v3 p,n;int id;float u,v,s,ao;}; // u=0..1 sepanjang ruas, v=sudut keliling, s=panjang ruas (m)
struct Cam{v3 o,f,r,u;float k;}; // k = tinggi setengah layar / jarak
