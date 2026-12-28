// Alkimorf - by : Jhonsescobar
// mesin.cpp : jadwal gaya, kamera, gelombang transisi, partikel, komposit, keluaran rgb24 ke stdout.
#include "gaya.h"
struct Seg{float t0;int g;};static std::vector<Seg>J;static float DUR=26;
struct Kunci{float t,az,jr,ti,tg,fov;};static std::vector<Kunci>KC;
static float herm(int n,float t,int f){auto g=[&](int i){const Kunci&k=KC[std::max(0,std::min(n-1,i))];const float*q=&k.az;return q[f];};int i=0;while(i<n-2&&KC[i+1].t<=t)i++;float h=KC[i+1].t-KC[i].t,u=cl((t-KC[i].t)/h);
    auto m=[&](int a)->float{if(a<=0||a>=n-1){if(f==0)return (KC[1].az-KC[0].az)/(KC[1].t-KC[0].t);return 0.f;}float d0=(g(a)-g(a-1))/(KC[a].t-KC[a-1].t),d1=(g(a+1)-g(a))/(KC[a+1].t-KC[a].t);if(d0*d1<=0)return 0.f;return 2*d0*d1/(d0+d1);};
    float u2=u*u,u3=u2*u;return g(i)*(2*u3-3*u2+1)+m(i)*h*(u3-2*u2+u)+g(i+1)*(-2*u3+3*u2)+m(i+1)*h*(u3-u2);}
