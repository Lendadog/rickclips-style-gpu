#pragma once
#include "oficina.hpp"

// Revestimentos em metros. Cada máscara pertence à peça e segue seu movimento.
namespace desgaste {
inline float faixa(float a, float b, float x) {
    float t=limita((x-a)/(b-a),0.f,1.f);
    return t*t*(3-2*t);
}
inline float grano(const Aqui& h, F3 p, float f) {
    return perlin(p*f)*limita(1.55f-h.lod*f,0.f,1.f);
}
inline F3 meio(const F3& a,const F3& b,float t){return a+(b-a)*t;}
struct Residuos {
    F3 p;
    float manchas, fio, areia, barro, seco, pontos;
    Residuos(const Aqui& h,float carga): p(h.p+F3(7.4f,8.7f,4.3f)*h.sorte) {
        manchas=perlin(p*4.6f)+.52f*perlin(p*13.f);
        fio=perlin(p*F3(35,36,3.2f));
        areia=grano(h,p,93.f);
        float migalha=perlin(p*32.f);
        float a=manchas+.42f*fio+.48f*migalha+.35f*areia;
        pontos=faixa(.38f,.59f,areia+.32f*migalha+.13f*manchas)*limita(carga,0.f,1.f);
        barro=faixa(.83f,1.14f,a+.53f*carga)*carga;
        seco=faixa(.03f,.93f,a+.41f*carga)*carga;
    }
    void deposita(Aqui& h,float fator=1)const{
        float s=limita(fator*(.31f*seco+.64f*barro+.65f*pontos),0.f,.96f);
        F3 po=meio({.245f,.126f,.049f},{.083f,.039f,.014f},faixa(.07f,.85f,barro+areia*.55f));
        h.cor=meio(h.cor,po*(1.f+areia*.72f),s);
        h.rug=limita(h.rug+(.72f-h.rug)*s,.08f,.9f);
        h.esp*=1-.69f*s;
        h.met*=1-.94f*s;
        h.rampa+=F3(areia,fio,manchas)*(.17f*s);
    }
};
// Curvatura de chapa estampada, verniz e barro na soleira.
inline Tinta lataria(const string& cor,float carga,V3 meia={}) {
    auto t=mat(cor,{.rug=.173,.met=.17,.esp=1.0});
    t->pinta=[=](Aqui& h){
        float v=meia.z>0?h.p.z/float(meia.z):0;
        float u=meia.x>0?h.p.x/float(meia.x):0;
        float baixo=meia.z>0?faixa(-.07f,-1.f,v):.36f;
        float canto=faixa(.78f,1.f,std::max(std::abs(v),std::abs(u)));
        Residuos a(h,carga*(.54f+.51f*baixo+.11f*canto));
        float largo=perlin(a.p*2.1f),micro=perlin(a.p*21.f);
        float risco=faixa(.40f,.60f,perlin(a.p*F3(3.2f,13,75))+.20f*largo);
        h.cor=h.cor*limita(.88f+.13f*largo+.16f*a.manchas+.08f*a.areia-.12f*canto,.54f,1.14f);
        h.rug+=.018f+.039f*a.manchas+.015f*micro+.025f*a.areia+.06f*risco;
        float frente=faixa(.7f,.98f,-h.n.y);
        float ombro=frente*faixa(.17f,.37f,float(meia.z));
        h.rampa+=F3(-.072f*u*ombro+.018f*largo+.008f*micro,.013f*micro,
                    -(.119f*v+.034f*v*v*v+.012f*u)*ombro+.012f*largo+.004f*micro+.004f*a.areia);
        h.cor=meio(h.cor,F3(.35f,.212f,.105f),risco*.20f);
        float lasca=canto*faixa(.37f,.60f,a.areia+.42f*micro+.16f*a.manchas);
        h.cor=meio(h.cor,{.14f,.082f,.048f},lasca);
        a.deposita(h,.94f);
    };
    return t;
}
// A curvatura do vidro desloca o reflexo do próprio céu ao longo do para-brisa.
inline Tinta vidro(){
    auto t=mat("#3B81AA",{.rug=.14,.met=.30,.esp=.85});
    t->pinta=[](Aqui& h){
        float v=h.p.z/.42f;
        float poeira=faixa(.70f,.99f,std::abs(v)+.1f*perlin(h.p*14.f));
        h.rampa+=F3(0,-.030f*h.p.y,-.107f*v-.022f*h.p.y-.022f);
        h.rug+=.19f*poeira;
        h.cor=h.cor*(.78f-.24f*v);
    };
    return t;
}
inline Tinta liga(Tinta base,float carga,bool pintado=false) {
    auto t=std::make_shared<Material>(*base);
    t->pinta=[=](Aqui& h){
        Residuos a(h,carga);
        float lixa=perlin(a.p*F3(4,55,80));
        float risco=faixa(.42f,.57f,lixa+.20f*a.manchas);
        h.cor=h.cor*(.93f+.20f*a.manchas+.15f*lixa-.2f*risco);
        h.rug=limita(.83f*h.rug+.08f*a.manchas+.075f*lixa+.11f*risco,.115f,.44f);
        h.esp=.99f;
        h.rampa+=F3(.022f*a.fio,.024f*a.manchas,.034f*lixa+.018f*a.areia);
        if(pintado) {
            float l=faixa(.27f,.58f,a.areia+.37f*a.fio+.39f*a.manchas);
            h.cor=meio(h.cor,{.11f,.052f,.018f},l*.88f);
            h.met=.47f;
        }
        a.deposita(h,.83f);
    };
    return t;
}
inline Tinta tabua(Tinta t,int i){
    auto original=t->pinta;
    t->pinta=[=](Aqui& h){
        original(h);
        // Juntas horizontais e escorridos verticais junto às nervuras.
        float j=i<0?faixa(.67f,.79f,std::abs(h.p.z)):faixa(.06f,.119f,std::abs(h.p.z));
        float x=i<0?std::abs(std::remainder(h.p.y+.18f,.42f)):std::abs(std::remainder(h.p.x+.018f,.6f));
        float apoio=faixa(.16f,.045f,x);
        Residuos a(h,.66f+.35f*apoio+.12f*j);
        float fluxo=perlin(a.p*F3(15,12,1.75f));
        float veio=perlin(a.p*F3(3.9f,7,75));
        float falha=faixa(.3f,.54f,veio+.21f*fluxo+.11f*a.fio);
        float oxido=faixa(.19f,.65f,fluxo+.27f*a.areia+.24f*apoio+.14f*j);
        h.cor=h.cor*limita(1.02f+.24f*fluxo+.19f*veio-.23f*j-.27f*apoio+.17f*a.manchas,.32f,1.25f);
        h.cor=meio(h.cor,{.088f,.028f,.008f},oxido*.35f);
        h.cor=meio(h.cor,{.60f,.28f,.075f},falha*.54f);
        h.rug=limita(.30f+.14f*fluxo+.14f*veio+.08f*j,.19f,.64f);
        h.esp=.76f;
        h.rampa+=F3(.068f*fluxo,.03f*a.areia,.11f*veio);
        a.deposita(h,.78f);
    };
    return t;
}
}
