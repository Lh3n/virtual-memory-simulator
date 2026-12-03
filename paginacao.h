#ifndef PAGINACAO_H
#define PAGINACAO_H

#include <stddef.h>
#include <stdint.h>
#include "sim_virtual.h"

typedef struct {
    int ocupado;
    uint32_t pagina_virtual;
    int r;
    int m;
    unsigned long ultimo_acesso;
    unsigned long instante_carga;
    size_t proximo_acesso; // Usado pelo algoritmo Otimo
} QuadroFisico;

typedef struct {
    int presente;
    unsigned int quadro;
} EntradaTabelaPaginas;

typedef struct {
    QuadroFisico *quadros;
    unsigned int num_quadros;

    EntradaTabelaPaginas *tabela_paginas;
    size_t num_paginas_virtuais;

    unsigned int shift_bits;
    unsigned long tempo_atual;
} EstadoMemoria;

int inicializar_memoria(EstadoMemoria *mem, unsigned int num_quadros, unsigned int shift_bits);
void destruir_memoria(EstadoMemoria *mem);

static inline uint32_t obter_indice_pagina(uint32_t endereco, unsigned int shift_bits) {
    return endereco >> shift_bits;
}

#endif