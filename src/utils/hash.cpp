#include <stdio.h>
#include <stdlib.h>
#include "utils/hash.h"
#include "models/indice.h"
#include "models/status.h"
#include "models/arquivoCompra.h"
#include "utils/constantes.h"
#include "io/leitor.h"

RETORNO_HASH consultarIndiceHash(INDICE_HASH **tabelaHash, int numeracao){
    if(tabelaHash == NULL || *tabelaHash == NULL){
        return {-1, -1};
    }

    INDICE_HASH *compra = &(*tabelaHash)[numeracao % VALOR_HASH];

    if(compra->arquivo == 0){
        return {-1, -1};
    }

    while(compra != NULL){
        if(compra->numeracao == numeracao){
            return {compra->posFisico, compra->arquivo};
        }
        compra = compra->elo;
    }

    return {-1, -1};
}

RESULTADO limparIndiceHash(INDICE_HASH **tabelaHash){
    if(tabelaHash == NULL || *tabelaHash == NULL){
        return {0, "Indice hash ja esta limpo."};
    }

    INDICE_HASH *tabela = *tabelaHash;

    for(int i = 0; i < VALOR_HASH; i++){
        INDICE_HASH *atual = tabela[i].elo;
        while(atual != NULL){
            INDICE_HASH *prox = atual->elo;
            free(atual);
            atual = prox;
        }
    }

    free(tabela);
    *tabelaHash = NULL;
    return {1, "Indice hash limpo com sucesso."};
}

RESULTADO criarIndiceHash(ESTRUTURA_COMPRA *buffer, INDICE_HASH **indiceHash){
    int hash = 0;

    INDICE_HASH item;
    INDICE_HASH *prox;

    int quantArquivoPrincipal = calcularQuantidadeRegistros<ESTRUTURA_COMPRA>(ARQUIVO_COMPRA, NULL);
    int quantTotal = calcularQuantidadeRegistros<ESTRUTURA_COMPRA>(ARQUIVO_COMPRA, ARQUIVO_TEMP_COMPRA);

    if(buffer == NULL){
        return {0, "Erro: Sem registros para criar indice hash."};
    }

    INDICE_HASH *tabelaHash = (INDICE_HASH*)calloc(VALOR_HASH, sizeof(INDICE_HASH));
    if(tabelaHash == NULL){
        return {0, "Erro: Memoria insuficientes para a tabela hash."};
    }

    for(int i = 0; i < quantTotal && buffer[i].product_id != 0; i++){
        if(buffer[i].numeracao >= quantArquivoPrincipal){
            item.arquivo = 2;
            item.posFisico = buffer[i].numeracao - quantArquivoPrincipal;

        }else{
            item.arquivo = 1;
            item.posFisico = buffer[i].numeracao;
        }

        item.numeracao = buffer[i].numeracao;
        item.elo = NULL;

        hash = buffer[i].numeracao % VALOR_HASH;

        if(tabelaHash[hash].arquivo == 0){
            tabelaHash[hash] = item;

        }else{
            prox = &tabelaHash[hash];

            while(prox->elo != NULL){
                prox = prox->elo;
            }

            prox->elo = (INDICE_HASH*)malloc(sizeof(INDICE_HASH));
            if(prox->elo == NULL){
                limparIndiceHash(&tabelaHash);
                return {0, "Erro: Memoria insuficientes para o registro no indice hash."};
            }
            *prox->elo = item;
        }
    }
    
    *indiceHash = tabelaHash;
    return {1, "Sucesso ao criar indice hash."};
}
