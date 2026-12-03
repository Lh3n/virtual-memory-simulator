#ifndef LOG_READER_H
#define LOG_READER_H

#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint32_t endereco;
    char operacao;
} AcessoMemoria;

typedef struct {
    AcessoMemoria *dados;
    size_t quantidade;
    size_t capacidade;
} ListaAcessos;

int carregar_log(const char *caminho_arquivo, ListaAcessos *lista);
void liberar_lista_acessos(ListaAcessos *lista);

#endif