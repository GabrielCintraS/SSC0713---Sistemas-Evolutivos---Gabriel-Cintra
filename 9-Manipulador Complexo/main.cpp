#include <cstdlib>
#include <ctime>
#include <iostream>
#include <cmath>
#include <array>
#include <Eigen/Dense>

#include "config.h"
#include "ger_arq.h"

using namespace std;

float pop[TAM_POP][QNT_JUNTA];

float avaliar(int i, float PONTO_X, float PONTO_Y, float PONTO_Z);
array<float, QNT_JUNTA> crossover(int i, int melhor);
array<float, QNT_JUNTA>  mutacao(int i, int mut_variavel);
void manipulador(int melhorindice, int gen, bool evoluido);

int main()
{   
    //Define propriedades da população
    float nota_herdada[TAM_POP][TAM_HERANCA] = {0};
    array<float, TAM_POP> nota;

    //Define os pontos e sub_pontos
    array<float, (N_PONTOS-1)*RESOLUCAO+1> X = {0};
    array<float, (N_PONTOS-1)*RESOLUCAO+1> Y = {0};
    array<float, (N_PONTOS-1)*RESOLUCAO+1> Z = {0}; 

    //Define propriedades geracionais
    float melhornota = 1000, melhornota_ger = 1000, piornota = 0, piornota_anterior = 0;
    int piorindice = 0, piorindice_anterior = 0, melhorindice = 0, melhorindice_ger = 0;
    int gen = 0, geracoes_sem_melhoria = 0;
    float nota_referencia = melhornota;
    bool evoluido = false;

    //Define propriedades de mutação
    int tentativas_de_mut = 0;
    int mut_variavel = 1;
    
    // Resolução de pontos
    for (size_t i = 0; i < N_PONTOS - 1; i++)
    {
        float dif_x = (Px[i + 1] - Px[i]) / RESOLUCAO;
        float dif_y = (Py[i + 1] - Py[i]) / RESOLUCAO;
        float dif_z = (Pz[i + 1] - Pz[i]) / RESOLUCAO;

        for (size_t j = 0; j < RESOLUCAO; j++)
        {
            size_t idx = j + (i * RESOLUCAO);
            X[idx] = Px[i] + (j * dif_x);
            Y[idx] = Py[i] + (j * dif_y);
            Z[idx] = Pz[i] + (j * dif_z);
        }
    }

    // Se os vetores X,Y Z tiverem espaço para o ponto final:
    X[(N_PONTOS - 1) * RESOLUCAO] = Px[N_PONTOS - 1];
    Y[(N_PONTOS - 1) * RESOLUCAO] = Py[N_PONTOS - 1];
    Z[(N_PONTOS - 1) * RESOLUCAO] = Pz[N_PONTOS - 1];

    std::srand(std::time({}));
    
    //Gerar população 
    for(int j = 0; j < TAM_POP;j++){
        for(int k = 0; k < QNT_JUNTA; k++){
            pop[j][k] = (rand() % alcance_junta[k]) ;
        }
    }
    //Looping principal de trajetória
    for (size_t p = 0; p < (N_PONTOS-1)*RESOLUCAO+1; p++)
    {
        float ponto_x = X[p];
        float ponto_y = Y[p];
        float ponto_z = Z[p];
    
        // 1. Reinicia os controles para o novo ponto alvo
        evoluido = false;
        melhornota = 1000;
        nota_referencia = 1100;
        geracoes_sem_melhoria = 0;
        tentativas_de_mut = 0;
        mut_variavel = 1;

        // 2. Limpa o buffer de herança para não misturar notas do ponto anterior
        for (size_t i = 0; i < TAM_POP; i++) {
            for (size_t j = 0; j < TAM_HERANCA; j++) {
                nota_herdada[i][j] = 0.0f;
            }
        }
        //-------------------
        // LOOPING EVOLUTIVO
        //-------------------
        do{
            //Reinicia as notas da geração
            melhornota_ger = 1000; 
            piornota = 0;
            piornota_anterior = 0;

            //Avaliar a população e encontrar o melhor de todos da geração
            for(size_t i = 0; i < TAM_POP;i++){
                nota_herdada[i][gen % TAM_HERANCA] = avaliar(i, ponto_x,ponto_y,ponto_z);

                if(nota_herdada[i][gen % TAM_HERANCA] < melhornota_ger){
                    melhornota_ger = nota_herdada[i][gen % TAM_HERANCA];
                    melhorindice_ger = i;
                }

            }
            //Encontra o melhor de todos global
            for (size_t i = 0; i < TAM_POP; i++)
            {   
                int qnt_do_buffer = 0;
                nota[i] = 0;
                for (size_t j = 0; j < TAM_HERANCA; j++) {
                    if(nota_herdada[i][j] > 0.01) {
                        nota[i] += nota_herdada[i][j]; // Soma a nota válida
                        qnt_do_buffer++;
                    }
                }
                //Faz a média da nota da herança dos ultimo individuos
                nota[i] = nota[i]/qnt_do_buffer;
                if(nota[i] < melhornota){
                    melhornota = nota[i];
                    melhorindice = i;
                }
                if(nota[i] > piornota){
                    piornota = nota[i];
                    piorindice = i;
                }
            }
            //Encontra o segundo pior
            for (size_t i = 0; i < TAM_POP; i++)
            {
                if (nota[i] > piornota_anterior  && nota[i] < piornota)
                {
                    piornota_anterior = nota[i];
                    piorindice_anterior = i;
                }
            }
            //Predação aleatória
            if(gen % 10 == 0){
                if (piorindice != melhorindice && piorindice != melhorindice_ger){
                    for (size_t i = 0; i < QNT_JUNTA; i++)
                    {   
                        //Randomiza todas as juntas do pior indivíduo
                        pop[piorindice][i] = (rand() % alcance_junta[i]);
                    }
                }                
            }
            //Predação sintese
            if (piorindice_anterior != melhorindice && piorindice_anterior != melhorindice_ger) {
                for (size_t i = 0; i < QNT_JUNTA; i++)
                {   
                    float melhor_ang = 0;
                    for (size_t j = 0; j < TAM_POP; j++)
                    {
                        //Faz a sintese do melhor individuo possivel naquela geração
                        if(j != piorindice){
                            melhor_ang += pop[j][i];
                        }
                    }
                    
                    pop[piorindice_anterior][i] = melhor_ang/(TAM_POP-1);
                }
            }
            
            //printf("Gen:%d Melhor de todos: %f, Melhor Anterior: %f\n", gen, melhornota,nota_referencia);  

            //Salva os pontos em um arquivo txt para depois ser plotado
            salvar_Pontos(gen, nota, evoluido);
            manipulador(melhorindice, gen, evoluido);

            //Avalia o melhor de todos global com o melhor de todos anterior
            if(fabs(nota_referencia-melhornota) < 0.0001f){
                geracoes_sem_melhoria++;
            }else{
                geracoes_sem_melhoria = 0;
                nota_referencia = melhornota;
            }
            // Se o numero de gerações que a nota não varia tanto, encerra o looping
            if(geracoes_sem_melhoria >= 100){
                evoluido = true;
                gen++;
                break;
            }
            // Se chegar em um ponto de estagnação, aumenta a mutação exponencialmente
            if(geracoes_sem_melhoria >= 1){
                mut_variavel *= 5;
                tentativas_de_mut++;
                if(tentativas_de_mut == 5){
                    tentativas_de_mut = 0;
                    mut_variavel = 1;
                }
            }

            //Cruzar a população com o melhor de todos global e o da geração
            for(size_t i = 0; i < TAM_POP;i++){
                if(i != melhorindice && i != melhorindice_ger){
                    auto filho = crossover(i, melhorindice_ger);
                    for (int j = 0; j < QNT_JUNTA; j++){
                        pop[i][j] = filho[j];
                    }  
                }
                
            }
            //Mutar a população exceto o melhor de todos global e o da geração
            for(size_t i = 0; i < TAM_POP;i++){
                if(i != melhorindice && i != melhorindice_ger){
                    auto mutados = mutacao(i,mut_variavel);
                    for (int j = 0; j < QNT_JUNTA; j++){
                        pop[i][j] = mutados[j];
                    }  
                }
            }
            gen++;
        }while(!evoluido);
    }
    salvar_Pontos(gen,nota,evoluido);
    manipulador(melhorindice,gen,evoluido);
    gnuplot(gen,Px,Py,Pz);
    
    return 0;  
}

