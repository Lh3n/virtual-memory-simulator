#include <stdio.h>
#include <stdlib.h>
#include "log_reader.h"

int carregar_log(const char *caminho_arquivo, ListaAcessos *lista){
    if (!caminho_arquivo || !lista) {
        return 0;
    }

    FILE *fp = fopen(caminho_arquivo, "r");
    if (!fp) {
        perror("Erro ao abrir arquivo de log");
        return 0;
    }

    lista->capacidade = 1024;
    lista->quantidade = 0;
    lista->dados = malloc(lista->capacidade * sizeof(AcessoMemoria));
    if (!lista->dados) {
        perror("Erro de alocacao de memoria para o log");
        fclose(fp);
        return 0;
    }

    unsigned int addr = 0;
    char rw = 0;

    while (1) {
        int lidos = fscanf(fp, "%x %c", &addr, &rw);
        if (lidos == EOF) {
            break;
        }
        if (lidos != 2) {
            // Tenta descartar o resto da linha caso haja alguma linha malformada
            int ch;
            while ((ch = fgetc(fp)) != EOF && ch != '\n') {
            }
            continue;
        }

        if (rw == 'r') rw = 'R';
        if (rw == 'w') rw = 'W';
        if (rw != 'R' && rw != 'W') {
            continue;
        }

        if (lista->quantidade == lista->capacidade) {
            size_t nova_cap = lista->capacidade * 2;
            AcessoMemoria *novo_ptr = realloc(lista->dados, nova_cap * sizeof(AcessoMemoria));
            if (!novo_ptr) {
                perror("Erro ao realocar vetor de acessos");
                free(lista->dados);
                lista->dados = NULL;
                lista->quantidade = 0;
                lista->capacidade = 0;
                fclose(fp);
                return 0;
            }
            lista->dados = novo_ptr;
            lista->capacidade = nova_cap;
        }

        lista->dados[lista->quantidade].endereco = (uint32_t)addr;
        lista->dados[lista->quantidade].operacao = rw;
        lista->quantidade++;
    }

    fclose(fp);
    return 1;
}

void liberar_lista_acessos(ListaAcessos *lista) {
    if (!lista) {
        return;
    }
    free(lista->dados);
    lista->dados = NULL;
    lista->quantidade = 0;
    lista->capacidade = 0;
}