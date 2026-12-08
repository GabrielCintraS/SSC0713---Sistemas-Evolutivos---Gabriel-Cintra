#include <cstdlib>
#include <ctime>
#include <iostream>
#include <cmath>
#include <array>

#include "config.h"
#include "ger_arq.h"

using namespace std;

float pop[TAM_POP][QNT_JUNTA];

float avaliar(int i, array<float, QNT_JUNTA> TAM_ELO, float PONTO_X, float PONTO_Y);
array<float, QNT_JUNTA> crossover(int i, int melhor);
array<float, QNT_JUNTA>  mutacao(int i, int mut_variavel);
void manipulador(int melhorindice, array<float, QNT_JUNTA> TAM_ELO, int gen, bool evoluido);

int main()
{   
    float nota_herdada[TAM_POP][TAM_HERANCA] = {0};
    array<float, TAM_POP> nota;
    array<float, QNT_JUNTA> TAM_ELO;

    array<float, N_PONTOS> Px = {10.0,15.0,12.5,10.0};
    array<float, N_PONTOS> Py = {10.0,10.0,15.0,10.0};

    array<float, (N_PONTOS-1)*RESOLUCAO+1> X = {0};
    array<float, (N_PONTOS-1)*RESOLUCAO+1> Y = {0};
    
    // Resolução de pontos
    for (size_t i = 0; i < N_PONTOS - 1; i++)
    {
        float dif_x = (Px[i + 1] - Px[i]) / RESOLUCAO;
        float dif_y = (Py[i + 1] - Py[i]) / RESOLUCAO;

        for (size_t j = 0; j < RESOLUCAO; j++)
        {
            size_t idx = j + (i * RESOLUCAO);
            X[idx] = Px[i] + (j * dif_x);
            Y[idx] = Py[i] + (j * dif_y);
        }
    }

    // Se os vetores X e Y tiverem espaço para o ponto final:
    size_t ultimo = (N_PONTOS - 1) * RESOLUCAO;
    X[ultimo] = Px[N_PONTOS - 1];
    Y[ultimo] = Py[N_PONTOS - 1];
    

    float melhornota = 1000, melhornota_ger = 1000, piornota = 0, piornota_anterior = 0;
    int piorindice = 0, piorindice_anterior = 0, melhorindice = 0, melhorindice_ger = 0;

    int tentativas_de_mut = 0;
    int mut_variavel = 1;

    int gen = 0, geracoes_sem_melhoria = 0;
    float nota_referencia = melhornota;
    bool evoluido = false;

    //Definição de comprimento dos elos
    for (size_t i = 0; i < QNT_JUNTA; i++)
    {
        TAM_ELO[i] = 5;
    }
    

    std::srand(std::time({}));
    
    //Gerar população (0 a 359 graus)
    for(int j = 0; j < TAM_POP;j++){
        for(int k = 0; k < QNT_JUNTA; k++){
            pop[j][k] = (rand() % 359) ;
        }
    }

    for (size_t p = 0; p < (N_PONTOS-1)*RESOLUCAO+1; p++)
    {
        float ponto_x = X[p];
        float ponto_y = Y[p];
    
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
        do{
            //Reinicia as notas da geração
            melhornota_ger = 1000; 
            piornota = 0;
            piornota_anterior = 0;

            //Avaliar a população e encontrar o melhor de todos da geração
            for(size_t i = 0; i < TAM_POP;i++){
                nota_herdada[i][gen % TAM_HERANCA] = avaliar(i, TAM_ELO, ponto_x,ponto_y);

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
                        pop[piorindice][i] = (rand() % 359);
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
            manipulador(melhorindice, TAM_ELO, gen, evoluido);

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
    manipulador(melhorindice,TAM_ELO,gen,evoluido);
    gnuplot(gen,Px,Py);
    
    return 0;  
}

float avaliar(int i, array<float, QNT_JUNTA> TAM_ELO, float PONTO_X, float PONTO_Y){
    float angulo_acumulado = 0;
    float pos_x = 0;
    float pos_y = 0;
    for (size_t j = 0; j < QNT_JUNTA; j++)
    {
        angulo_acumulado += pop[i][j];

        float angulo_rad = angulo_acumulado*(M_PI/180);

        pos_x  += cos(angulo_rad)*TAM_ELO[j];
        pos_y  += sin(angulo_rad)*TAM_ELO[j];
    }
    float dif_x = -0.2 +(rand() % 5 + 1)*0.1 + pos_x - PONTO_X;
    float dif_y = -0.2 +(rand() % 5 + 1)*0.1 + pos_y - PONTO_Y;
    return sqrt(pow(dif_x,2)+pow(dif_y,2));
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
        }
        
        
    }
    
    return mutados;
}

void manipulador(int melhorindice, array<float, QNT_JUNTA> TAM_ELO, int gen, bool evoluido){
    float ang = 0;
    array<float, QNT_JUNTA> X = {0};
    array<float, QNT_JUNTA> Y = {0};
    array<float, QNT_JUNTA> Z = {0};
    //Looping que cria as distancias entre cada junta
    for (size_t i = 0; i < QNT_JUNTA; i++)
    {
        ang += pop[melhorindice][i];

        float ang_rad = ang*(M_PI/180);
        X[i] = cos(ang_rad)*TAM_ELO[i];
        Y[i] = sin(ang_rad)*TAM_ELO[i];
    }
    //Looping para transforma tamanho em distãncia até origem
    for (size_t i = 0; i < QNT_JUNTA; i++)
    {
        if (i != 0)
        {
            X[i] = X[i]+X[i-1];
            Y[i] = Y[i]+Y[i-1];
        }
        
    }
    //Salva os pontos do manipulador
    salvar_Manipulador(X,Y,Z, gen, evoluido);
}