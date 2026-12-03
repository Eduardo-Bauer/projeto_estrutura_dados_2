#ifndef HASH_H
#define HASH_H

#include "models/arquivoCompra.h"
#include "models/status.h"
#include "models/indice.h"

/**
 * @brief               Cria o indice hash.
 * 
 * Se não tiver espaço na memória ou sem registro para o indice retorna {0, "..."}.
 * 
 * @param buffer        Ponteiro para o array de registros de compra.
 * @param indiceHash    Ponteiro do ponteiro que será retornado o indice hash.
 * 
 * @return RESULTADO    Retorna {1, ...} se sucesso, {0, ...} se falhou.
 */
RESULTADO criarIndiceHash(ESTRUTURA_COMPRA *buffer, INDICE_HASH **indiceHash);

/**
 * @brief                   Realiza consulta da numeração da compra na tabela hash.
 * 
 * Retorna {-1, -1} se a compra não estiver na tabela hash.
 * 
 * @param tabelaHash        Ponteiro do ponteiro para a tabela hash.
 * @param numeracao         Numeracao da compra que será procurada.
 * 
 * @return RETORNO_HASH     Retorna {endereço físico, arquivo} se sucesso, {-1, -1} se falhou.
 */
RETORNO_HASH consultarIndiceHash(INDICE_HASH **tabelaHash, int numeracao);

/**
 * @brief               Realiza a limpeza de toda memória usada pela tabela hash.
 * 
 * Se já estiver limpo retorna {0, "..."}.
 * 
 * @param tabelaHash    Ponteiro do ponteiro para a tabela hash.
 * 
 * @return RESULTADO    Retorna {1, ...} se sucesso, {0, ...} se falhou.
 */
RESULTADO limparIndiceHash(INDICE_HASH **tabelaHash);

#endif