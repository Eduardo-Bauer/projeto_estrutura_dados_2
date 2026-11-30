#include <stdio.h>
#include <stdlib.h>
#include "utils/hash.h"
#include "models/indice.h"
#include "models/status.h"
#include "models/arquivoCompra.h"
#include "utils/constantes.h"
#include "io/leitor.h"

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

    for(int i = 0; i < quantTotal; i++){
        if(buffer[i].numeracao >= quantArquivoPrincipal){
            item.arquivo = 2;
            item.posFisico = (buffer[i].numeracao - quantArquivoPrincipal) * sizeof(ESTRUTURA_COMPRA);

        }else{
            item.arquivo = 1;
            item.posFisico = buffer[i].numeracao * sizeof(ESTRUTURA_COMPRA);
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
                free(tabelaHash);
                return {0, "Erro: Memoria insuficientes para o registro no indice hash."};
            }
            *prox->elo = item;
        }
    }
    
    *indiceHash = tabelaHash;
    return {1, "Sucesso ao criar indice hash."};
}