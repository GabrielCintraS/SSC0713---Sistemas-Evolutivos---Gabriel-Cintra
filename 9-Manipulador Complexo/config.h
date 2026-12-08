#ifndef CONFIG_H
#define CONFIG_H

#include <array>
#include <cmath>

#define MUT 0.01 // Taxa de mutação
#define TAM_HERANCA 5 // Qnt de gerações que levara em conta a herança

#define TAM_POP 5 // População inicial
#define QNT_JUNTA 4 // Quantidade de Junta


//Define pontos da trajetória 
#define N_PONTOS 4 // Numero de pontos para trajeória
#define RESOLUCAO 5 // Quantidade de sub-pontos entre pontos SUB_PONTOS =  RESOLUÇÃO - 1 
    const std::array<float, N_PONTOS> Px = {6.0,10.0,8.0,6.0};
    const std::array<float, N_PONTOS> Py = {6.0,8.0,10.0,6.0};
    const std::array<float, N_PONTOS> Pz = {6.0,8.0,10.0,6.0};

//Define Juntas de Rotação ou Prismática
    const std::array<char, QNT_JUNTA> tipo_junta {'R', 'R', 'P', 'R'};
//Define alcance máximo da junta
    const std::array<int, QNT_JUNTA> alcance_junta {360, 360, 4, 360};

//Define propriedades D-H do manipulador
    const std::array<float, QNT_JUNTA> coef_theta = {0, - M_PI, 0, 0};
    const std::array<float, QNT_JUNTA> coef_d = {4, 0, 6, 1.5};
    const std::array<float, QNT_JUNTA> coef_a = {0};
    const std::array<float, QNT_JUNTA> coef_alfa = {M_PI_2, -M_PI_2, 0, 0};

#endif