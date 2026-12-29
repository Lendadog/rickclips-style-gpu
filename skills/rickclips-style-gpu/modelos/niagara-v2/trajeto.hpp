#pragma once
#include "compoe.hpp"
#include "movimento.hpp"
namespace plano1 {
inline double S(double t){t=limita(t,0.,1.);return t*t*(3-2*t);}
struct Tomada{double q,x,y,s,az,el,ang,ceu,borda;};
// Coordenadas em 300 x 533. Primeiro o rosto, depois o pino da tampa.
const Tomada guia[]={
{0,181,221,2.47,27,5,12,211,890},
{7,201,222,2.11,25,4,14,207,735},
{15,188,221,1.63,22,4,17,208,572},
{21,170,225,1.31,18,3,19,209,523},
{26,157,225,1.14,17,2,20,208,488},
{30,151,224,1.07,16,2,21,207,454},
{35,144,221,1.015,15,1,22.5,203,428},
{39,138,214,1,14,0,23.5,198,410},
{45,129,209,.987,12,0,25,193,389},
{50,124,208,1.01,9,0,27.5,195,388},
{55,116,215,1.065,6,1,31,197,401},
{60,105,220,1.12,3,2,36,196,428},
{65,278,235,1.22,0,3,42,190,473},
{70,275,229,1.38,-4,4,47,171,526},
{75,272,239,1.67,-7,5,50,158,605},
{80,265,234,2.10,-10,6,52,146,701},
{85,244,222,2.64,-13,7,53,134,804},
{90,206,200,3.28,-16,8,54,126,891},
{95,160,173,3.94,-19,9,54.5,121,930},
{100,134,161,4.20,-22,9,55,112,960},
{105,136,157,3.77,-23,9,55,103,895},
{110,153,158,2.92,-22,9,55,93,742},
{115,169,156,2.02,-18,8,55,86,608},
{120,175,147,1.34,-14,7,55,77,469},
{124,166,142,1.02,-11,6,55,78,370},
{128,143,138,.726,-8,5,55,86,301},
{132,119,142,.508,-6,4,55,110,253},
{135,113,146,.414,-5,3,55,126,225},
{139,111,146,.362,-4,2,55,139,211}};
inline double curva(double q, double Tomada::*k){
 double val=0,sum=0;
 for(int l=-5;l<=5;l++){
 double qq=q+l,w=std::exp(-l*l/5.3);
 int j=1;while(j+1<int(std::size(guia))&&guia[j].q<qq)++j;
 auto a=guia[j-1],b=guia[j];double f=(qq-a.q)/(b.q-a.q);
 val+=w*(a.*k+(b.*k-a.*k)*f);sum+=w;}
 return val/sum;
}
inline double angulo(double q){return rad(curva(q,&Tomada::ang));}
// Suspensão do quadro e retorno da mola após cada solavanco, sem mover os eixos.
inline Lugar eixos(double q){
 return lugar({-4.87-.68*(1-S(q/34)),0,9.015},{0,-.042,0});
}
inline Lugar base(double q){
 double pulso=0;
 for(double k:{3.,12.,22.,31.,59.,78.,95.,106.,118.}){
  double t=q-k;if(t>=0)pulso+=movimento::mola(t)*(k<34?1:.69);
 }
 double rodando=1-S(q/34), carga=S((q-52)/12)*(1-S((q-103)/14));
 double a=.007+.009*rodando+.004*carga;
 double dz=a*(sin(q*1.78)+.41*sin(q*2.55))+.044*pulso+.014*carga*sin(.81*q);
 double giro=.0026*sin(q*1.16)+.0068*pulso+.003*carga*sin(q*.73);
 V3 apoio{4.9,1,-7.9};
 M3 R=giros({.0028*sin(q*1.46),giro,0});
 return eixos(q)*Lugar{R,apoio-R*apoio+V3{0,0,dz}};
}
inline Lugar leito(double q){return lugar({8.21,0,-7.68},{0,angulo(q),0});}
const V3 rosto{4.10,-.07,-6.38},pino{.02,-.15,1.16};
inline double azimute(int q){
 return rad(21.-40.*movimento::pico(q,16,90)+14.*S((q-106)/33.));
}
inline vector<Chave> caminho(){
 vector<Chave> out;
 for(int q=0;q<140;q++){
  double s=curva(q,&Tomada::s),dist=17./pow(s,.77),f=s*120*dist;
  double a=azimute(q),e=rad(curva(q,&Tomada::el)+11.6*S((q-116)/23.));
  V3 Z{sin(a)*cos(e),cos(a)*cos(e),-sin(e)},X{cos(a),-sin(a),0},Y=cruz(Z,X);
  V3 mira{};
  double soma=0;
  for(int k=-6;k<=6;k++){
    double l=q+k,w=exp(-k*k/6.5);
    int j=1;while(j+1<int(std::size(guia))&&guia[j].q<l)j++;
    auto M=[&](Tomada h){
     double d=17./pow(h.s,.77);
     V3 p=eixos(h.q)*(h.q<65?rosto:leito(h.q)*pino);
     return p-X*((h.x-150)*.03/h.s)-Y*((h.y-266.67)*.03/h.s);};
    auto b=guia[j],c=guia[j-1];double u=(l-c.q)/(b.q-c.q);
    mira=mira+(M(b)*u+M(c)*(1-u))*w;soma+=w;
  }
  mira=mira/soma;
  out.push_back({double(q),mira-Z*dist,mira,f,0});
 }
 return out;
}
inline Lugar entrePontos(V3 a,V3 b){V3 z=uni(b-a),x=uni(cruz({0,1,0},z)),y=cruz(z,x);return {{x,y,b-a},(a+b)*.5};}
inline void hidraulica(Mundo&m,No* raiz,Tinta tinta,Tinta cromo,Tinta aro){
 for(double d:{.22,1.58})for(int i=0;i<4;i++){
  auto p=m.cil(i==0?.109:i==1?.12:i==2?.083:.102,1,{},i==0?tinta:i==2?cromo:aro,{.pai=raiz,.n=24});
  p->move=[=](double q){
   V3 a{4.75,d,-7.83},b=leito(q)*V3{-2.91,d,-.07};
   V3 v=uni(b-a);double t=std::min(.93,tam(b-a)*.68);
   if(i==0)return entrePontos(a,a+v*t);
   if(i==1)return entrePontos(a+v*(t-.20),a+v*t);
   if(i==2)return entrePontos(a+v*t,b);
   return entrePontos(b-v*.09,b);
  };
 }
}
inline void descarga(Mundo&m,No* raiz,No* g){
 Tinta terra[]={mat("#34241C"),mat("#58412C"),mat("#74583C"),mat("#261C16"),mat("#4A372A")};
 for(int i=0;i<6;i++){
  m.caixa({.07,2.09,.196},{0,1.1,-.1-.20*i},oficina::madeira(i%2?"#A85A18":"#CF731F",.38,i+19),{.bis=.012,.pai=g});
 }
 for(int i=0;i<8;i++)m.caixa({.07,.065,1.23},{.055,.06+i*.293,-.6},oficina::metal("#EC9027",.33,.45),{.bis=.01,.pai=g});
 m.caixa({.36,2.19,.24},{7.964,1.01,-7.95},oficina::metal("#211C1B"),{.pai=raiz});
 for(int j=0;j<3;j++)m.caixa({.04,2.18,.063},{.079,1.1,-.04-.568*j},oficina::metal("#E27A18",.32,.52),{.pai=g});
 for(double d:{.31,1.76})for(int i=0;i<2;i++)m.cil(.068,.067,{8.16,d+.155*i,-7.94},mat(i?"#FFAD22":"#C71707",{.emi=.34}),{.r={0,PI/2,0},.pai=raiz});
 auto r=[](int i){unsigned a=i*2654435761u;a=(a^(a>>16))*2246822519u;return ((a^(a>>13))&65535)/65535.;};
 for(int i=0;i<1390;i++){
  double a=r(i*5+1),d=r(i*5+2),u=r(i*5+3),b=r(i*5+4),h=r(i*5+5);
  double raio=i<310?.085+.124*u:.012+.068*u*u;
  double qt=55+44*a+4*h,x=-.25-3.12*a,y=.16+1.85*d,z=.2+.94*b;
  auto [v,f]=Mundo::ico(i<60?1:0);
  int j=0;for(auto& k:v)k=k*(raio*(.72+.48*r(1721+i*22+j++)));
  auto no=m.malha(v,f,terra[i%5],{.pai=raiz,.liso=1});
  no->move=[=](double q){
   double t=(q-qt)/30;
   if(t<0){double desl=pow(limita((q-48)/(qt-48),0.,1.),2.1);
    V3 p=leito(q)*V3{x*(1-desl),y,z*(1-desl)+(.19+.4*b)*desl};
    return lugar(p,{a*4+desl*3,h+desl*7,d*5});}
   V3 p=leito(qt)*V3{0,y,.19+.4*b};
   double piso=-9.47+.20*h+.26*S((qt-57)/46)-.12*std::abs(d-.5);
   double vy=1.77*(d-.5),vz=-1.8-1.9*u,vx=.45+1.91*h;
   double tc=(vz+sqrt(vz*vz+19.62*(p.z-piso)))/9.81;
   double l=std::min(t,tc),e=std::max(0.,t-tc),salto=std::max(0.,(1.33*b-4.9*e)*e);
   p=p+V3{vx*l+.28*h*S(e/.34),vy*l,vz*l-4.905*l*l+salto};
   double giro=std::min(t,tc+.2);
   return lugar(p,{a*4+3+giro*5,h+7+giro*10,d*5+giro*4});};
 }
}
}