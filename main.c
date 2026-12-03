#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sim_virtual.h"

static int parse_algoritmo(const char *arg, AlgoritmoSubstituicao *alg, const char **nome_formatado){
    if (strcmp(arg, "lru") == 0 || strcmp(arg, "LRU") == 0) {
        *alg = ALG_LRU;
        *nome_formatado = "LRU";
        return 1;
    }
    if (strcmp(arg, "nru") == 0 || strcmp(arg, "NRU") == 0) {
        *alg = ALG_NRU;
        *nome_formatado = "NRU";
        return 1;
    }
    if (strcmp(arg, "fifo") == 0 || strcmp(arg, "FIFO") == 0) {
        *alg = ALG_FIFO;
        *nome_formatado = "FIFO";
        return 1;
    }
    if (strcmp(arg, "otimo") == 0 || strcmp(arg, "OTIMO") == 0) {
        *alg = ALG_OTIMO;
        *nome_formatado = "Otimo";
        return 1;
    }
    return 0;
}

static unsigned int calcular_shift_bits(unsigned int tam_pagina_kb){
    unsigned int bytes = tam_pagina_kb * 1024;
    unsigned int s = 0;
    while (bytes > 1){
        bytes >>=1;
        s++;
    }
    return s;    
}

int main(int argc, char **argv){
    if (argc != 5) {
        fprintf(stderr, "Uso: %s <algoritmo> <arquivo.log> <tam_pagina_kb> <tam_memoria_mb>\n", argv[0]);
        return EXIT_FAILURE;
    }

    ConfigSimulacao config;
    if (!parse_algoritmo(argv[1], &config.algoritmo, &config.nome_algoritmo)){
        fprintf(stderr, "Erro: algoritmo invalido '%s'. Use: lru, nru, fifo ou otimo.\n", argv[1]);
        return EXIT_FAILURE;
    }

    config.arquivo_log = argv[2];

    //PAGINA
    char *endptr = NULL;
    long pag_kb = strtol(argv[3], &endptr, 10);
    if (*endptr != '\0' || (pag_kb != 4 && pag_kb != 8)){
        fprintf(stderr, "Erro: tamanho de pagina invalido '%s'. Valores suportados: 4 ou 8 (KB).\n", argv[3]);
        return EXIT_FAILURE;
    }
    config.tam_pagina_kb = (unsigned int)pag_kb;

    //MEMORIA
    long mem_mb = strtol(argv[4], &endptr, 10);
    if (*endptr != '\0' || (mem_mb != 2 && mem_mb != 4)) {
        fprintf(stderr, "Erro: tamanho de memoria invalido '%s'. Valores suportados: 2 ou 4 (MB).\n", argv[4]);
        return EXIT_FAILURE;
    }
    config.tam_memoria_mb = (unsigned int)mem_mb;

    //BIT SHIFT
    config.shift_bits = calcular_shift_bits(config.tam_pagina_kb);
    config.num_quadros = (config.tam_memoria_mb * 1024) / config.tam_pagina_kb;
    // (mem_mb * 1024 KB) / pag_kb

    printf("Executando o simulador...\n");
    printf("Arquivo de entrada: %s\n", config.arquivo_log);
    printf("Tamanho da memoria fisica: %u MB\n", config.tam_memoria_mb);
    printf("Tamanho das paginas: %u KB\n", config.tam_pagina_kb);
    printf("Algoritmo de substituicao: %s\n", config.nome_algoritmo);

    ResultadoSimulacao resultado = {0, 0, 0};
    if (!executar_simulacao(&config, &resultado)) {
        fprintf(stderr, "Erro durante a execucao da simulacao.\n");
        return EXIT_FAILURE;
    }

    printf("Numero de Faltas de Paginas: %lu\n", resultado.page_faults);
    printf("Numero de Paginas Escritas: %lu\n", resultado.paginas_sujas_escritas);

    return EXIT_SUCCESS;
}