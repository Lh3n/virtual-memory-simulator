#ifndef SIM_VIRTUAL_H
#define SIM_VIRTUAL_H

#include <stdint.h>

typedef enum{
    ALG_LRU,
    ALG_NRU,
    ALG_FIFO,
    ALG_OTIMO
} AlgoritmoSubstituicao;

typedef struct {
    AlgoritmoSubstituicao algoritmo;
    const char *nome_algoritmo;
    const char *arquivo_log;
    unsigned int tam_pagina_kb;
    unsigned int tam_memoria_mb;
    unsigned int shift_bits;
    unsigned int num_quadros;
} ConfigSimulacao;

typedef struct {
    unsigned long total_acessos;
    unsigned long page_faults;
    unsigned long paginas_sujas_escritas;
} ResultadoSimulacao;

int executar_simulacao(const ConfigSimulacao *config, ResultadoSimulacao *resultado);

#endif