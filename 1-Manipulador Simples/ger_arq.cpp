#include "ger_arq.h"
#include <stdio.h>
#include <iostream>
#include <vector>
#include <cstdio>  // Necessário para popen / _popen

FILE *dados;

void salvar_Pontos(int gen, std::array<float, TAM_POP> nota, bool evoluido){
    if(gen == 0){
        dados = fopen("dados.txt", "w");  
    }
    if(evoluido == true){
        fclose(dados);
    }else{
        fprintf(dados,"%d ", gen);  
        for(size_t i = 0; i < TAM_POP;i++){
            fprintf(dados,"%f ", 1000-nota[i]);
        }
        fprintf(dados,"\n");
    }
}

void gnuplot() {
    // Abre o gnuplot em modo de escrita
    FILE* gnuplotPipe = popen("gnuplot -persist", "w");

    if (!gnuplotPipe) {
        std::cerr << "Gnuplot não encontrado! Certifique-se de que ele está no PATH.\n";
        
    }

    // Envia comandos diretamente para o Gnuplot
    fprintf(gnuplotPipe, "set title 'Desempenho de cada indíviduo'\n");
    fprintf(gnuplotPipe, "set xlabel 'Numero de Gerações'\n");
    fprintf(gnuplotPipe, "set ylabel 'Fitness'\n");
    fprintf(gnuplotPipe, "set grid\n");
    
    // Plota as funções usando a própria sintaxe do Gnuplot
    fprintf(gnuplotPipe, "plot 'dados.txt' using 1:2 title 'Curva 1' with lines, ");
    for(int i =  3; i < TAM_POP+2;i++){
      fprintf(gnuplotPipe, "     '' using 1:%d title 'Curva %d' with lines, ",i,i-1);  
      if(i ==  TAM_POP+1){
        fprintf(gnuplotPipe, "     '' using 1:%d title 'Curva %d' with lines\n",i,i-1);
      }
    }
    
    // Despeja os comandos acumulados no buffer
    fflush(gnuplotPipe);

    // Fecha o processo do gnuplot
    pclose(gnuplotPipe);
}