static Cam kamera(float t){int n=KC.size();float az=herm(n,t,0),jr=herm(n,t,1),ti=herm(n,t,2),tg=herm(n,t,3),fv=herm(n,t,4);Cam c;v3 T=V(0,tg,-.05f);c.o=V(sinf(az)*jr,ti,cosf(az)*jr);c.o.y+=.018f*sinf(TAU*2*t/LANGKAH);c.f=norm(T-c.o);c.r=norm(cross(c.f,V(0,1,0)));c.u=cross(c.r,c.f);c.k=tanf(fv*PI/360);return c;}
static v3 film(v3 c){auto f=[](float x){x=std::max(0.f,x*.92f);return cl((x*(2.51f*x+.03f))/(x*(2.43f*x+.59f)+.14f));};return{f(c.x),f(c.y),f(c.z)};}
static inline unsigned char kel(float x){return (unsigned char)(cl(powf(std::max(0.f,x),1/2.2f))*255+.5f);}
static std::vector<unsigned char> baca(const char*f){std::vector<unsigned char>b;FILE*p=fopen(f,"rb");if(!p)return b;fseek(p,0,2);b.resize(ftell(p));rewind(p);if(fread(b.data(),1,b.size(),p)!=b.size())b.clear();fclose(p);return b;}
int main(int ac,char**av){ // mesin W H fps jadwal.txt atlas.raw f0 f1 langkah [lebar_gelombang_dtk]
    int W=atoi(av[1]),H=atoi(av[2]);float fps=atof(av[3]);{FILE*f=fopen(av[4],"r");char s[64];while(fscanf(f,"%63s",s)==1){std::string q=s;if(q=="DUR")(void)!fscanf(f,"%f",&DUR);else if(q=="LAJU")(void)!fscanf(f,"%f",&LAJU);else if(q=="GAYA"){Seg a;(void)!fscanf(f,"%f %d",&a.t0,&a.g);J.push_back(a);}else if(q=="KAM"){Kunci k;(void)!fscanf(f,"%f %f %f %f %f %f",&k.t,&k.az,&k.jr,&k.ti,&k.tg,&k.fov);KC.push_back(k);}}fclose(f);}
    auto at=baca(av[5]);if(at.size()==(size_t)AW*AH*AN)ATLAS=at.data();int f0=atoi(av[6]),f1=atoi(av[7]),st=atoi(av[8]);
    size_t N=(size_t)W*H;std::vector<Hit>G(N);std::vector<v3>D(N),B[2],F(N);B[0].resize(N);B[1].resize(N);std::vector<signed char>M(N);std::vector<float>E(N);std::vector<unsigned char>O(N*3);
    int w4=W/4,h4=H/4;std::vector<v3>q1(w4*h4),q2(w4*h4),q3(w4*h4);
    for(int fi=f0;fi<f1;fi+=st){float t=fi/fps;Ctx C;C.W=W;C.H=H;C.t=t;C.c=kamera(t);C.P=buatPose(t);C.D=buatDunia(LAJU*t);C.pix=2*C.c.k/H;C.G=&G;
        int s=0;while(s+1<(int)J.size()&&J[s+1].t0<=t)s++;int gb=J[s].g,ga=s?J[s-1].g:J.back().g;float um=t-J[s].t0;float pj=(s+1<(int)J.size()?J[s+1].t0:DUR)-J[s].t0;float TR=pj<1?.16f:.62f;bool tr=um<TR&&ga!=gb;float x=um/TR;float RW=.15f+2.4f*x*x+34*powf(x,5.f);bool dua=tr;
        bool riso=gb==5||(tr&&ga==5);if(riso)for(int i=0;i<5;i++){float dl=(i+1)*LANGKAH*.27f;C.bay[i]=buatPose(t-dl);C.bz[i]=-(i+1)*.52f;}
        #pragma omp parallel for schedule(dynamic,8)
        for(int y=0;y<H;y++)for(int X=0;X<W;X++){float a=(2*(X+.5f)-W)/H*C.c.k,b=(1-2*(y+.5f)/H)*C.c.k;v3 d=norm(C.c.f+C.c.r*a+C.c.u*b);size_t i=(size_t)y*W+X;D[i]=d;G[i]=lacak(C.c.o,d,C.P,C.D);M[i]=1;E[i]=0;
            if(tr){const Hit&h=G[i];float r=h.id==ID_LANGIT?26+18*cl(d.y):len(h.p-V(0,.95f,0));r+=(fbm(h.p.x*3+9,h.p.y*3+h.p.z*2)-.5f)*std::min(1.4f,.35f+r*.10f);float q=RW-r;M[i]=q>0;float lb=.035f+.03f*r;E[i]=expf(-fabsf(q)/lb);}}
        int ng=dua?2:1;for(int k=0;k<ng;k++){int g=k==0?gb:ga;auto&bf=B[k];
            #pragma omp parallel for schedule(dynamic,8)
            for(int y=0;y<H;y++)for(int X=0;X<W;X++){size_t i=(size_t)y*W+X;if(g!=2&&g!=5&&dua&&M[i]!=(k==0)){bf[i]=V(0);continue;}v3 c=dasar(g,G[i],C.c.o,D[i],C);
                if(HALUS[g]){bool e=false;const Hit&h=G[i];auto cek=[&](size_t j){const Hit&q=G[j];if(q.id!=h.id||fabsf(q.t-h.t)>.03f*h.t||dot(q.n,h.n)<.72f)e=true;};if(X)cek(i-1);if(X<W-1)cek(i+1);if(y)cek(i-W);if(y<H-1)cek(i+W);
                    if(e){v3 a=film(c);if(!FILM[g])a=c;static const float ox[3]={-.33f,.33f,.05f},oy[3]={-.12f,-.30f,.36f};for(int m=0;m<3;m++){float u=(2*(X+.5f+ox[m])-W)/H*C.c.k,v=(1-2*(y+.5f+oy[m])/H)*C.c.k;v3 d=norm(C.c.f+C.c.r*u+C.c.u*v);Hit z=lacak(C.c.o,d,C.P,C.D);v3 cc=dasar(g,z,C.c.o,d,C);c+=V(std::min(cc.x,3.f),std::min(cc.y,3.f),std::min(cc.z,3.f));}c=c*.25f;}}
                bf[i]=c;}}
        static const v3 TEPI[6]={hex(0x05d9e8)*3.f,hex(0xffa41b)*2.6f,hex(0xe39a2d)*1.5f,V(2.2f,1.8f,2.4f),hex(0xd8401f)*1.1f,hex(0xff4a7d)*1.2f};
        #pragma omp parallel for schedule(dynamic,8)
        for(int y=0;y<H;y++)for(int X=0;X<W;X++){size_t i=(size_t)y*W+X;int k=M[i]?0:1;F[i]=akhir(k==0?gb:ga,X,y,C,B[k]);if(tr)F[i]=mix(F[i],TEPI[gb],cl(E[i]*1.15f));}
        // partikel yang lepas dari tubuh (lidar: titik data, krom: tetes)
        for(int k=0;k<(dua?2:1);k++){int g=k==0?gb:ga;if(g!=1&&g!=3)continue;int n=g==1?5200:90;for(int j=0;j<n;j++){float hd=g==1?1.5f:.85f;float ph=h1(j*1.7f),ag=fr(t/hd+ph)*hd;float tb=t-ag;int sd=(int)floorf(t/hd+ph);v3 p=titikTulang(floorf(tb*60)/60.f,(int)(h2(j,sd,1)*40),h2(j,sd,2));float a=h2(j,sd,3)*TAU,b=h2(j,sd,4)*2-1;v3 q=V(cosf(a)*sqrtf(1-b*b),b,sinf(a)*sqrtf(1-b*b));
                if(g==1)p=p+q*(.07f+.30f*ag*h2(j,sd,5))+V(.12f*sinf(ag*5+j),.10f*ag+.10f*sinf(ag*4+j*2),-ag*(1.0f+2.6f*h2(j,sd,6)));else p=p+q*(.08f+.5f*ag)+V(0,1.5f*ag-4.9f*ag*ag,-ag*2.6f);
                if(p.y<.01f)continue;v3 e=p-C.c.o;float z=dot(e,C.c.f);if(z<.2f)continue;float sx=(dot(e,C.c.r)/z/C.c.k*H+W)*.5f,sy=(1-dot(e,C.c.u)/z/C.c.k)*.5f*H;float R=g==1?std::max(1.f*W/1080,.0030f/(z*C.pix)):(.010f+.022f*h2(j,sd,7))*(1-ag/hd*.6f)/(z*C.pix);
                int x0=(int)(sx-R-1),x1=(int)(sx+R+2),y0=(int)(sy-R-1),y1=(int)(sy+R+2);for(int yy=std::max(0,y0);yy<std::min(H,y1);yy++)for(int xx=std::max(0,x0);xx<std::min(W,x1);xx++){size_t i=(size_t)yy*W+xx;if(G[i].t<z-.02f||(dua&&M[i]!=(k==0)))continue;float dx=(xx+.5f-sx)/R,dy=(yy+.5f-sy)/R,l=dx*dx+dy*dy;float al=cl((1-sqrtf(l))*R+.5f);if(al<=0)continue;
                    if(g==1)F[i]+=mix(hex(0xffa41b),hex(0xff2e63),ag/hd)*(al*1.5f*powf(1-ag/hd,1.3f));else{float nz=sqrtf(std::max(0.f,1-l));v3 nn=norm(C.c.r*dx-C.c.u*dy-C.c.f*nz);v3 r=refl(D[i],nn);F[i]=mix(F[i],langitStudio(r,t)*.95f,al);}}}}
        float mk=MEKAR[gb];if(tr)mk=mix(MEKAR[ga],MEKAR[gb],cl(x*1.4f))+.25f*sinf(PI*x);
        if(mk>.01f){
            #pragma omp parallel for
            for(int y=0;y<h4;y++)for(int X=0;X<w4;X++){v3 c=V(0);for(int j=0;j<4;j++)for(int i=0;i<4;i++){v3 a=F[(size_t)(y*4+j)*W+X*4+i];float l=std::max(a.x,std::max(a.y,a.z));float k=cl((l-.75f)/1.2f);k*=std::min(1.f,6.f/(l+1e-4f));c+=a*k;}q1[y*w4+X]=c*(1/16.f);}
            q3.assign(q3.size(),V(0));int rad[2]={std::max(1,W/300),std::max(2,W/62)};float bb[2]={.75f,.95f};for(int L=0;L<2;L++){auto a=q1;for(int it=0;it<3;it++){int R=rad[L];float iv=1.f/(2*R+1);
                    #pragma omp parallel for
                    for(int y=0;y<h4;y++){v3 s=V(0);for(int i=-R;i<=R;i++)s+=a[y*w4+std::max(0,std::min(w4-1,i))];for(int X=0;X<w4;X++){q2[y*w4+X]=s*iv;s+=a[y*w4+std::min(w4-1,X+R+1)]-a[y*w4+std::max(0,X-R)];}}
                    #pragma omp parallel for
                    for(int X=0;X<w4;X++){v3 s=V(0);for(int i=-R;i<=R;i++)s+=q2[std::max(0,std::min(h4-1,i))*w4+X];for(int y=0;y<h4;y++){a[y*w4+X]=s*iv;s+=q2[std::min(h4-1,y+R+1)*w4+X]-q2[std::max(0,y-R)*w4+X];}}}
                for(size_t i=0;i<q3.size();i++)q3[i]+=a[i]*(bb[L]*mk);}}
        #pragma omp parallel for
        for(int y=0;y<H;y++)for(int X=0;X<W;X++){size_t i=(size_t)y*W+X;int g=M[i]?gb:ga;v3 c=F[i];
            if(g==0){ // hujan: tiga lapis, dekat ke jauh
                for(int L=0;L<3;L++){float sk=W/1080.f*(L==0?26.f:L==1?15.f:9.f);float xx=X+y*.07f;int cx=(int)floorf(xx/sk);float a=h2(cx,L,11);float pj=(L==0?520.f:L==1?330.f:210.f)*W/1080.f;float v=(L==0?5200.f:3600.f)*W/1080.f;float yy=y-t*v*(.8f+.4f*a)+a*3000;int cy=(int)floorf(yy/pj);float b=h2(cx,cy,L+20);if(b>.66f){float fx=fabsf(fr(xx/sk)-.5f-(b-.83f))*sk,fy=fr(yy/pj);float q=ss(1.3f*W/1080,.2f,fx)*ss(0,.5f,fy)*ss(1.f,.97f,fy);c+=V(.42f,.58f,.85f)*(q*(L==0?.34f:.20f));}}}
            if(mk>.01f){float u=cl((X+.5f)/4-.5f,0,w4-1.001f),v=cl((y+.5f)/4-.5f,0,h4-1.001f);int a=(int)u,b=(int)v;u-=a;v-=b;const v3*q=&q3[b*w4+a];c+=mix(mix(q[0],q[1],u),mix(q[w4],q[w4+1],u),v);}
            float dx=(X-W*.5f)/W,dy=(y-H*.5f)/H;float vg=1-(FILM[g]?.75f:.28f)*powf(dx*dx+dy*dy,1.2f)*1.6f;c=c*vg;if(FILM[g])c=film(c);float gr=(h2(X,y,fi)-.5f)*(FILM[g]?.020f:.012f);unsigned char*o=&O[i*3];float q=gr*255;auto pk=[&](float v){float a=powf(cl(v),1/2.2f)*255+q;return(unsigned char)cl(a,0,255);};o[0]=pk(c.x);o[1]=pk(c.y);o[2]=pk(c.z);}
        fwrite(O.data(),1,O.size(),stdout);fflush(stdout);}
    return 0;}
