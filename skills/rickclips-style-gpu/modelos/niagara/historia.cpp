#include "compoe.hpp"
#include "basculante.hpp"
#include "cataratas.hpp"
#include "motorista.hpp"
const V3 solN{.52,.42,-.75};
void cena(Mundo&m){
m.ceu("ceu4_dia",{.amb="#8AAAE8",.forca=.69,.rot=61,.chao="#917458"});
m.sol(solN,4.1,"#FFE6BE");m.faixa_reflexo({-.8,-.63,.6},14,61,"#FFF2D1",2.4);m.faixa_reflexo({.44,-.8,.32},82,8,"#FFF2D3",3.3);m.faixa_reflexo({-.32,.91,.08},34,23,"#FFF1D7",.85);m.faixa_reflexo({.85,-.44,.17},10,55,"#CFE8FF",2.1);
auto r=m.vazio();r->l=lugar({-4.87,0,9.015},{0,-.042,0});pedreira::basculante(m,r,23.5);
cataratas::rochas(m);
for(int a:{-1,1}){auto p=V3{4.38,-.74,1.47};auto d=V3{a*.172,0,-.79};m.tubo({p,p+d},.036,pedreira::esmalte("#E96213"));m.tubo({p+d*.14,p+d*.37},.038,mat("#FFF1DD"));}
m.caixa({.48,.13,.1},{4.38,-.74,1.47},mat("#493B33"));
}
void pintaN(Quadro&Q,int){
cataratas::paisagem(Q);
Q.pinta([](Canvas&c){c.scale(2.4);
pedreira::motorista(c,205,319);pedreira::rotulos(c);
});}
Historia historia(){
 Tons t{.csombra="#714B60",.esc="#725B91",.luz="#FFDEA1",.ar={"#A8CFE6",23,110,.63},.florada=.15,.vinheta=.05};
 return {.nq=1,.clipes={{.nome="A",.q0=0,.q1=0,.cam={{0,{-9.3,-17.5,.68},{0,0,1.1},2500,0}},.sol=solN,.tons=t,.fo={{0,19.8}},.ab=[](double){return 1.6;},.viva=0,.mundo=cena,.cena=pintaN}}};}