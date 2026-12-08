#include "ger_arq.h"
#include <stdio.h>
#include <iostream>
#include <vector>
#include <cstdio>  // Necessário para popen / _popen

FILE *dados;
FILE *manipulador;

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
void salvar_Manipulador(std::array<float, QNT_JUNTA> X,std::array<float, QNT_JUNTA> Y, std::array<float, QNT_JUNTA> Z){
    manipulador = fopen("manipulador.txt","w");
    fprintf(manipulador,"0 0 0\n");
    for (size_t i = 0; i < QNT_JUNTA; i++)
    {
        fprintf(manipulador,"%f %f %f\n",X[i],Y[i],Z[i]);
    }
    fclose(manipulador);
}

void gnuplot() {
    unsetenv("LD_LIBRARY_PATH");
    // Abre o gnuplot em modo de escrita
    FILE* gnuplotPipe = popen("gnuplot -persist", "w");

    if (!gnuplotPipe) {
        std::cerr << "Gnuplot não encontrado! Certifique-se de que ele está no PATH.\n";
        
    }
    // Ativa o modo de múltiplos gráficos dividindo a tela em 2 linha e 1 colunas
    fprintf(gnuplotPipe, "set multiplot layout 2,1\n");
 
    fprintf(gnuplotPipe, "set title 'Desempenho de cada indíviduo'\n");
    fprintf(gnuplotPipe, "set xlabel 'Numero de Gerações'\n");
    fprintf(gnuplotPipe, "set ylabel 'Fitness'\n");
    fprintf(gnuplotPipe, "set grid\n");
    
    // Plota as funções usando a própria sintaxe do Gnuplot
    fprintf(gnuplotPipe, "plot 'dados.txt' using 1:2 title 'Indv 1' with lines, ");
    for(int i =  3; i < TAM_POP+2;i++){
      fprintf(gnuplotPipe, "     '' using 1:%d title 'Indv %d' with lines, ",i,i-1);  
      if(i ==  TAM_POP+1){
        fprintf(gnuplotPipe, "     '' using 1:%d title 'Indv %d' with lines\n",i,i-1);
      }
    }

    // --- CONFIGURAÇÕES DO 3D ---
    // Aumenta a densidade da malha para o gráfico não ficar quadrado (padrão é 10x10)
    //fprintf(gnuplotPipe, "set isosamples 50, 50\n"); 
    
    // Adiciona um mapa de cores (color map) na superfície
    //fprintf(gnuplotPipe, "set pm3d\n"); 
    
    // Oculta as linhas traseiras do grid para dar percepção de profundidade
    //fprintf(gnuplotPipe, "set hidden3d\n"); 
    
    // Ajusta o ângulo de visão da câmera: 60 graus de elevação e 30 graus de rotação
    //fprintf(gnuplotPipe, "set view 60, 30\n");

    fprintf(gnuplotPipe, "set title 'Manipulador'\n");
    fprintf(gnuplotPipe, "set xlabel 'Eixo X'\n");
    fprintf(gnuplotPipe, "set ylabel 'Eixo Y'\n");
    fprintf(gnuplotPipe, "set zlabel 'Eixo Z'\n"); // Adiciona o rótulo do eixo Z
    fprintf(gnuplotPipe, "set grid\n");
    fprintf(gnuplotPipe, "plot 'manipulador.txt' title '-' with linespoints pt 7, '-' title '-' with points pt 7 ps 2 lc rgb 'red'\n");
    
    fprintf(gnuplotPipe, "%d %d %d\n",PONTO_X,PONTO_Y,PONTO_Z); // Ponto 1
    fprintf(gnuplotPipe, "e\n");

    // Desativa o multiplot para finalizar
    fprintf(gnuplotPipe, "unset multiplot\n");

    // Despeja os comandos acumulados no buffer
    fflush(gnuplotPipe);

    // Fecha o processo do gnuplot
    pclose(gnuplotPipe);
}