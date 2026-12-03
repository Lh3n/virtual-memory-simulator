#ifndef ALGORITMOS_H
#define ALGORITMOS_H

#include <stddef.h>
#include "log_reader.h"
#include "paginacao.h"
#include "sim_virtual.h"

unsigned int escolher_quadro_vitima(
    AlgoritmoSubstituicao algoritmo,
    const EstadoMemoria *mem,
    const ListaAcessos *acessos,
    size_t indice_acesso_atual
);

#endif