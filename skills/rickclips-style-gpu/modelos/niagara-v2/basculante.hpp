#pragma once
#include "joias.hpp"
#include "automotivo.hpp"
#include "desgaste.hpp"
#include "trajeto.hpp"
namespace pedreira {
using oficina::metal;
inline void basculante(Mundo&m,No* raiz,double ang=24){
auto red=desgaste::lataria("#E82214",1.06f),wine=desgaste::lataria("#80160C",.91f),steel=desgaste::liga(mat("#E0D9CF",{.rug=.21,.met=.86,.esp=1}),.35f),black=desgaste::liga(metal("#25232B",.32,.59),.65f),glass=metal("#416989",.12,.66),gold=desgaste::liga(metal("#F5A226",.29,.43),.84f,true),rust=desgaste::liga(metal("#9C4515",.37,.55),.94f,true),rub=oficina::borracha("#211E20"),cream=metal("#FFF1C3",.29,.23);
V3 side{PI/2,0,0},front{0,-PI/2,0};
auto B=[&](double x,double d,double y,double w,double l,double h,Tinta t,double b=.65,double a=0){if(t==red)t=desgaste::lataria("#E92215",y>=386?1.29f:y>=364?.97f:y>=342?.70f:.27f,{w*.01,l*.01,h*.01});
if(b>=1.7){estampado(m,{x/50,d/50,-y/50},{w/50,l/50,h/50},b/50,t,raiz,{0,a,0});return;}m.caixa({w/50,l/50,h/50},{x/50,d/50,-y/50},t,{.r={0,a,0},.bis=b/50,.pai=raiz});};
auto C=[&](double x,double d,double y,double r,double l,Tinta t,V3 rot){m.cil(r/50,l/50,{x/50,d/50,-y/50},t,{.r=rot,.pai=raiz,.n=48});};
auto T=[&](double x,double d,double y,double u,double e,double v,double r,Tinta t){m.tubo({{x/50,d/50,-y/50},{u/50,e/50,-v/50}},r/50,t,{.pai=raiz});};
B(227,51,396,325,74,18,black);B(310,53,385,157,83,6,wine);
No* rodagem=m.vazio();rodagem->move=plano1::eixos;
for(double x:{120.,316.,370.})for(double d:{8.,89.}){
double r=x==120?32:29,y=452-r;roda(m,{x/50,d/50,-y/50},r/50,x==120?.43:.56,rodagem,x!=120);
}
B(108,54,374,101,79,58,red,6);B(106,54,350,100,81,13,red,6);
B(56,54,379,10,80,73,steel,4);B(51,54,379,3,72,65,black);
B(49,54,379,2,68,64,metal("#E8D9BD",.38,.52));for(int i=0;i<34;i++)B(48,21+i*2,379,.45,.18,62,metal("#DCCEB6",.39,.59));C(56,54,339,4,8,steel,{});C(56,54,335,6,2,steel,{});
B(47,54,356,2,29,7,red);B(45,54,356,2,21,2,cream);B(41,54,418,2,25,9,black);B(40,54,418,1,17,5,gold);B(50,53,418,14,111,13,steel,2);
for(int i=0;i<6;i++)C(42,6+18*i,418,2,2,black,front);
B(112,12,361,86,2,2,steel);B(157,8,367,10,17,50,red,4);B(188,32,411,66,12,15,black,3);for(double a:{71.,144.}){B(a,12,375,3,3,17,black,1);B(a,10,367,6,3,2,steel);};for(int i=0;i<12;i++)B(96+i*4,13,371,2.1,3,13,wine,1);
for(double d:{7.,99.}){
B(74,d,393,26,22,27,red,10);B(78,d,411,16,19,27,red,5);C(60,d,393,10,6,black,front);C(56,d,393,8,3,mat("#FFE7AC",{.rug=.18,.emi=.58}),front);anel(m,.176,.019,{1.13,d/50,-7.86},steel,front,raiz);C(74,d,368,3.2,2,mat("#FFB921",{.emi=.37}),{});
C(74,d,374,4,6,black,{});C(74,d,370,3.6,4,gold,{});
for(int j=0;j<=8;j++)anel(m,.731,.075,{2.4,(d-10+j*2.5)/50,-8.4},red,side,raiz,48,-.08,PI+.13);
anel(m,.735,.014,{2.4,(d-14)/50,-8.4},steel,side,raiz,56,0,PI);
}
B(194,52,367,71,98,48,red,4);B(194,54,391,75,94,4,black,1);B(194,52,324,69,95,47,glass,2);B(158,52,324,2,92,42,desgaste::vidro());B(154,51,324,3,3,43,red,1);T(155,50,345,154,72,325,.75,black);T(154,39,322,154,88,320,1,black);T(160,100,311,151,98,313,1.1,steel);B(151,98,324,6,7,23,steel,2);
B(195,3,322,53,5,41,mat("#391D26"));B(193,1,368,58,3,39,wine,2);B(193,-1,368,56,2,37,red,2);
for(double d:{2.,101.})for(double x:{161.,226.})B(x,d,323,6,6,50,red,1);
B(157,52,344,3,95,2,steel);B(156,52,303,3,95,3,steel);T(160,8,305,151,8,343,1.3,steel);T(155,7,344,155,7,301,1,steel);T(165,32,284,211,32,284,2,steel);C(166,32,284,4,6,black,front);B(194,51,298,77,109,8,red,3);B(196,2,306,47,5,4,black);B(185,3,326,27,6,25,esmalte("#61202B"),5);B(191,51,292,82,111,8,cream,3);
for(int i=0;i<5;i++)B(163,10+21*i,287,7,6,4,gold,1.8);
T(156,50,342,156,51,320,.8,black);T(155,-2,302,155,-2,349,1.4,steel);B(154,-5,328,6,7,23,steel,2);
B(193,-2,346,67,3,4,steel);for(double yy:{353.,380.}){B(168,-4,yy,3,3,7,steel,1);C(168,-6,yy,1,1,black,side);}B(192,-3,350,57,2,2,cream);T(208,-6,352,213,-7,345,1.4,wine);T(213,-7,345,228,-7,345,1.4,wine);T(228,-7,345,230,-7,352,1.4,wine);;B(216,-3,354,12,4,2,steel);
for(int i:{398,415})B(193,6,i,57,23,6,black,1),B(193,-6,i,57,3,4,metal("#716A61",.32,.67),1),B(193,-8,i-2,57,1,1,steel);
C(245,8,404,14,46,desgaste::liga(metal("#B4ACA2",.34,.78),.88f),front);for(double x:{226.,259.}){C(x,8,404,14.5,2.7,black,front);anel(m,.292,.013,{(x-1.6)/50,8./50,-404./50},steel,front,raiz);};
C(234,78,321,4,115,steel,{});C(234,78,284,4.3,18,black,{});T(234,78,264,239,78,258,4,steel);T(239,78,258,248,78,258,4,black);
plano1::hidraulica(m,raiz,wine,steel,black);
for(int d:{14,83}){C(390,d,384,6,18,black,side);C(390,d-10,384,3,2,steel,side);}
for(int i=0;i<12;i++)B(96+i*4,11.5,371,1.4,1.4,12,black,.6);
B(42,51,418,1,26,9,black);B(76,28,424,40,38,15,black,2);
auto chassi=raiz;No*g=m.vazio({},raiz);g->move=plano1::leito;raiz=g;
B(-91,55,-3,187,108,9,black);for(int i=0;i<12;i++)B(-178+i*16,54,4,6,102,9,esmalte("#914321",.44));
for(int j=0;j<4;j++)B(-91,4,-14-j*12,182,6,11.9,desgaste::tabua(oficina::madeira(j%2?"#EC8C21":"#E78116",.47,14+j),j));
for(int i:{-58,-9})B(-91,1,i,188,7,5,gold);
for(int i=0;i<=6;i++){double x=-181+30*i;B(x,0,-34,7,8,55,rust);B(x,-4,-34,5,2,54,gold);B(x,-5,-34,2,.6,45,rust);for(double y:{-13.,-54.})B(x,-6,y,9,1.6,4,gold);
for(double z:{10.,56.})oficina::parafuso(m,{x/50,-.114,z/50},side,.033,steel,g);}
B(-183,54,-43,5,106,79,desgaste::tabua(oficina::madeira("#E28A22"),-1));B(-198,54,-82,37,112,5,gold);B(-198,54,-79,37,112,2,rust);for(int i=0;i<6;i++)B(-164+i*30,0,-32,21,3,1.8,rust);C(1,-5,-58,5,8,black,side);C(1,-10,-58,2.8,3,steel,side);
for(int d=3;d<110;d+=21)B(-187,d,-43,5,5,79,esmalte("#A74612",.34));
for(int i=0;i<4;i++){double z=-18-i*11;T(-178,-6,z,-174,-12,z,1.3,steel);T(-174,-12,z,-156,-12,z,1.3,steel);T(-156,-12,z,-152,-6,z,1.3,steel);}
B(-91,106,-32,182,6,56,oficina::madeira("#CE751C"));
auto portao=m.vazio({},g);portao->move=[](double q){
double a=plano1::angulo(q),abrir=plano1::S((q-49)/24),fechar=plano1::S((q-99)/22);
double arco=abrir*(-a-rad(41-39*fechar)+.047*sin(q*.34));
return lugar({.03,0,1.16},{0,arco,0});};
plano1::descarga(m,chassi,portao);
}
}