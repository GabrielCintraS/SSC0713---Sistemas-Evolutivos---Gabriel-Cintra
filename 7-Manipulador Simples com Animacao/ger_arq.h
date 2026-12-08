#pragma once

#include <array>

#include "config.h"


void salvar_Pontos(int gen, std::array<float, TAM_POP> nota, bool evoluido);

void salvar_Manipulador(std::array<float, QNT_JUNTA> X,std::array<float, QNT_JUNTA> Y, std::array<float, QNT_JUNTA> Z, int gen, bool evoluido);

void gnuplot(int gen);