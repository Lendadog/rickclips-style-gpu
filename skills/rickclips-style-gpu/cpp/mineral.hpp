#pragma once
#include "desgaste.hpp"
namespace desgaste {
// Fraturas e estratos na mesma escala em blocos de vários tamanhos.
// Distância entre os dois planos de quebra mais próximos.
inline float quebra(F3 p) {
    int x=int(std::floor(p.x)),y=int(std::floor(p.y)),z=int(std::floor(p.z));
    float r0=16,r1=16;
    for(int k=z-1;k<=z+1;k++) for(int j=y-1;j<=y+1;j++)for(int i=x-1;i<=x+1;i++) {
        unsigned b=unsigned(i)*2654435769u ^ unsigned(j)*2246822519u ^ unsigned(k)*3266489917u;
        b=(b^(b>>16))*2246822519u; b^=b>>13;
        F3 d=p-F3(i+.13f+float(b&255)*.0029f,j+.13f+float((b>>8)&255)*.0029f,k+.13f+float((b>>16)&255)*.0029f);
        float r=ponto(d,d);
        if(r<r0){r1=r0;r0=r;}else if(r<r1)r1=r;
    }
    return std::sqrt(r1)-std::sqrt(r0);
}
struct Perfil {
    float veio, fenda, altura, camada;
    explicit Perfil(F3 p){
        F3 q=p*F3(3.35f,3.75f,4.3f);
        float u=perlin(q),v=perlin(q*2.46f),w=perlin(q*6.63f);
        float x=quebra(p*F3(2.06f,2.19f,2.31f)+F3(.18f*v,.11f*u,.15f*v)+F3(w,-w,.6f*w)*.085f);
        float y=std::abs(v+.19f*w+.16f);
        fenda=faixa(.068f,.005f,x)*faixa(-.4f,.20f,v)+.54f*faixa(.065f,.013f,y)*faixa(.02f,.35f,u);
        veio=faixa(.062f,.005f,std::abs(x-.094f))*faixa(.09f,-.2f,w);
        float estrato=p.z*9.3f-p.x*2.1f+.49f*u+.20f*v+.13f*w;
        camada=std::abs(std::remainder(estrato,1.f));
        altura=.019f*u+.012f*v+.0065f*w-.008f*fenda+.003f*veio+.006f*camada+.012f*std::min(x,.14f);
    }
};
inline Tinta rocha(const string& cor){
    auto t=mat(cor,{.rug=.54,.esp=.38});
    t->pinta=[](Aqui& h){
        F3 p=h.p+F3(13,7.4f,16.7f)*h.sorte;
        // Varia a direção do acamamento de pedra para pedra.
        float incl=.83f*(2*h.sorte-1);
        p.z+=p.x*incl;
        Perfil a(p);
        float s=std::max(.005f,h.lod*.76f);
        float dx=(Perfil(p+F3(s,0,0)).altura-a.altura)/s;
        float dy=(Perfil(p+F3(0,s,0)).altura-a.altura)/s;
        float dz=(Perfil(p+F3(0,0,s)).altura-a.altura)/s;
        float placa=perlin(p*2.75f),terra=perlin(p*11.5f);
        float gr=grano(h,p,62),areia=grano(h,p,108);
        float topo=faixa(-.2f,.72f,h.n.z);
        float umido=faixa(.21f,-.51f,h.p.z+.35f*placa+.21f*terra+.10f*gr);
        float lamina=faixa(.097f,.002f,a.camada);
        float mica=faixa(.29f,.55f,gr+.38f*terra);
        h.cor=meio(h.cor,h.cor*F3(.53f,.72f,.98f),faixa(.2f,-.24f,placa)*.90f);
        h.cor=h.cor*limita(.49f+.79f*topo+.72f*placa+.56f*terra+.33f*gr+.20f*areia-.28f*lamina,.14f,1.84f);
        h.cor=meio(h.cor,{.37f,.264f,.147f},limita(.14f*a.veio+.12f*mica,0.f,1.f));
        h.cor=h.cor*(1-.67f*umido)*(1-.79f*a.fenda);
        h.rug=limita(.64f-.26f*umido+.13f*terra+.12f*gr-.12f*mica,.27f,.81f);
        h.esp=.21f+.25f*umido+.09f*topo;
        h.rampa+=F3(dx+incl*dz,dy,dz)*.94f+F3(gr,areia,gr-.52f*areia)*.177f;
    };
    return t;
}
}