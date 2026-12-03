#ifndef CRIPTOGRAFIA_H
#define CRIPTOGRAFIA_H

#include "models/arquivoCompra.h"
#include "models/arquivoProduto.h"


void cifrarTexto(char *texto);


void decifrarTexto(char *texto);


void cifrarRegistro(ESTRUTURA_COMPRA *registro);


void decifrarRegistro(ESTRUTURA_COMPRA *registro);


void cifrarRegistro(ESTRUTURA_PRODUTO *registro);


void decifrarRegistro(ESTRUTURA_PRODUTO *registro);

#endif