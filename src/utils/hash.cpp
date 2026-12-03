#include <stdio.h>
#include <stdlib.h>
#include "utils/hash.h"
#include "models/indice.h"
#include "models/status.h"
#include "models/arquivoCompra.h"
#include "utils/constantes.h"
#include "io/leitor.h"

RETORNO_HASH consultarIndiceHash(INDICE_HASH **tabelaHash, int numeracao){
    /* 1. Retorna falha se a tabela está limpa ou se não está criada */
    if(tabelaHash == NULL || *tabelaHash == NULL){
        return {-1, -1};
    }

    /* ponteiro para o indice dentro da tabela hash */
    INDICE_HASH *compra = &(*tabelaHash)[numeracao % VALOR_HASH];

    /* Se o registro estiver no arquivo 0, retornou um indice com nenhum registro na tabela hash */
    if(compra->arquivo == 0){
        return {-1, -1};
    }

    /* 2. Enquanto tiver registros no indice do hash irá olhar todos até encontrar o com a mesma numeracao */
    while(compra != NULL){
        if(compra->numeracao == numeracao){
            return {compra->posFisico, compra->arquivo};
        }
        compra = compra->elo;
    }

    return {-1, -1};
}

RESULTADO limparIndiceHash(INDICE_HASH **tabelaHash){
    /* 1. Retorna falha se a tabela está limpa ou se não está criada */
    if(tabelaHash == NULL || *tabelaHash == NULL){
        return {0, "Indice hash ja esta limpo."};
    }

    /* ponteiro para percorrer a tabela hash */
    INDICE_HASH *tabela = *tabelaHash;

    /* 2. Percorre todos os elos de cada indice e libera a memoria */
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
    /* valor hash calculado para o registro de compra */
    int hash = 0;

    /* registro hash */
    INDICE_HASH item;
    /* ponteiro para percorrer a tabela hash */
    INDICE_HASH *prox;

    /* quantidade de registros de compra no arquivo principal */
    int quantArquivoPrincipal = calcularQuantidadeRegistros<ESTRUTURA_COMPRA>(ARQUIVO_COMPRA, NULL);
    /* quantidade de registros do arquivo principal + arquivo temporario */
    int quantTotal = calcularQuantidadeRegistros<ESTRUTURA_COMPRA>(ARQUIVO_COMPRA, ARQUIVO_TEMP_COMPRA);

    if(buffer == NULL){
        return {0, "Erro: Sem registros para criar indice hash."};
    }

    /* 1. Cria a tabela hash na memoria com todos os campos zerados */
    /* ponteiro para a tabela hash */
    INDICE_HASH *tabelaHash = (INDICE_HASH*)calloc(VALOR_HASH, sizeof(INDICE_HASH));
    if(tabelaHash == NULL){
        return {0, "Erro: Memoria insuficientes para a tabela hash."};
    }

    /* 2. Faz a alocação de todos os registros de compra para a tabela hash */
    for(int i = 0; i < quantTotal && buffer[i].product_id != 0; i++){
        if(buffer[i].numeracao >= quantArquivoPrincipal){
            item.arquivo = 2; // arquivo temporario
            item.posFisico = buffer[i].numeracao - quantArquivoPrincipal;

        }else{
            item.arquivo = 1; // arquivo principal
            item.posFisico = buffer[i].numeracao;
        }

        item.numeracao = buffer[i].numeracao;
        item.elo = NULL;

        hash = buffer[i].numeracao % VALOR_HASH;

        /* se for o primeiro registro no indice da tabela hash */
        if(tabelaHash[hash].arquivo == 0){
            tabelaHash[hash] = item;

        /* senao percorre por todos os elos e adiciona no final */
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
