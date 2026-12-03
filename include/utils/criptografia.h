#ifndef CRIPTOGRAFIA_H
#define CRIPTOGRAFIA_H

#include "models/arquivoCompra.h"
#include "models/arquivoProduto.h"

/**
 * @brief           Faz a criptografia do texto passado.
 * 
 * @param texto     Ponteiro para o texto que será criptografado.
 * 
 * @return void     Retorna nada.
 */
void cifrarTexto(char *texto);

/**
 * @brief           Faz a descriptografia do texto passado.
 * 
 * @param texto     Ponteiro para o texto que será descriptografado.
 * 
 * @return void     Retorna nada.
 */
void decifrarTexto(char *texto);

/**
 * @brief           Faz a criptografia do texto passado.
 * 
 * @param texto     Ponteiro para o registro de compra que será criptografado.
 * 
 * @return void     Retorna nada.
 */
void cifrarRegistro(ESTRUTURA_COMPRA *registro);

/**
 * @brief           Faz a descriptografia do texto passado.
 * 
 * @param texto     Ponteiro para o registro de compra que será descriptografado.
 * 
 * @return void     Retorna nada.
 */
void decifrarRegistro(ESTRUTURA_COMPRA *registro);

/**
 * @brief           Faz a criptografia do texto passado.
 * 
 * @param texto     Ponteiro para o registro de produto que será criptografado.
 * 
 * @return void     Retorna nada.
 */
void cifrarRegistro(ESTRUTURA_PRODUTO *registro);

/**
 * @brief           Faz a descriptografia do texto passado.
 * 
 * @param texto     Ponteiro para o registro de produto que será descriptografado.
 * 
 * @return void     Retorna nada.
 */
void decifrarRegistro(ESTRUTURA_PRODUTO *registro);

#endif