float avaliar(int i, float PONTO_X, float PONTO_Y, float PONTO_Z){
    float pos_x = 0;
    float pos_y = 0;
    float pos_z = 0;
    Eigen::Matrix4d Temp;
    Eigen::Matrix4d H = Eigen::Matrix4d::Identity();
    for (size_t j = 0; j < QNT_JUNTA; j++)
    {
        if(tipo_junta[j] == 'R'){
            Temp << cos(pop[i][j]+coef_theta[j]), -sin(pop[i][j]+coef_theta[j])*cos(coef_alfa[j]),  sin(pop[i][j]+coef_theta[j])*sin(coef_alfa[j]), coef_a[j]*cos(pop[i][j]+coef_theta[j]),
                    sin(pop[i][j]+coef_theta[j]),  cos(pop[i][j]+coef_theta[j])*cos(coef_alfa[j]), -cos(pop[i][j]+coef_theta[j])*sin(coef_alfa[j]), coef_a[j]*sin(pop[i][j]+coef_theta[j]),
                    0, sin(coef_alfa[j]), cos(coef_alfa[j]), coef_d[j],
                    0, 0, 0, 1;
        }
        if(tipo_junta[j] == 'P'){
            Temp << cos(coef_theta[j]), -sin(coef_theta[j])*cos(coef_alfa[j]),  sin(coef_theta[j])*sin(coef_alfa[j]), coef_a[j]*cos(coef_theta[j]),
                    sin(coef_theta[j]),  cos(coef_theta[j])*cos(coef_alfa[j]), -cos(coef_theta[j])*sin(coef_alfa[j]), coef_a[j]*sin(coef_theta[j]),
                    0, sin(coef_alfa[j]), cos(coef_alfa[j]), pop[i][j]+coef_d[j],
                    0, 0, 0, 1; 
        }
        H *= Temp;
    }
    pos_x = H(0,3);
    pos_y = H(1,3);
    pos_z = H(2,3);

    float dif_x = -0.2 +(rand() % 5 + 1)*0.1 + pos_x - PONTO_X;
    float dif_y = -0.2 +(rand() % 5 + 1)*0.1 + pos_y - PONTO_Y;
    float dif_z = -0.2 +(rand() % 5 + 1)*0.1 + pos_z - PONTO_Z;
    return sqrt(pow(dif_x,2)+pow(dif_y,2)+pow(dif_z,2));
}

