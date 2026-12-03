#ifndef ARVORE_H
#define ARVORE_H

#include "models/status.h"
#include "models/arquivoProduto.h"
#include "models/indice.h"

/**
 * @brief               Cria a arvore B apartir dos registros no buffer.
 * 
 * Se não tiver registros ou se não conseguir registrar a chave na arbore retorna {0, "..."}.
 * 
 * @param buffer        Ponteiro para o array de produtos (dados lidos dos arquivos de produtos).
 * @param raizSaida     Ponteiro do ponteiro que será retornado a arvore criada.
 * 
 * @return RESULTADO    Retorna {1, "..."} se sucesso, {0, "..."} se falhou.
 */
RESULTADO criarIndiceArvoreB(ESTRUTURA_PRODUTO *buffer, NODO_ARVORE_B **raizSaida);

/**
 * @brief               Faz a inserção das chaves dentro da arvore, balanceando ela no processo.
 * 
 * Se não tiver espaço para buffers na memória retorna {0, "..."}.
 * 
 * @param raiz          Ponteiro para a arvore B.
 * @param chave         Chave que será inserida na arvore B.
 * 
 * @return RESULTADO    Retorna {1, "..."} se sucesso, {0, "..."} se falhou.
 */
RESULTADO inserirChaveArvoreB(NODO_ARVORE_B **raiz, CHAVE_ARVORE chave);

/**
 * @brief                   Faz a busca do produto dentro da arvore B.
 * 
 * Se não tiver espaço para buffers na memória retorna {0, "..."}.
 * 
 * @param raiz              Ponteiro para a arvore B.
 * @param product_id        Codigo do produto para achar na arvore.
 * 
 * @return RETORNO_ARVORE   Retorna {endereço, arquivo} se sucesso, {-1, -1} se falhou.
 */
RETORNO_ARVORE consultarIndiceArvoreB(NODO_ARVORE_B *raiz, int product_id);

/**
 * @brief               Faz a limpeza da arvore B.
 * 
 * Se a arvore já estiver limpa retorna {0, "..."}.
 * 
 * @param raiz          Ponteiro do ponteiro da arvore B.
 * 
 * @return RESULTADO    Retorna {1, "..."} se sucesso, {0, "..."} se falhou.
 */
RESULTADO limparIndiceArvoreB(NODO_ARVORE_B **raiz);

#endif
