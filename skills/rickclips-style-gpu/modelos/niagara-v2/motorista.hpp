#pragma once
#include "compoe.hpp"
namespace pedreira {
inline void motorista(Canvas&c,double x,double y,double q){
auto e=[&](double a,double b,double u,double v,string cor){c.drawPath(el(a+x,b+y,u,v),F(cor));};
auto l=[&](double a,double b,double u,double v,double w,string cor){c.drawLine(x+a,y+b,x+u,y+v,S(w,cor));};
string k="#251929",p="#FFF4E8";
l(-6,15,-31,20,4.3,k);l(-6,15,-31,20,2.6,"#A24B34");e(-6,18,10,5,k);e(-6,18,8,4,"#AA4931");
for(int i=0;i<3;i++)l(-12+i*4,16,-8+i*4,21,.7,"#F5B68A");
l(-6,14,-19,20,4,k);l(-6,14,-19,20,2.1,"#AA5239");
e(0,2,14,14.6,k);e(.3,2.4,12.9,13.1,"#EFD4CB");e(.6,3,12.2,11.6,p);
e(-10,1,2.8,6,"#573034");e(-6,6,2.5,1.2,"#FFC8B9");e(9,5,2.6,1.2,"#E6C1BC");
l(-5,1.8,-.5,3.2,1.1,k);l(3,3.2,8,1.8,1.1,k);
l(-5,5,-1,5.5,.85,k);l(3,5.4,7,4.8,.85,k);
if(q<12){e(1.5,9,3.3,1.75,k);e(1.5,9.7,1.55,.6,"#CE726F");}else{l(-1,9,2,8,1,k);l(2,8,5,9,1,k);}
e(0,-6,14.3,10,k);e(0,-6,13.5,9.1,"#BA6419");e(-2,-7,11.4,7.9,"#E79B28");e(-4,-9,7.7,5.3,"#F8BC46");
l(2,-14,4,-11,1,"#FFF1A3");l(4,-11,5,-6,1,"#FFE89A");l(6,-11,7,-6,.7,"#99531A");
e(0,-3,16.5,3,k);e(0,-3.7,16,2.2,"#C1721E");e(-1,-4.3,15.3,1.5,"#FCC55B");
l(-15,-4,-9,-3.5,.9,"#FFF6BE");
}
inline void rotulos(Canvas&c){
auto&f=fonte_legenda();auto nome=[&](string s,double x,double y,double w,string cor,double b=0){double t=w/f.largura(s,1);auto p=f.texto(s,x-w*.5,y+t*.36,t);if(b)c.drawPath(p,S(b,"#090711"));c.drawPath(p,F(cor));};
nome("NIAGARA",195,361,25,"#FFE3A1");nome("17",195,367,6,"#FFE3A1");c.drawPath(el(195,367,4.7,4.7),S(.6,"#FAD794"));
for(int a:{-1,1})for(int i=0;i<3;i++)c.drawLine(195+a*5,366+i*1.4,195+a*(14-i*2),366+i*1.4,S(.72,"#FFE3A1"));
nome("EARTHWORKS",195,374,19,"#FFEAB0");nome("Frontier",82,354,21,"#FFEABC");
}
}