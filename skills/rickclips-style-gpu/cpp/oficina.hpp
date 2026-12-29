#pragma once
#include "mundo.hpp"
// Ferragens e materiais em metros, em coordenadas locais. Compatível com grupos animados.
namespace oficina {
inline float banda(float lod,float ciclos){return limita(1.5f-2.f*lod*ciclos,0.f,1.f);}
inline Tinta metal(const string& cor,double rug=.225,double met=.75){
 auto t=mat(cor,{.rug=rug,.met=met,.esp=.86});
 t->pinta=[](Aqui& h){
   F3 p=h.p+F3(1.7f,5.3f,13.f)*h.sorte;
   float manchas=perlin(p*19.f),a=banda(h.lod,176), b=banda(h.lod,335);
   float risco=a*perlin(p*F3(14,18,176)), gr=b*perlin(p*335.f);
   h.cor=h.cor*limita(1.f+.27f*manchas+.15f*risco+.14f*gr,.54f,1.38f);
   h.rug=limita(h.rug+.13f*manchas+.12f*risco+.16f*gr,.095f,.78f);
   h.rampa+=F3(.042f*gr,.03f*manchas,.046f*risco);
 };
 return t;
}
// Fibra contínua no eixo X. O relevo e a rugosidade usam o mesmo veio que a cor.
inline Tinta madeira(const string& cor,double verniz=.38,int semente=1){
 auto t=mat(cor,{.rug=.75-.45*verniz,.esp=.27+.54*verniz,.classe=MADEIRA});
 t->pinta=[semente](Aqui& h){
   F3 p=h.p+F3(.7f,3.45f,1.15f)*float(semente);
   float a=perlin(p*F3(1.6f,5,5)), desvio=.015f*a+.0017f*std::sin(12*p.x);
   float v=p.y+desvio, z=p.z+desvio;
   float mi=perlin({p.x*3.3f,v*37,z*37}),fi=banda(h.lod,145)*perlin({p.x*6.2f,v*145,z*145});
   float vio=banda(h.lod,238)*perlin({p.x*11,v*238,z*238});
   float l=.94f+.32f*a+.54f*mi+.34f*fi+.33f*vio;
   h.cor=h.cor*limita(l,.43f,1.5f);h.rug=limita(h.rug+.27f*fi+.18f*mi,.24f,.93f);
   h.rampa+=F3(.009f*mi,.077f*fi+.052f*vio,.072f*fi);
 };
 return t;
}
inline Tinta borracha(const string& cor="#D21F19"){
 auto t=mat(cor,{.rug=.48,.esp=.66});
 t->pinta=[](Aqui&h){
   F3 p=h.p;
   float r=banda(h.lod,210)*perlin(p*210.f),m=perlin(p*32.f);
   float nervura=banda(h.lod,16)*std::pow(max(0.f,float(std::cos(2*PI*h.uv.y*13.5))),14.f);
   h.cor=h.cor*(1.f+.11f*r+.12f*m-.088f*nervura);
   h.rug=limita(.473f+.105f*r-.08f*m+.08f*nervura,.3f,.74f);
   h.rampa+=F3(.046f*r,.044f*m,.052f*r);
 };
 return t;
}
// Bézier cúbica em trechos de três controles. UV longitudinal em metros de arco.
inline No* mangueira(Mundo&m,const vector<V3>& pts,double r,Tinta t,No* pai=nullptr,int amostras=32){
 if(pts.size()<4 || (pts.size()-1)%3 || r<=0 || amostras<3)erro("Mangueira exige 3n+1 controles, raio positivo e 3 ou mais amostras");
 vector<V3> linha{pts.front()};vector<double> arco{0};
 for(size_t k=0;k+3<pts.size();k+=3)for(int j=1;j<=amostras;j++){
   double a=double(j)/amostras,b=1-a;
   V3 v=pts[k]*(b*b*b)+pts[k+1]*(3*b*b*a)+pts[k+2]*(3*b*a*a)+pts[k+3]*(a*a*a);
   double ds=tam(v-linha.back());if(ds<1e-7)continue;
   arco.push_back(arco.back()+ds);linha.push_back(v);
 }
 if(linha.size()<2)erro("Mangueira sem comprimento");
 vector<V3> v;vector<Face> f;const int n=36;
 Mundo::tubo_em(linha,vector<double>(linha.size(),r),n,v,f,[](double a,double d){return 1+.003*sin(11*a+29*d)+.004*sin(2*PI*13.5*d);});
 Ajuste o{.pai=pai,.liso=1};
 for(size_t k=1;k<linha.size();k++)for(int i=0;i<n;i++){
   double u=double(i)/n,w=double(i+1)/n;
   o.uv.insert(o.uv.end(),{{u,arco[k-1]},{w,arco[k-1]},{w,arco[k]},{u,arco[k]}});
 }
 return m.malha(v,f,t,o);
}
// A origem é a superfície de apoio. O Z local aponta para fora.
inline No* parafuso(Mundo&m,V3 ponto,V3 giro,double raio,Tinta tinta,No*pai=nullptr){
 if(raio<=0)erro("Raio de parafuso invalido");
 auto g=m.vazio(ponto,pai);g->l=lugar(ponto,giro,{1,1,1});
 static const auto esc=mat("#261B26",{.rug=.6,.met=.36});
 double r=raio;
 m.cil(1.1*r,.095*r,{0,0,.035*r},esc,{.pai=g,.n=24});
 m.torno({{1.04*r,.03*r},{1.045*r,.12*r},{.92*r,.19*r},{.69*r,.19*r}}, {},tinta,{.pai=g,.n=24});
 m.torno({{.81*r,.12*r},{.846*r,.32*r},{.72*r,.55*r},{.38*r,.76*r},{.001*r,.83*r}}, {},tinta,{.pai=g,.n=24});
 m.caixa({.91*r,.102*r,.065*r},{0,0,.795*r},esc,{.r={0,0,-.63},.bis=.02*r,.pai=g});
 return g;
}
// Fileira sempre no plano da face frontal (-Y), espaçamento uniforme.
inline void fileira(Mundo&m,V3 inicio,double passo,int quantidade,double raio,Tinta t,No*pai=nullptr){
 for(int j=0;j<quantidade;j++)parafuso(m,inicio+V3{j*passo,0,0},{PI/2,0,0},raio,t,pai);
}
inline void assoalho(Mundo&m,V3 centro,double largura,double profundidade,int n,const string&cor,No*pai=nullptr){
 if(n<1||largura<.06||profundidade/n<.04)erro("Dimensoes do assoalho invalidas");
 double dy=profundidade/n;
 auto ferro=metal("#5D4C4A",.43,.57);
 m.caixa({largura,profundidade,.025},centro-V3{0,0,.083},mat("#17121E"),{.pai=pai});
 for(int j=0;j<n;j++){
  V3 p=centro+V3{0,(j+.5)*dy-profundidade*.5,0};
  m.caixa({largura,dy-.012,.075},p-V3{0,0,.0375},madeira(cor,.53,j+12),{.bis=.005,.pai=pai});
  for(int k=-int(largura/1.4);k<=int(largura/1.4);k++)
   for(double s:{-.28,.28}){
    V3 a=p+V3{.68*k,s*dy,0};
    m.cil(.0105,.0016,a,mat("#21151C",{.rug=.81}),{.pai=pai,.n=14});
    parafuso(m,a,{},.008,ferro,pai);
   }
 }
}
}

