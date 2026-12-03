#ifndef STATUS_H
#define STATUS_H

/* Estrutura que padroniza os retornos de erro e sucesso no sistema. */
typedef struct resultado{
    int sucesso;          // 1 para sucesso, 0 para erro
    const char *mensagem; // Ponteiro para o texto
} RESULTADO;

/* Estrutura que padroniza os retornos da pesquisa do indice hash. */
typedef struct retornoHash{
    int posFisico;  // posição física do registro no arquivo
    int arquivo;    // arquivo que se encontra o registro
} RETORNO_HASH;

/* Estrutura que padroniza os retornos da pesquisa na arvore B. */
typedef struct retorno_arvore {
    int posFisico;  // posição física do registro no arquivo
    int arquivo;    // arquivo que se encontra o registro
} RETORNO_ARVORE;

#endif
