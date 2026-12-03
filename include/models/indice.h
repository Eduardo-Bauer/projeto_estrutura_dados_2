#ifndef INDICE_H
#define INDICE_H

#include "utils/constantes.h"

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

/* Estrutura existente dentro do nada chave de cada nodo da arvore B. */
typedef struct chave_arvore {
    int product_id;  
    int posFisico;   
    int arquivo;     
} CHAVE_ARVORE;

/* Estrutura existente dentro do cada nodo da arvore B. */
typedef struct nodo_arvore_b {
    int qtdChaves;
    int ehFolha;
    CHAVE_ARVORE chaves[MAX_CHAVES_ARVORE_B];
    struct nodo_arvore_b *filhos[MAX_FILHOS_ARVORE_B];
} NODO_ARVORE_B;

#endif