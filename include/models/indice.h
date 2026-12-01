#ifndef INDICE_H
#define INDICE_H

#include "models/arquivoCompra.h"
#include "models/arquivoProduto.h"

/* Estrutura existente dentro do arquivo do indice. */
typedef struct indice_produto{
    int primeiro_numeracao;
    int primeiro_produto_id;
    int ultimo_numeracao;
    int ultimo_produto_id;
}INDICE_PRODUTO;

/* Estrutura existente dentro do arquivo do indice. */
typedef struct indice_compra{
    int primeiro_numeracao;
    int primeiro_produto_id;
    int ultimo_numeracao;
    int ultimo_produto_id;
}INDICE_COMPRA;

/* Estrutura existente dentro do indice hash. */
typedef struct indice_hash{
    int numeracao;
    int posFisico;
    int arquivo;
    indice_hash *elo;         
}INDICE_HASH;

typedef struct chave_arvore {
    int product_id;  /* Chave de ordenacao do arquivo de produtos */
    int posFisico;   /* RRN no arquivo (0, 1, 2...) */
    int arquivo;     /* 1 = principal (ARQUIVO_PRODUTO), 2 = temporario (ARQUIVO_TEMP_PRODUTO) */
} CHAVE_ARVORE;

typedef struct nodo_arvore_b {
    int qtdChaves;
    int ehFolha;
    CHAVE_ARVORE chaves[MAX_CHAVES_ARVORE_B];
    struct nodo_arvore_b *filhos[MAX_FILHOS_ARVORE_B];
} NODO_ARVORE_B;

#endif