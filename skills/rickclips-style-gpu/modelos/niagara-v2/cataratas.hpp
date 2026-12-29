#include "verde.hpp"
#pragma once
#include "compoe.hpp"
#include "mineral.hpp"
namespace cataratas {
inline double sat(double x){return x<0?0:x>1?1:x;}
inline double ease(double x){x=sat(x);return x*x*(3-2*x);}
inline double rand2(int x,int y){unsigned a=unsigned(x)*374761393u+unsigned(y)*668265263u;a=(a^(a>>13))*1274126177u;return (a^(a>>16))/4294967296.;}
inline double n(double x,double y){int i=floor(x),j=floor(y);double u=ease(x-i),v=ease(y-j);return (1-v)*((1-u)*rand2(i,j)+u*rand2(i+1,j))+v*((1-u)*rand2(i,j+1)+u*rand2(i+1,j+1));}
inline double f(double x,double y,int k=5){double z=0,a=.55;for(int i=0;i<k;i++){z+=a*(n(x,y)-.5);a*=.54;double b=x*1.83+y*.93;x=y*1.83-x*.93;y=b+17;}return z;}
inline V3 mixN(V3 a,V3 b,double t){return a+(b-a)*sat(t);}
inline void rochas(Mundo&m){
using desgaste::rocha;
Tinta ts[]={rocha("#655341"),rocha("#4D433A"),rocha("#856A4D"),rocha("#6D5A48")};
auto bloco=[&](double x,double d,double top,double r,double h,int j){
auto [v,faces]=Mundo::ico(2);int i=0;for(auto&u:v){
double l=.86+rand2(++i,j)*.27;
u=V3{(x-225+u.x*r*l)/50,d+u.y*r*l/54,(400-top-h+u.z*h*l)/50+1.1};}
m.malha(v,faces,ts[j%4],{.liso=1});};
for(int j=0;j<5;j++)for(int i=0;i<22;i++){int id=j*24+i;double x=i*20-11, d=1.36-j*.65;bloco(x,d,427+rand2(id,8)*13+j*3,21+rand2(id,9)*14,39,id);}
for(int i=0;i<120;i++)bloco(rand2(i,56)*412,-1.2-rand2(i,87)*1.1,438+rand2(i,3)*42,4+rand2(i,25)*14,8+rand2(i,43)*15,i);
for(int i=0;i<180;i++){
double x=420+rand2(i,190)*615,d=-1.35+rand2(i,91)*3.6;
bloco(x,d,439+rand2(i,81)*13,22+rand2(i,93)*21,55,i+40);}
for(int k=0;k<4;k++)for(int i=0;i<18;i++)bloco(412+i*11,-.68+k*.62,435+rand2(i,260+k)*8,20+rand2(i,13)*13,43,202+i+19*k);
for(int i=0;i<36;i++)bloco(-25-25*(i%12),1.-(i/12),443+rand2(i,198)*11,37,52,i+4);
bloco(143,.3,432,42,38,1);bloco(210,.25,429,43,28,5);bloco(444,-.71,416,27,42,15);bloco(62,-.95,422,28,42,18);bloco(101,-.85,428,30,26,17);bloco(228,-1.02,416,23,28,13);bloco(363,-.65,420,22,22,19);
}

// Unidades em metros, com a margem oposta no sentido +Y.
constexpr double nivel=-.20, borda=-10.65;
inline void margem(Mundo&m){
 auto folha=[](const string& cor){
  auto t=mat(cor,{.rug=.85,.esp=.15});
  t->pinta=[](Aqui& h){
    auto p=h.p;
    float a=perlin(p*2.7f), b=perlin(p*7.2f);
    h.cor=h.cor*limita(.91f+.77f*a+.72f*b+.38f*h.n.z,.35f,1.83f);
    h.rampa+=F3(a,b,b-a)*.38f;
  };return t;};
 Tinta pal[]={folha("#536A35"),folha("#69883E"),folha("#819346"),folha("#406443"),folha("#385847"),folha("#486644")};
 auto casca=mat("#493729"),barro=mat("#594938");
 for(int i=0;i<96;i++){
   auto [v,faces]=Mundo::ico(1);
   double x=(i-48)*.99,p=rand2(i,38);
   int j=0;for(auto&k:v)k=V3{x,32.8+1.4*rand2(i,127),.65+.47*p}+k*(.89+.61*p+.42*rand2(i,++j));
   m.malha(v,faces,pal[(i%4)+1],{.liso=1});
 }
 for(int i=0;i<30;i++){
   double x=(i-15)*2.73;
   arvore(m,{x,32.45+1.85*rand2(66,i),.02},1.04+.91*rand2(84,i),170+i,{"#3F6029","#5D8039","#324C30","#7D923A","#9CA955"},"#715637",.18,.24);
 }
 for(int j=0;j<3;j++){
  double y0=37+j*13;
  m.caixa({157,9,3.2+j},{0,y0,-1.06+j*.78},barro,{.bis=.33});
  for(int i=0;i<52;i++){
   int g=73*j+i;
   double x=(i-26)*2.94+rand2(g,1)*1.6,y=y0-3+rand2(g,2)*5;
   double h=2.15+2.64*rand2(g,3)+j*1.04+1.1*sin(.28*x+2*j);
   m.cil(.14,h,{x,y,h/2},casca,{.n=6});
   for(int k=0;k<9;k++){
    int u=g*13+k;
    double a=k*2.4,r=.68+1.12*rand2(u,16);
    V3 p{x+1.28*cos(a),y+1.28*sin(a),h+.65*rand2(u,53)-.23*k};
    if(k==0)p={x,y,h+.8};
    auto [v,faces]=Mundo::ico(2);int c=0;
    for(auto &l:v){l=p+V3(l.x,l.y,l.z*.98)*(r*(.74+.46*rand2(u,++c)));}
    m.malha(v,faces,pal[(u%4)+(j>0?2:0)],{.liso=1});
   }
  }
 }
 for(int i=0;i<135;i++){
  auto [v,faces]=Mundo::ico(0);
  for(auto& l:v)l=V3{(i-68)*.94+1.2*l.x,32.4+1.1*l.y+rand2(i,6),.8*l.z+rand2(i,12)*.43};
  m.malha(v,faces,barro,{.liso=2});
 }
}
inline void penhasco(Mundo&m){
 // Leitos de rocha deslocados em profundidade, com frisos e fraturas verticais.
 auto t=mat("#665445",{.rug=.58,.esp=.37});
 t->pinta=[](Aqui& h){
   F3 p=h.p;
   float a=perlin(p*F3(.82f,.66f,1.45f)),b=perlin(p*F3(2.1f,1.6f,7.5f)),c=perlin(p*F3(5.2f,3.2f,23.f));
   float d=perlin(p*F3(3.5f,1.5f,.79f));
   float veio=std::abs(std::remainder(p.z*3.8f+.71f*a+.21f*b+.12f*c,1.f));
   float fiss=desgaste::faixa(.07f,.014f,std::abs(d+.13f*b+.06f*c));
   float topo=desgaste::faixa(-.08f,.67f,h.n.z);
   float molhado=desgaste::faixa(.21f,-.29f,perlin(p*F3(1.8f,1,.28f))+.15f*c);
   h.cor=h.cor*F3(.96f,.97f,1.09f)*limita(.73f+.88f*topo+.77f*a+.74f*b+.52f*c,.24f,1.95f)
      *(1-.68f*fiss)*(1-.45f*desgaste::faixa(.10f,.018f,veio))*(1-.44f*molhado);
   h.rampa+=F3(.51f*d+.37f*c,.2f*a,.57f*b+.41f*c);
   h.rug-=molhado*.18f;h.esp+=molhado*.10f;
 };
 vector<V3> v;vector<Face> faces;
 constexpr int N=241;
 double z=nivel-.33;
 for(int j=0;j<44;j++){
  double altura=.43+rand2(j,1)*.93;
  for(int k=0;k<4;k++)for(int i=0;i<N;i++){
    int a=int(v.size());double x=(i-120)*.20;
    double degrau=.08+.42*n(x*.65,j)+.23*n(x*2,j);
    double y=borda+.89+.65*f(x*.35,z*.27)+.20*f(x*3,z*2)-(k==0||k==3?.01:degrau);
    double zz=z-altura*(k==0?0.:k==1?.12:k==2?.86:1.)+.39*f(x*.53,z*.88)+.12*f(x*3.1,z);
    v.push_back({x,y,zz});
    if(i&&a>=N)faces.push_back({a-1,a,a-N,a-N-1});
  }
  z-=altura;
 }
 m.malha(v,faces,t,{.liso=2});m.caixa({53,.45,40},{0,borda+1.7,-20.65},t);
 for(int i=0;i<550;i++){
   auto [u,fc]=Mundo::ico(1);
   double x=(rand2(i,5)-.5)*34,h=-rand2(i,7)*22-.88,w=.16+rand2(i,9)*1.17;
   int a=0;
   for(auto& k:u)k=V3{x+k.x*w,borda+.45+.42*k.y+.23*rand2(i,++a),h+k.z*w*.4};
   m.malha(u,fc,t,{.liso=2});
 }
 // Borda superior sob as corredeiras.
 m.caixa({48,9,.55},{0,borda+5.43,nivel-.46},t,{.bis=.08});
}

inline V3 rio(double x,double y,double t,double tamanho){
 // Advecção horizontal na superfície, com reflexo mais forte a ângulos rasantes.
 double frente=ease((1.-y)/4.),margem=ease((y-7)/27);
 double v=y+t*(2.02+.52*frente),u=x+.19*t;
 double a=f(u*.87,v*.69,4),b=f(u*2.3+a,v*1.78,4);
 double h=f(u*4.5+2.6*a,v*3.14+1.8*b,4);
 double w=f(u*9.2+2.4*b,v*8.6+1.5*a,3);
 double rapido=ease((y-1.1)/6.);
 double reflexo=ease(.52+1.47*a+1.25*b+.92*h+.51*w);
 V3 cor=mixN({14,40,46},{83,141,143},.37+a+.64*b);
 cor=mixN(cor,{178,204,210},reflexo*(.62+.22*margem));
 cor=mixN(cor,{66,92,83},margem*(.58+.39*b));
 double linha=.11-std::abs(b+.32*h+.16*w);
 double brancos=ease((linha+.22*h+.15*w+.35*a-.057)*6.3);
 double quebrando=ease((h+w*.35+b*.49-.10)*4.);
 double crista=ease((.032-std::abs(h+.38*b+.165*w))*28.);
 double espuma=(.43*rapido+.97*frente+.16)*(brancos+.68*quebrando+.41*crista);
 double brilhos=ease((w+.5*h-.19)*6.)*ease((a+b+.17)*3.);
 cor=mixN(cor,{245,244,233},espuma+.52*brilhos);
 return mixN(cor,{156,181,192},.24*margem);
}
inline V3 queda(double x,double h,double t,double q,V3 fundo,double pix){
 // h cresce para baixo. A raiz de h dá o tempo de voo sob gravidade constante.
 double tempo=sqrt(.021+std::max(0.,h)*.20387)-.145;
 double v=tempo-t;
 double a=f(x*1.74,v*3.8,4);
 double u=x+.14*a+.072*f(x*2.04,h*.54,3)+.043*sin(v*13.+x*3.6)+.11*f(x*.72,h*.34,3);
 double fios=f(u*13.,v*6.7,4), jato=f(u*4.6,v*3.3,4);
 double spray=f(u*30.,v*20.,3)*sat(1.55-19*pix);
 double seca=ease((q-103.-tempo*8)/22.);
 double largo=sin(.98*u+.7)*.20+.21*n(u*1.37,15)+.21*f(u*2.6,12);
 // Canais residuais e filetes menores escorrendo nas juntas.
 double vento=(q>=118?.20:0)*ease((h-.05)/3.); u+=vento*(.9*jato+.53*a+sin(h*1.4+2.2*u)*.49); double canal=.98*ease((u-9.15+1.3*largo)*1.7)+.72*ease((.98-std::abs(u+1.4)+largo)*2.)
             +.63*ease((1.04-std::abs(u-4.35)+largo)*2.)+.74*ease((-3.3-u)*1.6);
 double vazao=1.20-seca*(1.58-canal)-.21*largo+.43*fios+.34*jato+.56*spray;
 double branco=ease(.38+1.41*jato+1.16*fios+.84*spray+std::min(.48,h*.39)+.57*a);
 V3 agua=mixN({21,68,76},{235,235,225},branco);
 agua=agua*(.92+.22*jato+.35*fios+.35*spray);
 double fio=ease((n(u*24,6)+.27*jato+.32*spray-.72)*4.);
 double gota=ease((f(u*20,v*33,3)+.4*fios-.18)*7.);
 double fino=(.62*fio+.70*gota)*ease((vazao+.52)*3.)*ease(1.-.7*jato+2*fios);
 double alpha=ease((vazao+.04+.05*ease(h/9.))*3.95);
 double borrifo=ease((.23+f(x*9.,v*38.,3)+.36*fios+.44*spray-.24)*3.4)*ease((vazao+.69)*1.78);
 if(q>=118){
    fino=limita(fino*.75+borrifo*.57,0.,1.);
    agua=mixN(agua,{217,224,221},.24*f(x*3.,v*7.)+.12);
    alpha=limita(alpha+.14*ease((h-3.)/5.)*borrifo,0.,1.);
 }
 V3 r=mixN(fundo,agua,alpha);
 r=mixN(r,{252,251,241},fino*(1-alpha*.57));
 return mixN(r,{222,228,224},ease((h-2.6)/15.)*(.095+.33*alpha+.18*jato));
}
inline void paisagem(Quadro& Q,double q){
 Cam cam=Q.cam(q);V3 o=cam.C;
 double t=q/30.,foco=cam.f*Q.e;
 paralelo(Q.H,[&](int j){
  double dy=(j+.5-Q.H*.5)/foco;
  for(int i=0;i<Q.W;i++){
   double dx=(i+.5-Q.W*.5)/foco;
   V3 d=cam.R.c+cam.R.a*dx+cam.R.b*dy;
   double z=*Q.z.em(i,j);auto p=Q.a.em(i,j);
   bool sky=z>180||z<=0; if(sky)z=1e8;
   V3 cor{255*p[0],255*p[1],255*p[2]};
   if(!sky){
    V3 P=o+d*z;
    if(P.y>30)cor=mixN(cor,{164,192,209},.16+.23*ease((P.y-30)/34));
    if(P.y<-8&&P.z<-.19){
      double a=f(P.x*.9,P.z*2.3),b=f(P.x*5,P.z*7),l=f(P.x*10,P.z*18,3);
      double g=n(P.x*2+.6*a,P.z*11+1.5*b);
      cor=cor*limita(.96+.58*a+.68*b+.46*l+.52*(g-.5),.34,1.76);
      cor=mixN(cor,{18,24,26},.19);
      if(q>=118){
        double x=P.x,h=P.z;
        double pico=h+.12*f(x,h*.73)+.046*f(x*4,h*3);
        double layer=std::abs(std::remainder(pico*2.7+.14*a,1.));
        double j=n(x*1.1+1.22*b,pico*21);
        double racha=std::abs(std::remainder(1.53*x+.37*f(x,h*.81)+.23*l,1.));
        double alto=ease((layer-.19)/.22)*ease((j-.39)/.45);
        cor=cor*limita(.88+.37*f(x*14,h*23)+.84*(j-.46)+.51*g,.21,1.84);
        cor=mixN(cor,{207,178,147},alto*.27);
        cor=cor*(1-.52*ease((.1-layer)/.09))*(1-.58*ease((.084-racha)/.062));
      }
    }
   }
   if(sky){
     double X=atan2(d.x,d.y)*670+225,Y=275-atan2(d.z,hypot(d.x,d.y))*780;
     double a=f(X/54,Y/37),b=f(X/14,Y/9,3);
     cor=mixN({69,148,216},{143,217,247},(Y+70)/240);
     cor=mixN(cor,{247,243,219},(Y-169)/125);
     double nuvem=ease((a+.27*b+.0012*Y-.225)*7.);
     cor=mixN(cor,mixN({255,249,235},{191,195,194},a+.6*b),nuvem);
   }
   double tr=d.z<-.00001?(nivel-o.z)/d.z:1e9;
   double limite=(borda-o.y)/d.y;
   if(limite>0){
    double x=o.x+limite*d.x;
    limite+=(.22*f(x*2.,.12)+.056*f(x*10.,t*2.))/d.y;
   }
   if(tr>0&&tr<z&&tr>=limite){
     auto pt=o+d*tr;
     cor=rio(pt.x,pt.y,t,tr/foco);
     double seca=ease((q-98+pt.y*.63)/19)*ease((2-pt.y)*.68);
     if(seca>0){
       double a=f(pt.x*1.6,pt.y*1.6),b=f(pt.x*8,pt.y*7);
       double ax=ease((8.5-pt.x)*1.7)*ease((pt.x+4)*1.5);
       V3 r=mixN({34,32,29},{155,133,97},.43+1.37*a+1.12*b);
       if(q>=118){
        double pista=ease((1.54-std::abs(pt.x+1.4+.14*pt.y+.38*a))/.95);
        ax*=1-pista;
        double sal=std::abs(std::remainder(pt.x*2.7+.27*pt.y+.44*b,1.));
        r=r*(.82+.77*f(pt.x*12,pt.y*9))*(1-.46*ease((.08-sal)/.08));
       }
       cor=mixN(cor,r,ax*ease((seca-.27+a*.33+b*.14)*1.7));
     }
     z=tr;
   }
   if(limite>0&&(q>=118||limite<z)&&o.z+d.z*limite<nivel){
     double tv=limite;
     for(int k=0;k<3;k++){
      double alt=std::max(0.,nivel-o.z-d.z*tv);
      tv=limite-(sqrt(.021+alt*.20387)-.145)*1.18/d.y;
     }
     if(tv>0){
      V3 pt=o+d*tv;
      double alt=std::max(0.,nivel-pt.z);
      V3 cascata=queda(pt.x,alt,t,q,cor,tv/foco);
      if(alt<.25&&q<111) {
        double crista=ease((alt+.11*f(pt.x*6,t*2))/.16);
        cascata=mixN(rio(pt.x,borda,t,tv/foco),cascata,crista);
      }
      cor=cascata;
     }
   }
   p[0]=sat(cor.x/255);p[1]=sat(cor.y/255);p[2]=sat(cor.z/255);
  }
 },8);
}
}