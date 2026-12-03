#include "algoritmos.h"

static unsigned int selecionar_vitima_fifo(const EstadoMemoria *mem) {
    unsigned int vitima = 0;
    unsigned long menor_carga = mem->quadros[0].instante_carga;

    for (unsigned int i = 1; i < mem->num_quadros; i++) {
        if (mem->quadros[i].instante_carga < menor_carga) {
            menor_carga = mem->quadros[i].instante_carga;
            vitima = i;
        }
    }
    return vitima;
}

static unsigned int selecionar_vitima_lru(const EstadoMemoria *mem) {
    unsigned int vitima = 0;
    unsigned long menor_acesso = mem->quadros[0].ultimo_acesso;

    for (unsigned int i = 1; i < mem->num_quadros; i++) {
        if (mem->quadros[i].ultimo_acesso < menor_acesso) {
            menor_acesso = mem->quadros[i].ultimo_acesso;
            vitima = i;
        }
    }
    return vitima;
}

static unsigned int selecionar_vitima_nru(const EstadoMemoria *mem) {
    unsigned int vitima = 0;
    int menor_classe = 4; // Classes validas vao de 0 a 3

    for (unsigned int i = 0; i < mem->num_quadros; i++) {
        int classe = (mem->quadros[i].r ? 2 : 0) + (mem->quadros[i].m ? 1 : 0);
        if (classe < menor_classe) {
            menor_classe = classe;
            vitima = i;
            if (menor_classe == 0) {
                break; // Ja achou a melhor classe possivel
            }
        }
    }
    return vitima;
}

static unsigned int selecionar_vitima_otimo(const EstadoMemoria *mem) {
    unsigned int vitima = 0;
    size_t mais_distante = mem->quadros[0].proximo_acesso;

    for (unsigned int i = 1; i < mem->num_quadros; i++) {
        if (mem->quadros[i].proximo_acesso > mais_distante) {
            mais_distante = mem->quadros[i].proximo_acesso;
            vitima = i;
        }
    }
    return vitima;
}

unsigned int escolher_quadro_vitima(
    AlgoritmoSubstituicao algoritmo,
    const EstadoMemoria *mem,
    const ListaAcessos *acessos,
    size_t indice_acesso_atual
) {
    (void)acessos;
    (void)indice_acesso_atual;

    switch (algoritmo) {
        case ALG_FIFO:
            return selecionar_vitima_fifo(mem);
        case ALG_LRU:
            return selecionar_vitima_lru(mem);
        case ALG_NRU:
            return selecionar_vitima_nru(mem);
        case ALG_OTIMO:
            return selecionar_vitima_otimo(mem);
        default:
            return selecionar_vitima_fifo(mem);
    }
}