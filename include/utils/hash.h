#ifndef HASH_H
#define HASH_H

#include "models/arquivoCompra.h"
#include "models/status.h"
#include "models/indice.h"

RESULTADO criarIndiceHash(ESTRUTURA_COMPRA *buffer, INDICE_HASH **indiceHash);

RETORNO_HASH consultarIndiceHash(INDICE_HASH **tabelaHash, int numeracao);

RESULTADO limparIndiceHash(INDICE_HASH **tabelaHash);

#endif