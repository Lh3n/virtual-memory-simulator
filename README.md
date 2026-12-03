## Simulador de Gerenciamento de Memória Virtual

Simulador desenvolvido em linguagem C para reproduzir o funcionamento do gerenciamento de memória virtual por paginação, permitindo experimentar diferentes algoritmos de substituição de páginas e analisar seus impactos no desempenho do sistema.

## Sobre o projeto

O projeto implementa um simulador de gerenciamento de memória virtual de 32 bits, utilizando paginação para representar o funcionamento de um subsistema de memória.

A partir de arquivos de log contendo referências à memória, o simulador processa sequências de acessos e contabiliza eventos como faltas de página (Page Faults) e escritas de páginas modificadas.

O objetivo é proporcionar um ambiente experimental para compreender como diferentes configurações de memória e políticas de substituição influenciam o comportamento do gerenciamento de memória.

## Funcionalidades

Simulação de memória virtual de 32 bits.

Gerenciamento de memória por paginação.

Implementação de quatro algoritmos de substituição:

    1. FIFO (First-In, First-Out);
    2. LRU (Least Recently Used);
    3. NRU (Not Recently Used);
    4. Ótimo (Optimal).

Configuração do tamanho das páginas (4 KB ou 8 KB).

Configuração da memória física (2 MB ou 4 MB).

Controle dos bits de referência (R) e modificação (M).

Leitura e processamento de arquivos de log.

Contabilização de faltas de página e escritas de páginas modificadas.

## Tecnologias utilizadas

Linguagem: C (padrão C11).

Compilador: GCC.

Automação de compilação: Makefile.

## Compilação

Compile utilizando o Makefile: $ make

Execução: $ ./sim-virtual <algoritmo> <arquivo.log> <tam_pagina_kb> <tam_memoria_mb>

## Resultados da simulação

Durante a execução, o programa apresenta informações sobre a configuração utilizada e as métricas obtidas.

As principais métricas são:

    1. Faltas de página (Page Faults): quantidade de acessos que exigiram o carregamento de uma página ausente na memória física.
    2. Páginas sujas escritas: quantidade de páginas modificadas que precisaram ser escritas antes de serem substituídas.

Essas métricas permitem analisar e comparar o comportamento dos algoritmos sob diferentes condições de execução.

## Objetivo educacional

O projeto foi desenvolvido como parte de um trabalho acadêmico na disciplina INF1316-Sistemas Operacionais da PUC-Rio, com o propósito de aplicar conceitos relacionados ao gerenciamento de memória virtual. Além de sua finalidade acadêmica, o simulador pode ser utilizado como ferramenta de apoio ao estudo de paginação, políticas de substituição de páginas e análise experimental de desempenho.

## Possíveis melhorias

    - Implementação de novos algoritmos de substituição.
    - Visualização da evolução dos quadros físicos durante a execução.
    - Comparação automatizada entre diferentes políticas.
    - Geração de gráficos para análise dos resultados.
    - Interface gráfica para acompanhamento das simulações.

## Licença

A licença do projeto ainda não foi definida.