#pragma once
#include <iterator>
#include <cmath>
namespace movimento {
// Pico (ajustada) — percurso em % nos 91 instantes originais do editor.
inline constexpr double percurso[]={0,0.006,0.023,0.052,0.093,0.147,0.215,0.296,0.392,0.504,0.631,0.776,0.938,1.118,1.318,1.538,1.78,2.045,2.334,2.649,2.992,3.364,3.767,4.203,4.676,5.187,5.74,6.339,6.988,7.692,8.455,9.285,10.189,11.176,12.256,13.443,14.752,16.205,17.825,19.647,21.713,24.084,26.841,30.101,34.026,38.826,44.669,51.353,58.012,63.793,68.514,72.355,75.531,78.205,80.495,82.483,84.228,85.774,87.153,88.392,89.509,90.522,91.442,92.28,93.046,93.746,94.388,94.975,95.514,96.008,96.461,96.876,97.256,97.602,97.918,98.206,98.466,98.702,98.914,99.103,99.271,99.42,99.549,99.66,99.754,99.832,99.894,99.941,99.974,99.994,100};
static_assert(std::size(percurso)==91);

// Posição normalizada. Os 90 intervalos originais duram 3 s a 30 fps.
inline double pico(double quadro, double inicio=0, double duracao=90) {
    if (duracao<=0) return quadro>=inicio ? 1. : 0.;
    double t=(quadro-inicio)*90./duracao;
    if (!(t>0)) return 0;
    if (t>=90) return 1;
    int i=int(t);
    return (percurso[i]+(percurso[i+1]-percurso[i])*(t-i))/100.;
}
// Impulso amortecido em unidades de quadro, ajustado para 30 fps.
inline double mola(double t, double frequenciaAngular=1.1, double amortecimento=.23) {
    return t<0 ? 0. : std::sin(t*frequenciaAngular)*std::exp(-t*amortecimento);
}
}
