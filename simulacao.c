#include <stdio.h>
#include <stdlib.h>
#include "algoritmos.h"
#include "log_reader.h"
#include "paginacao.h"

static int buscar_quadro_livre(const EstadoMemoria *mem, unsigned int *quadro_livre) {
    for (unsigned int i = 0; i < mem->num_quadros; i++) {
        if (!mem->quadros[i].ocupado) {
            *quadro_livre = i;
            return 1;
        }
    }
    return 0;
}

int executar_simulacao(const ConfigSimulacao *config, ResultadoSimulacao *resultado) {
    if (!config || !resultado) {
        return 0;
    }

    ListaAcessos acessos;
    if (!carregar_log(config->arquivo_log, &acessos)) {
        return 0;
    }

    EstadoMemoria mem;
    if (!inicializar_memoria(&mem, config->num_quadros, config->shift_bits)) {
        liberar_lista_acessos(&acessos);
        return 0;
    }

    resultado->total_acessos = (unsigned long)acessos.quantidade;
    resultado->page_faults = 0;
    resultado->paginas_sujas_escritas = 0;

    size_t *proximo_uso = NULL;
    if (config->algoritmo == ALG_OTIMO && acessos.quantidade > 0) {
        proximo_uso = malloc(acessos.quantidade * sizeof(size_t));
        size_t *ultima_aparicao = malloc(mem.num_paginas_virtuais * sizeof(size_t));
        if (!proximo_uso || !ultima_aparicao) {
            perror("Erro ao alocar tabelas auxiliares para o Otimo");
            free(proximo_uso);
            free(ultima_aparicao);
            destruir_memoria(&mem);
            liberar_lista_acessos(&acessos);
            return 0;
        }

        for (size_t p = 0; p < mem.num_paginas_virtuais; p++) {
            ultima_aparicao[p] = acessos.quantidade; // Representa "infinito" (nunca mais usada)
        }

        for (size_t idx = acessos.quantidade; idx > 0; idx--) {
            size_t pos = idx - 1;
            uint32_t pag = obter_indice_pagina(acessos.dados[pos].endereco, mem.shift_bits);
            proximo_uso[pos] = ultima_aparicao[pag];
            ultima_aparicao[pag] = pos;
        }

        free(ultima_aparicao);
    }

    for (size_t i = 0; i < acessos.quantidade; i++) {
        mem.tempo_atual++;

        // Reset periodico do bit R para o NRU (a cada 1000 acessos)
        if (config->algoritmo == ALG_NRU && (mem.tempo_atual % 1000 == 0)) {
            for (unsigned int q = 0; q < mem.num_quadros; q++) {
                mem.quadros[q].r = 0;
            }
        }

        AcessoMemoria acesso = acessos.dados[i];
        uint32_t pagina = obter_indice_pagina(acesso.endereco, mem.shift_bits);
        EntradaTabelaPaginas *entrada = &mem.tabela_paginas[pagina];

        if (entrada->presente) {
            // Page Hit
            unsigned int q = entrada->quadro;
            mem.quadros[q].r = 1;
            mem.quadros[q].ultimo_acesso = mem.tempo_atual;
            if (acesso.operacao == 'W') {
                mem.quadros[q].m = 1;
            }
            if (proximo_uso) {
                mem.quadros[q].proximo_acesso = proximo_uso[i];
            }
        } else {
            // Page Fault
            resultado->page_faults++;

            unsigned int quadro_alvo = 0;
            mem.quadros[quadro_alvo].proximo_acesso = proximo_uso ? proximo_uso[i] : 0;
            if (!buscar_quadro_livre(&mem, &quadro_alvo)) {
                quadro_alvo = escolher_quadro_vitima(config->algoritmo, &mem, &acessos, i);

                if (mem.quadros[quadro_alvo].m) {
                    resultado->paginas_sujas_escritas++;
                }

                uint32_t pagina_antiga = mem.quadros[quadro_alvo].pagina_virtual;
                mem.tabela_paginas[pagina_antiga].presente = 0;
            }

            mem.quadros[quadro_alvo].ocupado = 1;
            mem.quadros[quadro_alvo].pagina_virtual = pagina;
            mem.quadros[quadro_alvo].r = 1;
            mem.quadros[quadro_alvo].m = (acesso.operacao == 'W') ? 1 : 0;
            mem.quadros[quadro_alvo].ultimo_acesso = mem.tempo_atual;
            mem.quadros[quadro_alvo].instante_carga = mem.tempo_atual;

            entrada->presente = 1;
            entrada->quadro = quadro_alvo;
        }
    }

    free(proximo_uso);
    destruir_memoria(&mem);
    liberar_lista_acessos(&acessos);
    return 1;
}