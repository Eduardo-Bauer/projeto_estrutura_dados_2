#include <stdio.h>
#include <stdlib.h>
#include "utils/arvore.h"
#include "models/indice.h"
#include "models/status.h"
#include "models/arquivoProduto.h"
#include "utils/constantes.h"
#include "io/leitor.h"

static NODO_ARVORE_B *criarNodoArvoreB(int ehFolha) {
    NODO_ARVORE_B *novoNodo = (NODO_ARVORE_B*)calloc(1, sizeof(NODO_ARVORE_B));
    if (novoNodo != NULL) {
        novoNodo->ehFolha = ehFolha;
        novoNodo->qtdChaves = 0;
    }
    return novoNodo;
}

static int dividirFilho(NODO_ARVORE_B *pai, int indiceFilho) {
    NODO_ARVORE_B *filhoCheio = pai->filhos[indiceFilho];
    NODO_ARVORE_B *novoFilho = criarNodoArvoreB(filhoCheio->ehFolha);
    if (novoFilho == NULL) {
        return 0;
    }

    int t = GRAU_MINIMO_ARVORE_B;
    novoFilho->qtdChaves = t - 1;

    /* 1. Copia a metade superior das chaves para o novo irmao a direita */
    for (int j = 0; j < t - 1; j++) {
        novoFilho->chaves[j] = filhoCheio->chaves[j + t];
    }

    /* 2. Se nao for folha, copia tambem os ponteiros dos filhos correspondentes */
    if (!filhoCheio->ehFolha) {
        for (int j = 0; j < t; j++) {
            novoFilho->filhos[j] = filhoCheio->filhos[j + t];
        }
    }

    filhoCheio->qtdChaves = t - 1;

    /* 3. Abre espaco no pai para o ponteiro do novo filho */
    for (int j = pai->qtdChaves; j >= indiceFilho + 1; j--) {
        pai->filhos[j + 1] = pai->filhos[j];
    }
    pai->filhos[indiceFilho + 1] = novoFilho;

    /* 4. Abre espaco no pai e promove a chave mediana (indice t - 1) */
    for (int j = pai->qtdChaves - 1; j >= indiceFilho; j--) {
        pai->chaves[j + 1] = pai->chaves[j];
    }
    pai->chaves[indiceFilho] = filhoCheio->chaves[t - 1];
    pai->qtdChaves++;

    return 1;
}

static int inserirNaoCheio(NODO_ARVORE_B *nodo, CHAVE_ARVORE chave) {
    int i = nodo->qtdChaves - 1;

    if (nodo->ehFolha) {
        /* Desloca chaves maiores para a direita e insere na posicao ordenada */
        while (i >= 0 && chave.product_id < nodo->chaves[i].product_id) {
            nodo->chaves[i + 1] = nodo->chaves[i];
            i--;
        }

        nodo->chaves[i + 1] = chave;
        nodo->qtdChaves++;
        return 1;
    }

    /* Localiza o filho onde a nova chave deve descer */
    while (i >= 0 && chave.product_id < nodo->chaves[i].product_id) {
        i--;
    }
    i++;

    /* Se o filho de destino estiver cheio, divide antes de descer */
    if (nodo->filhos[i]->qtdChaves == MAX_CHAVES_ARVORE_B) {
        if (!dividirFilho(nodo, i)) {
            return 0;
        }

        if (chave.product_id > nodo->chaves[i].product_id) {
            i++;
        }
    }

    return inserirNaoCheio(nodo->filhos[i], chave);
}

RESULTADO inserirChaveArvoreB(NODO_ARVORE_B **raiz, CHAVE_ARVORE chave) {
    /* 1. Verifica se a chave é o primeiro registro na arvore , se sim cria o primeiro nodo */
    if (*raiz == NULL) {
        *raiz = criarNodoArvoreB(1);
        if (*raiz == NULL) {
            return {0, "Erro: Memoria insuficiente para a raiz da arvore B."};
        }

        (*raiz)->chaves[0] = chave;
        (*raiz)->qtdChaves = 1;
        return {1, "Chave inserida na arvore B com sucesso."};
    }

    /* 2. Verifica se o nodo está cheio de chaves, se sim a arvore cresce em altura (split)*/
    if ((*raiz)->qtdChaves == MAX_CHAVES_ARVORE_B) {
        /* Novo novo nodo na maior altura da arvore (raiz) */
        NODO_ARVORE_B *novaRaiz = criarNodoArvoreB(0);
        if (novaRaiz == NULL) {
            return {0, "Erro: Memoria insuficiente para expandir a arvore B."};
        }

        novaRaiz->filhos[0] = *raiz;
        if (!dividirFilho(novaRaiz, 0)) {
            free(novaRaiz);
            return {0, "Erro: Memoria insuficiente ao dividir a raiz da arvore B."};
        }

        int i = (chave.product_id > novaRaiz->chaves[0].product_id) ? 1 : 0;
        *raiz = novaRaiz;

        /* 3. Insere mais uma chave no nodo */
        if (!inserirNaoCheio(novaRaiz->filhos[i], chave)) {
            return {0, "Erro: Memoria insuficiente ao inserir na arvore B."};
        }

        return {1, "Chave inserida na arvore B com sucesso."};
    }

    /* 3. Insere mais uma chave no nodo */
    if (!inserirNaoCheio(*raiz, chave)) {
        return {0, "Erro: Memoria insuficiente ao inserir na arvore B."};
    }

    return {1, "Chave inserida na arvore B com sucesso."};
}

