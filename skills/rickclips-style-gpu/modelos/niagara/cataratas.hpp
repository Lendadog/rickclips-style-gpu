#pragma once
#include "compoe.hpp"
namespace cataratas {
inline double sat(double x){return x<0?0:x>1?1:x;}
inline double ease(double x){x=sat(x);return x*x*(3-2*x);}
inline double rand2(int x,int y){unsigned a=unsigned(x)*374761393u+unsigned(y)*668265263u;a=(a^(a>>13))*1274126177u;return (a^(a>>16))/4294967296.;}
inline double n(double x,double y){int i=floor(x),j=floor(y);double u=ease(x-i),v=ease(y-j);return (1-v)*((1-u)*rand2(i,j)+u*rand2(i+1,j))+v*((1-u)*rand2(i,j+1)+u*rand2(i+1,j+1));}
inline double f(double x,double y,int k=5){double z=0,a=.55;for(int i=0;i<k;i++){z+=a*(n(x,y)-.5);a*=.54;double b=x*1.83+y*.93;x=y*1.83-x*.93;y=b+17;}return z;}
inline V3 mixN(V3 a,V3 b,double t){return a+(b-a)*sat(t);}
inline void rochas(Mundo&m){
auto pedra=[](const string&cor){
auto t=mat(cor,{.rug=.48,.esp=.41});
t->pinta=[](Aqui&h){
F3 p=h.p;float a=perlin(p*13.f),b=perlin(p*46.f),c=perlin(p*131.f),e=perlin(p*F3(6,7,32)+F3(a,a,a));
h.cor=h.cor*limita(.93f+.71f*a+.55f*b+.25f*c+.64f*e,.22f,1.74f);
h.rampa+=F3(.24f*b+.12f*c,.28f*e,.26f*a-.14f*c);};
return t;};
Tinta ts[]={pedra("#625043"),pedra("#463E38"),pedra("#876955"),pedra("#63574D")};
auto bloco=[&](double x,double d,double top,double r,double h,int j){
auto [v,faces]=Mundo::ico(2);int i=0;for(auto&u:v){
double l=.86+rand2(++i,j)*.27;
u=V3{(x-225+u.x*r*l)/50,d+u.y*r*l/54,(400-top-h+u.z*h*l)/50+1.1};}
m.malha(v,faces,ts[j%4],{.liso=2});};
for(int j=0;j<5;j++)for(int i=0;i<22;i++){int id=j*24+i;double x=i*20-11, d=1.36-j*.65;bloco(x,d,427+rand2(id,8)*13+j*3,21+rand2(id,9)*14,39,id);}
for(int i=0;i<120;i++)bloco(rand2(i,56)*412,-1.2-rand2(i,87)*1.1,438+rand2(i,3)*42,4+rand2(i,25)*14,8+rand2(i,43)*15,i);
bloco(143,.3,432,42,38,1);bloco(210,.25,429,43,28,5);bloco(444,-.71,416,27,42,15);bloco(62,-.95,422,28,42,18);bloco(101,-.85,428,30,26,17);bloco(228,-1.02,416,23,28,13);bloco(363,-.65,420,22,22,19);
}
inline V3 ceu(double x,double y){
V3 c=mixN({69,148,215},{145,219,250},y/172);c=mixN(c,{255,242,221},(y-173)/145);
double a=f(x/41,y/30),b=f(x/13,y/11,3),l=(y-275)/48+2*a+.32*b;
for(auto p:{V3{362,-10,77},V3{13,94,28},V3{93,132,21},V3{388,164,17},V3{189,215,19},V3{302,241,32},V3{65,275,42}}){
double dx=(x-p.x)/p.z,dy=(y-p.y)/p.z;l=std::max(l,1.-sqrt(dx*dx+dy*dy)+a*.63+b*.41);}
c=mixN(c,mixN({242,233,220},{197,193,183},a*.55+l*.28),ease(l*1.78+.36));
if(y>257){
if(x<39&&y>277+x*.08)c=mixN({100,95,110},{180,161,150},.52+.2*cos(y*2)+b);
for(int i=0;i<3;i++){
double u=x+i*175,d=n(u/22,4),k=f(u/6,y/6,4);
double z=y-309-i*14+d*22+k*14+8*sin(u/9);V3 leaves=mixN({35,52,57},{144,167,64},.73-z/43+k*1.59+a*.74);
c=mixN(c,mixN(leaves,{144,175,199},.48-.16*i),ease(z*.17));}
c=mixN(c,{136,132,122},ease((y-358+22*b)/23));}
return c;}
inline V3 agua(double x,double y,double tempo){
double t=tempo*75;
double a=f(x/63,(y-t)/39),b=f(x/27+2*a,(y-t)/15,4);
double edge=641-.13*x+53*a+13*b+8*sin(x*.043);
double dy=y-edge;
double u=x-16*a+4*b,v=y-t+12*a+3*b;
double w=f(u/40,v/14),s=f(u/6,v/2,4);
double p=f(x/50+w*.4,(y-t)/17+a);
V3 c=mixN({12,33,41},{60,119,121},.39+a*.9+b*.6+p);
c=mixN(c,{160,183,184},ease(.03+1.45*w+.32*s+p*.96));
double foam= .22-abs(w+.11*b)+b*.64+s*.34-std::min(.5,abs(y-515+x*.08)*.006);
c=mixN(c,{221,220,212},ease(foam*4.4));
c=mixN(c,{202,205,198},ease((.035-abs(w+.09+a*.3))*19)*sat(.44+s+b+.2));
double z=x-.245*(y-590)+17*f(x/60,y/99)+2.8*b;
double stream=f(z/22,(y-t)/47),r=f(z/6,(y-t)/19,4),spray=f(z/48,(y-t)/79);
double q=.37+stream*.91+r*.42+spray*1.24+b*.35+(y-630)/312;
V3 fall=mixN({22,64,71},{225,219,207},ease(q*1.72));
fall=mixN(fall,{127,127,118},sat(.12-r*.7-stream*.15+.21*b));
double crista=0;
for(int linha=0;linha<5;linha++){
 double yy=478+linha*29-.076*x+20*f(x/65,linha*12.6+tempo)+22*f(x/32,linha*5.1+tempo)+6*sin(x*.09+linha*6+tempo);
 double dist=(y-yy+13*b+6*s+12*w);
 double corte=ease(.24+f(x/33,linha*4.3)*3.4+(linha<2?.25:0));
 double peso=corte*ease((12-abs(dist))/10);
 c=mixN(c,{6,29,35},peso*.48);
 crista=std::max(crista,corte*ease((7-abs(dist+4+3*s))/7));
}
c=mixN(c,{254,247,228},crista*.87);
c=mixN(c,{9,36,46},ease((y-526+x*.06)/62)*.34);
return mixN(c,fall,ease((dy+5+32*stream+8*r)/14));}
inline void paisagem(Quadro&Q,double tempo=0){
paralelo(Q.H,[&](int j){for(int i=0;i<Q.W;i++){
double x=i/(2.4*Q.e),y=j/(2.4*Q.e),z=*Q.z.em(i,j);
double mask=y<425?0:ease((y-525+.145*x+49*f(x/60,y/37)+14*f(x/11,y/9))/4);
if(z>24||z<=0)mask=1;if(!mask){auto col=Q.a.em(i,j);double v=1.04+.06*ease((440-y)/150);for(int k=0;k<3;k++)col[k]=float((col[k]-.25)*v+.25);continue;}
V3 cor=y<380?ceu(x,y):agua(x,y,tempo);
if(y>370&&y<421)cor=mixN(cor,{179,185,179},.27);if(y>387&&y<459&&x<386)cor=cor*(1-.72*ease((y-387)/45));
auto p=Q.a.em(i,j);p[0]+=mask*(cor.x/255-p[0]);p[1]+=mask*(cor.y/255-p[1]);p[2]+=mask*(cor.z/255-p[2]);
}},8);}
}