namespace oficina {
// União fêmea para mangueiras, com anéis usinados e aleta de travamento.
inline No* engate(Mundo&m,V3 centro,V3 eixoSaida,No*pai=nullptr,double escala=1,bool invertido=false){
 if(tam(eixoSaida)<1e-7 || escala<=0)erro("Eixo ou escala de engate invalido");
 auto g=m.vazio(centro,pai);
 V3 z=uni(eixoSaida),y=uni(cruz(z,std::abs(z.z)<.97?V3(0,0,1):V3(0,1,0))),x=cruz(y,z);
 if(invertido){x=-x;y=-y;}
 g->l={{x*escala,y*escala,z*escala},centro};
 auto lat=metal("#E29A39"),a=metal("#754022",.31),bor=mat("#1A1824");
 m.torno({{.043,-.141},{.054,-.132},{.054,-.064},{.081,-.05},{.099,-.044},{.102,-.033},
          {.097,.003},{.102,.009},{.102,.018},{.096,.024},{.079,.025},{.078,-.039}}, {},lat,{.pai=g,.n=56});
 for(double t:{-.126,-.107,-.085})m.cil(.059,.009,{0,0,t},a,{.pai=g,.n=36});
 m.cil(.077,.019,{0,0,-.005},bor,{.pai=g,.n=48});
 m.torno({{.078,.014},{.076,.024},{.066,.024},{.065,.003}}, {},a,{.pai=g,.n=48});
 m.torno({{.065,.003},{.064,.021},{.059,.024},{.056,.003}}, {},bor,{.pai=g,.n=48});
 for(double t:{-.034,-.011,.011})m.cil(.103,.005,{0,0,t},a,{.pai=g,.n=52});
 m.caixa({.031,.042,.126},{-.089,0,.033},lat,{.bis=.006,.pai=g});
 m.caixa({.053,.04,.023},{-.08,0,.093},lat,{.bis=.004,.pai=g});
 return g;
}
// Centro da válvula, face do trem em -Y e saída da mangueira em -Z.
inline void registro(Mundo&m,V3 v,V3 apoio,No*pai=nullptr){
 auto lat=metal("#D58E37",.20),cu=metal("#B3521E",.225),a=metal("#252435",.26),miolo=metal("#A0390F",.292,.63);
 V3 f{PI/2,0,0};
 mangueira(m,{apoio,apoio+V3{0,-.189,0},v+V3{0,.255,0},v},.042,lat,pai);
 for(double b:{.04,.064})m.cil(.079,.016,v+V3{0,b,0},cu,{.r=f,.pai=pai,.n=36});
 m.cil(.086,.063,apoio,cu,{.r=f,.pai=pai,.n=36});
 m.cil(.103,.161,v+V3{0,.008,0},a,{.r=f,.pai=pai,.n=48});
 m.torno({{.087,-.046},{.102,-.03},{.104,.009},{.097,.03},{.080,.031},{.073,.019}},v+V3{0,-.093,0},lat,{.r=f,.pai=pai,.n=56});
 for(int i=0;i<4;i++){
   double t=.67+.5*PI*i;
   m.cil(.006,.009,v+V3{.088*cos(t),-.124,.088*sin(t)},a,{.r=f,.pai=pai,.n=12});
 }
 m.torno({{.091,.0},{.092,.004},{.087,.008},{.085,.0}},v+V3{0,-.12,0},cu,{.r=f,.pai=pai,.n=56});
 m.torno({{.078,.0},{.074,.018},{.065,.041},{.045,.058},{.021,.069},{.001,.071}},v+V3{0,-.106,0},miolo,{.r=f,.pai=pai,.n=56});
 m.torno({{.047,-.158},{.054,-.152},{.052,-.128},{.052,-.079},{.065,-.047},{.067,-.031}},v,cu,{.pai=pai,.n=40});
 for(double z:{-.148,-.129,-.08})m.torno({{.052,0},{.064,.004},{.063,.013},{.053,.015}},v+V3{0,0,z},lat,{.pai=pai,.n=40});
}
}