array<float, QNT_JUNTA> crossover(int i, int melhor){
    array<float, QNT_JUNTA> cromossomo{};
    // Realiza o crossover entre o melhor de todos e o indivíduo
    for(int j = 0; j < QNT_JUNTA; j++){
        cromossomo[j] = (pop[i][j]+pop[melhor][j])/2;
    }
    return cromossomo;
}

array<float, QNT_JUNTA>  mutacao(int i, int mut_variavel){
    array<float, QNT_JUNTA> mutados{};
    for(int j = 0; j < QNT_JUNTA; j++){
        mutados[j] = pop[i][j];
    }
    int maximo_mut = 0;
    int junta_da_mutacao[3] = {QNT_JUNTA,QNT_JUNTA,QNT_JUNTA};
    int qnt = rand() % 10 + 1;
    //Verifica o máximo de mutações possíveis
    if(qnt >= 5 && qnt <= 10){
        maximo_mut = 1;
    }else if(qnt >= 2 && qnt <= 4){
        maximo_mut = 2;
    }else{
        maximo_mut = 3;
    }
    //Define qual junta irá mutar (Valores Diferentes)
    for (size_t j = 0; j < maximo_mut; j++)
    {
        bool diferente;
        do { 
            diferente = true;
            int novo_valor = rand() % QNT_JUNTA; // Guarda o valor sorteado temporariamente
            // Verifica as posições já sorteadas (de 0 até j-1)
            for (size_t k = 0; k < j; k++)
            {
                if (junta_da_mutacao[k] == novo_valor) {
                    diferente = false;
                    break; // Se já achou repetido, para a verificação
                }
            }
            // Se for realmente diferente, salva no array
            if (diferente) {
                junta_da_mutacao[j] = novo_valor;
            }
        } while (!diferente);
    }

    // Muta apenas as juntas escolhidas para serem mutadas
    for(int j = 0; j < QNT_JUNTA; j++){
        bool validar = false;
        for (size_t k = 0; k < maximo_mut; k++)
        {
            if(junta_da_mutacao[k] == j){
                validar = true;
            }
        }
        if(validar){
            int pos_neg = rand() % 2;
            if(pos_neg == 0){
                mutados[j] = pop[i][j] + (MUT*mut_variavel);  
            }else if(pos_neg == 1){
                mutados[j] = pop[i][j] - (MUT*mut_variavel);  
            }  
            if(pop[i][j] >= alcance_junta[j]){
                pop[i][j] = alcance_junta[j];
            }
            if(pop[i][j] <= 0){
                pop[i][j] = 0;
            }
        }
        
        
    }
    
    return mutados;
}

