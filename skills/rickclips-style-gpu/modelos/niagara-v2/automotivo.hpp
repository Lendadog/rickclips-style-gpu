#pragma once
#include "joias.hpp"
#include "oficina.hpp"
namespace pedreira {
inline Tinta esmalte(const string& cor,double brilho=.205){
 auto t=mat(cor,{.rug=brilho,.met=.12,.esp=.97});
 t->pinta=[](Aqui&h){
 float a=perlin(h.p*7.f),b=perlin(h.p*55.f),c=perlin(h.p*184.f);
 h.cor=h.cor*(1.f+.055f*a+.033f*b+.025f*c);
 h.rug+=.026f*b+.014f*c;h.rampa+=F3(.008f*b,.006f*a,.009f*c);};return t;
}
// Arredondamento geometrico: a silhueta acompanha a normal, mesmo em contraluz.
inline No* estampado(Mundo&m,V3 p,V3 tam,double r,Tinta t,No* pai,V3 rot={}){
 double h[]={tam.x*.5,tam.y*.5,tam.z*.5};
 r=std::min({r,h[0]*.98,h[1]*.98,h[2]*.98});
 vector<V3> v; vector<Face> faces;int idx[8][8][8]={};
 auto vert=[&](int a,int b,int c){
 int& id=idx[a][b][c];if(id)return id-1;
 int q[]={a,b,c};double d[3],w[3];
 for(int k=0;k<3;k++){double s=q[k]<4?-1:1;d[k]=s*(h[k]-r);w[k]=s*(3-std::min(q[k],7-q[k]))/3.;}
 v.push_back(V3{d[0],d[1],d[2]}+uni(V3{w[0],w[1],w[2]})*r);id=int(v.size());return id-1;};
 for(int k=0;k<3;k++)for(int end:{0,7})for(int i=0;i<7;i++)for(int j=0;j<7;j++){
 auto g=[&](int u,int b){return k==0?vert(end,u,b):k==1?vert(b,end,u):vert(u,b,end);};
 Face face={g(i,j),g(i+1,j),g(i+1,j+1),g(i,j+1)};if(!end)std::reverse(face.begin(),face.end());faces.push_back(face);}
 auto a=m.malha(v,faces,t,{.pai=pai,.liso=1});a->l=lugar(p,rot);return a;
}
inline void roda(Mundo&m,V3 centro,double raio,double largura,No*pai,bool poeira=true){
 No*g=m.vazio(centro,pai);g->move=[=](double q){double t=limita(q/34,0.,1.);return lugar(centro,{0,.68*t*t*(3-2*t)/raio,0});};double s=raio/32,l=largura*.5;
 V3 giro{PI/2,0,0};
 auto crom=mat("#E9E3D6",{.rug=.18,.met=.89,.esp=1}),aco=oficina::metal("#BBAFA0",.34,.77),aco2=oficina::metal("#574F44",.34,.76),ver=esmalte("#F23117"),breu=mat("#151118"),pneu=oficina::borracha("#242125");
 auto barro=mat(poeira?"#63513E":"#382E28",{.rug=.78,.esp=.17});
 barro->pinta=[](Aqui&h){float a=perlin(h.mundo*23.f),b=perlin(h.mundo*120.f);h.cor=h.cor*limita(.85f+1.f*a+.6f*b,.16f,1.65f);h.rampa+=F3(.15f*b,.12f*a,.20f*b);};
 auto torno=[&](std::initializer_list<V2> pontos,Tinta t){vector<V2> pf;for(auto a:pontos)pf.push_back({a.x*s,l+a.y*s});m.torno(pf,{},t,{.r=giro,.pai=g,.n=72,.liso=1});};
 torno({{16,-2* l/s},{27,-2*l/s},{30,-2*l/s+3},{30,-2.7},{29,-.6},{27,.9},{24,1.7},{21,1.1},{18,.3},{16,0},{16,-2*l/s}},pneu);
 torno({{.1,-5},{17,-5},{17,.5},{16.5,1.8},{15.5,1.9},{14,-.3},{.1,-.3}},aco);
 torno({{.1,-1},{13,-1},{13.9,0},{13.1,1.9},{11,3.2},{7,3.6},{.1,3.6}},ver);
 torno({{.1,2},{6.4,2},{6.5,4.4},{5.8,5.9},{4.9,6.3},{.1,6.3}},aco2);
 torno({{0.1,5.7},{4.5,5.7},{4.3,7.1},{3.3,7.5},{.1,7.5}},aco);
 for(auto a:{V3{16.1,2,.64},V3{13.8,.9,.44},V3{6,5,.36},V3{4.3,7,.24},V3{19,.82,.35},V3{21,1.36,.24},V3{26,1.43,.32},V3{27,1.12,.24}})anel(m,a.x*s,a.z*s,{0,-l-a.y*s,0},a.x<18?crom:pneu,giro,g,64);
 for(int i=0;i<10;i++){double a=i*.2*PI;
 auto pos=[&](double ang,double r,double d){return V3{r*s*cos(ang),-l-d*s,r*s*sin(ang)};};
 m.cil(1.25*s,.39*s,pos(a+.1*PI,10.8,3.16),breu,{.r=giro,.pai=g,.n=12});
 m.cil(1.72*s,.9*s,pos(a,10.4,3.4),aco2,{.r=giro,.pai=g,.n=16});
 m.cil(1.44*s,1.7*s,pos(a,10.4,4.4),crom,{.r=giro,.pai=g,.n=6});
 m.cil(1.04*s,.55*s,pos(a,10.4,5.3),mat("#E9C598",{.rug=.25,.met=.36}),{.r=giro,.pai=g,.n=12});}
 for(int i=0;i<38;i++)for(int j=-2;j<=2;j++){
 double a=(i+.26*abs(j)+.06*(i%2))*2*PI/38;
 V3 pos{30.35*s*sin(a),j*l*.379,30.35*s*cos(a)};
 m.caixa({4.36*s,l*.411,3.3*s},pos,barro,{.r={0,a,(j==0?0:j>0?.45:-.45)},.bis=.46*s,.pai=g});
 if(abs(j)==2)m.caixa({3.46*s,2.4*s,3.3*s},{28.43*s*sin(a),j*.477*l,28.43*s*cos(a)},barro,{.r={0,a,.13},.bis=.38*s,.pai=g});
 }
}
}