RESULTADO criarIndiceArvoreB(ESTRUTURA_PRODUTO *buffer, NODO_ARVORE_B **raizSaida) {
    /* 1. verifica se tem algum registro para criar a arvore */
    if (buffer == NULL) {
        return {0, "Erro: Sem registros para criar indice em arvore B."};
    }

    /* quantidade de registros no arquivo principal de produtos */
    int quantArquivoPrincipal = calcularQuantidadeRegistros<ESTRUTURA_PRODUTO>(ARQUIVO_PRODUTO, NULL);

    /* quantidade de registro no arquivo principal + temporario dos produtos */
    int quantTotal = calcularQuantidadeRegistros<ESTRUTURA_PRODUTO>(ARQUIVO_PRODUTO, ARQUIVO_TEMP_PRODUTO);

    /* ponteiro que irá armazenar a arvore criada */
    NODO_ARVORE_B *raiz = NULL;

    /* 2. percorre todos os registros de produtos e cria as chaves da arvore */
    for (int i = 0; i < quantTotal && buffer[i].product_id != 0; i++) {
        /* chave da arvore */
        CHAVE_ARVORE item;
        item.product_id = buffer[i].product_id;

        if (buffer[i].numeracao >= quantArquivoPrincipal) {
            item.arquivo = 2; // arquivo temporario
            item.posFisico = buffer[i].numeracao - quantArquivoPrincipal;
        } else {
            item.arquivo = 1; // arquivo principal
            item.posFisico = buffer[i].numeracao;
        }

        /* 2.1. realiza a inserção da chave na arvore */
        RESULTADO res = inserirChaveArvoreB(&raiz, item);
        if (res.sucesso == 0) {
            limparIndiceArvoreB(&raiz);
            return res;
        }
    }

    *raizSaida = raiz;
    return {1, "Sucesso ao criar indice em arvore B."};
}

RETORNO_ARVORE consultarIndiceArvoreB(NODO_ARVORE_B *raiz, int product_id) {
    /* ponteiro temporario para percorrer a arvore */
    NODO_ARVORE_B *atual = raiz;

    /* 1. Percorre a arvore da raiz */
    while (atual != NULL) {
        int esq = 0;
        int dir = atual->qtdChaves - 1;
        int pos = atual->qtdChaves;

        /* 2. Pesquisa binaria dentro do nodo atual */
        while (esq <= dir) {
            int meio = esq + (dir - esq) / 2;

            if (atual->chaves[meio].product_id == product_id) {
                return {atual->chaves[meio].posFisico, atual->chaves[meio].arquivo};
            } else if (product_id < atual->chaves[meio].product_id) {
                pos = meio;
                dir = meio - 1;
            } else {
                esq = meio + 1;
            }
        }

        /* 1.1. Se o nodo analizado for uma folha, retorna que não achou */
        if (atual->ehFolha) {
            return {-1, -1};
        }

        atual = atual->filhos[pos];
    }

    return {-1, -1};
}

static void liberarNodoRecursivo(NODO_ARVORE_B *nodo) {
    if (nodo == NULL) {
        return;
    }

    if (!nodo->ehFolha) {
        for (int i = 0; i <= nodo->qtdChaves; i++) {
            liberarNodoRecursivo(nodo->filhos[i]);
        }
    }

    free(nodo);
}

RESULTADO limparIndiceArvoreB(NODO_ARVORE_B **raiz) {
    if (raiz == NULL || *raiz == NULL) {
        return {0, "Indice em arvore B ja esta limpo."};
    }

    liberarNodoRecursivo(*raiz);
    *raiz = NULL;
    return {1, "Indice em arvore B limpo com sucesso."};
}
