#ifndef STATUS_H
#define STATUS_H

/* Estrutura que padroniza os retornos de erro e sucesso no sistema. */
typedef struct resultado{
    int sucesso;          // 1 para sucesso, 0 para erro
    const char *mensagem; // Ponteiro para o texto
} RESULTADO;

typedef struct retornoHash{
    int posFisico;
    int arquivo;
} RETORNO_HASH;

typedef struct retorno_arvore {
    int posFisico;
    int arquivo;
} RETORNO_ARVORE;

#endif
