#include "compoe.hpp"
#include "basculante.hpp"
#include "cataratas.hpp"
#include "motorista.hpp"
const V3 solN{.52,.42,-.75};
void cena(Mundo&m){
m.ceu("ceu4_dia",{.amb="#8AAAE8",.forca=.69,.rot=61,.chao="#917458"});
m.sol(solN,4.1,"#FFE6BE");m.faixa_reflexo({-.8,-.63,.6},14,61,"#FFF2D1",2.4);m.faixa_reflexo({.44,-.8,.32},82,8,"#FFF2D3",3.3);m.faixa_reflexo({-.32,.91,.08},34,23,"#FFF1D7",.85);m.faixa_reflexo({.85,-.44,.17},10,55,"#CFE8FF",2.1);
auto r=m.vazio();r->move=plano1::base;pedreira::basculante(m,r,23.5);
cataratas::rochas(m); cataratas::margem(m); cataratas::penhasco(m);
for(double off:{2.1,6.4,10.6}){for(int a:{-1,1}){auto p=V3{4.38+off,-.01,1.32};auto d=V3{a*.31,0,-1.48};m.tubo({p,p+d},.036,pedreira::esmalte("#E96213"));m.tubo({p+d*.14,p+d*.37},.038,mat("#FFF1DD"));}
m.caixa({.98,.13,.16},{4.38+off,-.01,1.32},mat("#DA4A18"));for(int j=-2;j<3;j++)m.caixa({.092,.025,.161},{4.38+off+.193*j,-.08,1.32},mat("#FFF0DE"),{.r={0,.34,0}});}
}
void pintaN(Quadro&Q,int q){
using namespace plano1;
cataratas::paisagem(Q,q);
for(int t=64;t<113;t+=4)if(q>=t&&q<t+20)poeira(Q,q,V3{4.12,.42,.30},.71,t,8,Po().vida(18).alfa(.35).seed(t).vx(.72).vz(1.2).cor({"#947258","#E7DECC","#C0AA97"}));
auto baseQ=base(q);
Q.pinta([&](Canvas&c){
auto fixo=[&](double x,double y,double d,double z,bool ator){
 auto ponto=[&](double u,double v){return Q.proj(q,baseQ*V3{u/50,d,-v/50}).p;};
 V2 o=ponto(x,y),a=ponto(x+1,y)-o,b=ponto(x,y+1)-o;
 if(o.x<-300||o.x>1380)return;
 if(ator){a.x=b.y*.98;a.y=0;b.x=0;}
 c.save();c.translate(o.x,o.y);c.concat({a.x,a.y,b.x,b.y,0,0});c.translate(-x,-y);
 if(ator)pedreira::motorista(c,x,y,q);else pedreira::rotulos(c);
 c.restore();
};
fixo(205,319,-.07,0,true);fixo(195,367,-.05,0,false);
constexpr bool legendaDoExemplo=true;
if(!legendaDoExemplo)return;
c.scale(2.4);const char* txt=q<13?"He backed":q<23?"a dump":q<35?"truck up":q<51?"to Niagara":q<66?"Falls,":q<77?"dropped":q<91?"one last":q<112?"load of dirt,":q<123?"and turned":"it off.";
auto& f=fonte_legenda();double t=32.8;auto path=f.texto(txt,225-f.largura(txt,t)*.5,570,t);
c.drawPath(path,S(6,"#090711"));c.drawPath(path,F("#FFFFFF"));
});}
Historia historia(){
 Tons t{.csombra="#714B60",.esc="#725B91",.luz="#FFDEA1",.ar={"#A8CFE6",48,115,.55},.florada=.15,.vinheta=.05};
 return {.nq=140,.clipes={{.nome="A",.q0=0,.q1=139,.cam=plano1::caminho(),.mac=.13,.sol=solN,.tons=t,.ab=[](double){return 1.6;},.viva=0,.chao=-999,.mundo=cena,.cena=pintaN}}};}