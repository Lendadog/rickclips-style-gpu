#pragma once
#include "placa.hpp"
namespace placa {
using namespace foto;
struct Consulta{F3 o;float fim;F3 d;float tipo;};
struct Inst{f4 a,b,c,t;int raiz,base,mask,obj;};
static_assert(sizeof(Inst)==80&&sizeof(No4)==128&&sizeof(Tri4)==160&&sizeof(Batida)==20&&sizeof(Consulta)==32);
struct Geometria {
 Buffer arv,faces,inst;
 const Cena& cena;
 Geometria(const Cena& C):cena(C){
  motor();
  vector<Inst> copias;
  auto nos=C.r.arv; vector<Tri4> tris;
  map<const Malha*,pair<int,int>> enderecos;
  auto v=[](F3 p){return f4{p.x,p.y,p.z,0};};
  for(int id:C.r.ordem){
   auto& c=C.r.c[id];auto m=c.m;
   if(!enderecos.count(m)){
    enderecos[m]={int(nos.size()),int(tris.size())};
    nos.insert(nos.end(),m->arv.begin(),m->arv.end());
    tris.insert(tris.end(),m->f.begin(),m->f.end());
   }
   auto [a,b]=enderecos.at(m);
   int mask=(c.camera?1:0)|(c.sombra?2:0)|(c.rebate?4:0);
   copias.push_back({v(c.i.a),v(c.i.b),v(c.i.c),v(c.l.t),a,b,mask,id});
  }
  arv.copia(nos);faces.copia(tris);inst.copia(copias);
 }
};
struct Operador{
 Fila fila{"lancar"};Buffer a,b;
};
struct Pacote {
 const Geometria& mundo;vector<Consulta> itens;vector<Batida> volta;
 explicit Pacote(const Geometria& c):mundo(c){}
 int poe(const Raio& r,int tipo){
  int i=int(itens.size());itens.push_back({r.o,r.t,r.d,float(tipo)});return i;
 }
 void executa(){
   size_t n=itens.size();volta.resize(n);if(!n)return;
   const auto& C=mundo.cena;
   if(C.r.arv.empty()){for(auto& b:volta)b=Batida{};itens.clear();return;}
   thread_local Operador O;
   auto& f=O.fila;auto& m=motor();
   O.b.reserva(n*sizeof(Batida));f.envia(O.a,itens);
   f.arg(0,mundo.arv);f.arg(1,mundo.faces);f.arg(2,mundo.inst);f.arg(3,O.a);f.arg(4,O.b);
   f.roda(n);f.recebe(O.b,volta);m.raios+=n;
   // Se o candidato mais próximo for um recorte transparente, continue pela
   // rotina original, que conhece UVs e máscaras. Pilha cheia segue a mesma via.
   size_t conta=0;
   for(size_t i=0;i<n;i++){
     auto& b=volta[i];
     if(b.obj==-1)continue;
     if(b.obj>=0&&Cena::passa(C.r.c[b.obj],C.w,b.tri,b.u,b.v))continue;
     auto& v=itens[i];b=Batida{};C.bate(Raio{v.o,v.d,v.fim},b,int(v.tipo));conta++;
   }
   m.resgates+=conta;itens.clear();
 }
 bool tampou(int id) const{return id>=0&&volta[id].obj>=0;}
};
inline void filtrar(Img& L,Img& V,const Img& N,const Img& Z,int vezes,float fl){
 if(!ligada()){foto::limpa(L,V,N,Z,vezes,fl);return;}
 V=borra(V,1.2);
 Buffer l[2],v[2],n,z;Fila f("limpar");
 f.envia(l[0],L.p);f.envia(v[0],V.p);f.envia(n,N.p);f.envia(z,Z.p);
 l[1].reserva(L.p.size()*4);v[1].reserva(V.p.size()*4);
 f.arg(2,n);f.arg(3,z);f.arg(6,L.w);f.arg(7,L.h);f.arg(8,L.c);f.arg(10,fl);
 for(int i=0;i<vezes;i++){
    int j=i%2;f.arg(0,l[j]);f.arg(1,v[j]);f.arg(4,l[1-j]);f.arg(5,v[1-j]);f.arg(9,1<<i);
    f.roda(Z.p.size());
 }
 f.recebe(l[vezes%2],L.p);motor().pixels+=Z.p.size()*vezes;
}
// Registra a amostra solar na mesma ordem do motor; luzes de pontos com
// múltiplas sombras usam a soma original na CPU.
inline int luz(Pacote& fila,const Sup& s,F3 d,Grao& k,F3& cor,F3* br){
 auto& C=fila.mundo.cena;
 if(!C.lp.empty()){cor=C.direta(s,d,&k,br);return -1;}
 if(ponto(s.n,C.dsol)<=0||ponto(s.ng,C.dsol)<=-.05f||claro(C.w.csol)<=0)return -1;
 Grao copia=k;
 F3 sol=cone(C.dsol,float(C.w.sol_ang),copia.u(),copia.u());
 cor=C.direta(s,d,&k,br,false);
 return fila.poe({s.p+s.ng*2e-3f,sol},1);
}
struct Rebote{
 F3 c,L,e;int sombra=-1;
 F3 valor(F3 mais={})const{
   F3 t=c*(L+mais)+e;float r=max(t.x,max(t.y,t.z));return r>4?t*(4/r):t;
 }
};
struct Amostra{
 Raio r;Batida b;Sup S;Grao k{};F3 br,di,li,F,rx;
 bool reb=false,reflete=false;float t=1e9f;
 int sombra=-1,alvo=-1;
 Raio prox;
 Rebote um,dois;
};
struct BlocoGPU {
 Pacote f; const Cena& C;
 vector<Amostra> pts;
 vector<int> extra;
 vector<int> vivos;
 BlocoGPU(const Geometria& g):f(g),C(g.cena){}
 // Cada estágio só precisa da interseção anterior. A semente pertence à
 // amostra, independente da posição do trabalho na fila de raios.
 void acerta(Amostra& a,Rebote& b,bool outro){
   auto h=f.volta[a.alvo];a.alvo=-1;auto r=a.prox;
   if(h.obj<0){b.e=C.ambiente(r.d);return;}
   if(outro)a.t=h.t;
   auto S=C.sup(r,h,h.t*C.px*4,false);b.e=S.emi;
   if(S.crua)return;
   b.c=S.cor;b.sombra=luz(f,S,r.d,a.k,b.L,nullptr);
   if(outro){
     a.prox={S.p+S.ng*2e-3f,cosseno(S.n,a.k.u(),a.k.u())};
     a.alvo=f.poe(a.prox,2);
   }
 }
 void reflexo(Amostra& a,int base){
   auto& S=a.S;auto r=a.r;
   float nv=max(.02f,-ponto(S.n,r.d)),k5=std::pow(1-nv,5.f)*(1-S.rug)*(1-S.rug);
   F3 f0=mistura(F3(.08f,.08f,.08f)*S.esp,S.cor,S.met);
   a.F=f0+(F3(1,1,1)-f0)*k5;
   if(S.m->classe==TACO)a.F+=F3(.03f,.03f,.03f)+F3(.25f,.25f,.25f)*std::pow(1-nv,4.f);
   a.reflete=claro(a.F)>.05f&&(a.k.i<base||S.met>.3f);
   if(!a.reflete)return;
   F3 rf=r.d-S.n*(2*ponto(S.n,r.d));
   rf=cone(uni(rf),S.rug*S.rug*.9f,a.k.u(),a.k.u());
   if(ponto(rf,S.ng)<.01f)rf=uni(rf+S.ng*(.02f-ponto(rf,S.ng)));
   a.prox={S.p+S.ng*2e-3f,rf};a.alvo=f.poe(a.prox,2);
 }
 template<class T>void gera(int primeiro,int npx,int W,const vector<T>& tiro,Grau g,double esc){
   int tot=g.base+g.borda;
   pts.clear();pts.resize(npx*g.base);extra.assign(npx,-1);vivos.clear();
   auto atira=[&](int i,int j,int idx){
      int x=(primeiro+i)%W,y=(primeiro+i)/W;
      auto& a=pts[idx];auto& t=tiro[j];const auto& c=t.c;
      double u=((x+t.x)/esc-540)/c.f,v=((y+t.y)/esc-960)/c.f;
      a.r={F3(c.C),F3(uni(c.R.a*u+c.R.b*v+c.R.c))};
      a.k={emb(uint32_t(y)*65537u+uint32_t(x)*257u+1u),j,tot};
      a.alvo=f.poe(a.r,0);
   };
   auto resolve=[&](int idx){
     auto& a=pts[idx];a.b=f.volta[a.alvo];a.alvo=-1;
     if(a.b.obj<0)return -1;
     a.S=C.sup(a.r,a.b,a.b.t*C.px,true);
     if(!a.S.crua)vivos.push_back(idx);
     return C.r.c[a.b.obj].no;
   };
   for(int i=0;i<npx;i++)for(int j=0;j<g.base;j++)atira(i,j,i*g.base+j);
   f.executa();
   int adicionais=0;
   for(int i=0;i<npx;i++){
     int id=-1;F3 n0;bool borda=false;
     for(int j=0;j<g.base;j++){
       auto idx=i*g.base+j;auto& a=pts[idx];int no=resolve(idx);
       F3 n=a.S.crua?-a.r.d:a.S.ng;
       if(j==0){id=no;n0=n;}else if(id!=no||ponto(n0,n)<.85f)borda=true;
     }
     if(borda){extra[i]=int(pts.size())+adicionais;adicionais+=g.borda;}
   }
   int ini=int(pts.size());pts.resize(ini+adicionais);
   if(adicionais){
    for(int i=0;i<npx;i++)if(extra[i]>=0)for(int j=0;j<g.borda;j++)atira(i,g.base+j,extra[i]+j);
    f.executa();for(int i=ini;i<int(pts.size());i++)resolve(i);
   }
   for(int i=0;i<npx;i++){
     bool recebeu=false;
     for(int j=0;j<(extra[i]<0?g.base:tot);j++){
       auto& a=pts[j<g.base?i*g.base+j:extra[i]+j-g.base];
       if(a.b.obj==-1||a.S.crua)continue;
       const auto& s=a.S;
       a.sombra=luz(f,s,a.r.d,a.k,a.di,&a.br);
       a.reb=(j<g.base&&!(j&1))||!recebeu;
       if(a.reb){
        recebeu=true;
        auto d=cosseno(s.n,a.k.faixa_(),a.k.u());
        if(ponto(d,s.ng)<.02f)d=uni(d+s.ng*(.05f-ponto(d,s.ng)));
        a.prox={s.p+s.ng*2e-3f,d,60};a.alvo=f.poe(a.prox,2);
       }
     }
   }
   f.executa();
   for(int id:vivos){
      auto& a=pts[id];if(f.tampou(a.sombra)){a.di={};a.br={};}
      if(a.reb)acerta(a,a.um,true);
   }
   f.executa();
   for(int id:vivos){
      auto& a=pts[id];if(f.tampou(a.um.sombra))a.um.L={};
      if(a.alvo>=0)acerta(a,a.dois,false);
      reflexo(a,g.base);
   }
   f.executa();
   for(int id:vivos){
      auto& a=pts[id];if(f.tampou(a.dois.sombra))a.dois.L={};
      if(a.reb)a.li=a.um.valor(a.dois.valor());
      if(a.reflete){a.um={};acerta(a,a.um,false);}
   }
   f.executa();
   for(int id:vivos){
     auto& a=pts[id];if(!a.reflete)continue;
     if(f.tampou(a.um.sombra))a.um.L={};
     a.rx=a.F*a.um.valor();
   }
 }
};
}