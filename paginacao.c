#include <stdio.h>
#include <stdlib.h>
#include "paginacao.h"

int inicializar_memoria(EstadoMemoria *mem, unsigned int num_quadros, unsigned int shift_bits) {
    if (!mem || num_quadros == 0 || shift_bits >= 32) {
        return 0;
    }

    mem->num_quadros = num_quadros;
    mem->shift_bits = shift_bits;
    mem->tempo_atual = 0;
    mem->num_paginas_virtuais = (size_t)1u << (32 - shift_bits);

    mem->quadros = calloc(num_quadros, sizeof(QuadroFisico));
    if (!mem->quadros) {
        perror("Erro ao alocar quadros fisicos");
        return 0;
    }

    mem->tabela_paginas = calloc(mem->num_paginas_virtuais, sizeof(EntradaTabelaPaginas));
    if (!mem->tabela_paginas) {
        perror("Erro ao alocar tabela de paginas");
        free(mem->quadros);
        mem->quadros = NULL;
        return 0;
    }

    return 1;
}

void destruir_memoria(EstadoMemoria *mem) {
    if (!mem) {
        return;
    }
    free(mem->quadros);
    free(mem->tabela_paginas);
    mem->quadros = NULL;
    mem->tabela_paginas = NULL;
    mem->num_quadros = 0;
    mem->num_paginas_virtuais = 0;
    mem->tempo_atual = 0;
}