#ifndef ARVORE_H
#define ARVORE_H

#include "models/status.h"
#include "models/arquivoProduto.h"
#include "models/indice.h"

RESULTADO criarIndiceArvoreB(ESTRUTURA_PRODUTO *buffer, NODO_ARVORE_B **raizSaida);
RESULTADO inserirChaveArvoreB(NODO_ARVORE_B **raiz, CHAVE_ARVORE chave);
RETORNO_ARVORE consultarIndiceArvoreB(NODO_ARVORE_B *raiz, int product_id);
RESULTADO limparIndiceArvoreB(NODO_ARVORE_B **raiz);

#endif