void manipulador(int melhorindice, int gen, bool evoluido){
    array<float, QNT_JUNTA> X = {0};
    array<float, QNT_JUNTA> Y = {0};
    array<float, QNT_JUNTA> Z = {0};
    //Looping que cria as distancias entre cada junta
    Eigen::Matrix4d Temp;
    Eigen::Matrix4d H = Eigen::Matrix4d::Identity();
    for (size_t j = 0; j < QNT_JUNTA; j++)
    {
        if(tipo_junta[j] == 'R'){
            Temp << cos(pop[melhorindice][j]+coef_theta[j]), -sin(pop[melhorindice][j]+coef_theta[j])*cos(coef_alfa[j]),  sin(pop[melhorindice][j]+coef_theta[j])*sin(coef_alfa[j]), coef_a[j]*cos(pop[melhorindice][j]+coef_theta[j]),
                    sin(pop[melhorindice][j]+coef_theta[j]),  cos(pop[melhorindice][j]+coef_theta[j])*cos(coef_alfa[j]), -cos(pop[melhorindice][j]+coef_theta[j])*sin(coef_alfa[j]), coef_a[j]*sin(pop[melhorindice][j]+coef_theta[j]),
                    0, sin(coef_alfa[j]), cos(coef_alfa[j]), coef_d[j],
                    0, 0, 0, 1;
        }
        if(tipo_junta[j] == 'P'){
            Temp << cos(coef_theta[j]), -sin(coef_theta[j])*cos(coef_alfa[j]),  sin(coef_theta[j])*sin(coef_alfa[j]), coef_a[j]*cos(coef_theta[j]),
                    sin(coef_theta[j]),  cos(coef_theta[j])*cos(coef_alfa[j]), -cos(coef_theta[j])*sin(coef_alfa[j]), coef_a[j]*sin(coef_theta[j]),
                    0, sin(coef_alfa[j]), cos(coef_alfa[j]), pop[melhorindice][j]+coef_d[j],
                    0, 0, 0, 1;
        }
        H *= Temp;
        X[j] = H(0,3);
        Y[j] = H(1,3);
        Z[j] = H(2,3);
    }
    //Salva os pontos do manipulador
    salvar_Manipulador(X,Y,Z, gen, evoluido);
}