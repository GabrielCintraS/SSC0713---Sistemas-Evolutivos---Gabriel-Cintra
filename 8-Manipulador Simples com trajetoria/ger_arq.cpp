#include "ger_arq.h"
#include <stdio.h>
#include <iostream>
#include <vector>
#include <cstdio>  // Necessário para popen / _popen
#include <thread> // Para gerenciar a pausa
#include <chrono> // Para gerenciar o tempo da pausa

FILE *dados;
FILE *leitura;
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
void salvar_Manipulador(std::array<float, QNT_JUNTA> X,std::array<float, QNT_JUNTA> Y, std::array<float, QNT_JUNTA> Z, int gen, bool evoluido){
    if(gen == 0){
        manipulador = fopen("manipulador.txt","w");
    }
    if(evoluido == true){
        fclose(manipulador);
    }else{
        fprintf(manipulador,"0 0 0\n");
        for (size_t i = 0; i < QNT_JUNTA; i++)
        {
            fprintf(manipulador,"%f %f %f\n",X[i],Y[i],Z[i]);
        }
    }
    
    
}

void gnuplot(int gen, std::array<float, N_PONTOS> Px, std::array<float, N_PONTOS> Py) {
    //unsetenv("LD_LIBRARY_PATH");
    // Abre o gnuplot em modo de escrita
    char bloco[100];

    FILE* gnuplotPipe = popen("gnuplot -persist", "w");

    if (!gnuplotPipe) {
        std::cerr << "Gnuplot não encontrado! Certifique-se de que ele está no PATH.\n";
        
    }

    leitura = fopen("manipulador.txt","r");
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
    fprintf(gnuplotPipe, "set xlabel 'Posição X'\n");
    fprintf(gnuplotPipe, "set ylabel 'Posição Y'\n");
    fprintf(gnuplotPipe, "set xrange [-20:20]\n");
    fprintf(gnuplotPipe, "set yrange [-20:20]\n");
    //fprintf(gnuplotPipe, "set zlabel 'Eixo Z'\n"); 
    fprintf(gnuplotPipe, "set grid\n");
    for (size_t i = 0; i < gen; i++)
    {   
        fprintf(gnuplotPipe, "plot '-' title 'pontos' with points  pt 5 lc rgb 'red', '-' title 'movimento' with linespoints pt 7 lc rgb 'blue'\n");
        for (size_t j = 0; j < N_PONTOS; j++)
        {
            fprintf(gnuplotPipe, "%f %f\n",Px[j],Py[j]);
        }
        fprintf(gnuplotPipe, "e\n");

        for (size_t j = 0; j < QNT_JUNTA+1; j++)
        {
            if(std::fgets(bloco, sizeof(bloco), leitura ) != nullptr){
                float x,y,z;
                if (std::sscanf(bloco, "%f %f %f", &x, &y, &z) == 3) {
                    fprintf(gnuplotPipe, "%f %f %f\n",x,y,z); // Ponto
                }
            }
        }
        fprintf(gnuplotPipe, "e\n");
        // Despeja os comandos acumulados no buffer
        fflush(gnuplotPipe);
        std::this_thread::sleep_for(std::chrono::milliseconds(10));

        
    }

    
    //fprintf(gnuplotPipe, "'' '-' title '-' with points pt 7 ps 2 lc rgb 'red'\n"); 
    

    fclose(leitura);
    // Fecha o processo do gnuplot
    pclose(gnuplotPipe);
}