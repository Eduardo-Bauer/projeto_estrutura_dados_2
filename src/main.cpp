#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include "utils/constantes.h"
#include "utils/arquivo.h"
#include "utils/hash.h"
#include "utils/arvore.h"
#include "models/indice.h"
#include "models/status.h"
#include "io/leitor.h"
#include "io/escritor.h"
#include "io/tela.h"

LARGE_INTEGER iniciarCronometro() {
    LARGE_INTEGER tempo;
    QueryPerformanceCounter(&tempo);
    return tempo;
}

double finalizarCronometroMs(LARGE_INTEGER inicio) {
    LARGE_INTEGER fim, frequencia;
    QueryPerformanceCounter(&fim);
    QueryPerformanceFrequency(&frequencia);
    return ((double)(fim.QuadPart - inicio.QuadPart) * 1000.0) / (double)frequencia.QuadPart;
}

void inserirDadosIniciais(){
    mostrarMensagem({2, "Iniciando a insercao dos dados iniciais."});

    mostrarMensagem({2, "Criando buffer dos dados do dataset."});

    ESTRUTURA_DATASET *buffer = NULL;

    mostrarMensagem(lerDataset(&buffer));

    mostrarMensagem({2, "Gerando arquivo das compras realizadas no e-commerce."});

    mostrarMensagem(preencherArquivoCompra(buffer));

    mostrarMensagem({2, "Gerando arquivo dos produtos do e-commerce."});

    mostrarMensagem(preencherArquivoProduto(buffer));

    mostrarMensagem({2, "Gerando arquivo dos indices."});

    mostrarMensagem(escreverIndice<ESTRUTURA_PRODUTO, INDICE_PRODUTO>(ARQUIVO_PRODUTO, ARQUIVO_INDICE_PRODUTO));

    mostrarMensagem(escreverIndice<ESTRUTURA_COMPRA, INDICE_COMPRA>(ARQUIVO_COMPRA, ARQUIVO_INDICE_COMPRA));

    free(buffer);

    /* Limpa os arquivos temporarios ao recriar a base inicial */
    FILE *tempProd = abrirArquivo(ARQUIVO_TEMP_PRODUTO, "wb");
    if(tempProd != NULL){
        fclose(tempProd); 
    } 

    FILE *tempComp = abrirArquivo(ARQUIVO_TEMP_COMPRA, "wb");
    if(tempComp != NULL){
        fclose(tempComp);
    }
}

void mostrarDados(){
    int opcao = mostrarMenuArquivo();

    switch (opcao){
        case 1: {
            ESTRUTURA_COMPRA *bufferCompra = NULL;

            mostrarMensagem(lerCompra(&bufferCompra));

            mostrarDadosCompra(bufferCompra, QUANTIDADE_REGISTRO);

            free(bufferCompra);
            break;
        }

        case 2: {
            ESTRUTURA_PRODUTO *bufferProduto = NULL;

            mostrarMensagem(lerProduto(&bufferProduto));

            mostrarDadosProduto(bufferProduto, QUANTIDADE_REGISTRO);

            free(bufferProduto);
            break;
        }

        default:{
            mostrarMensagem({0, "Opcao nao encontrada."});
        }
    }
}

void consultarDadosId(){
    int opcao = mostrarMenuArquivo();

    mostrarMensagem({2, "Digite o codigo do produto que sera procurado: "});
    int produto = escolherProduto();

    switch (opcao){
        case 1: {
            ESTRUTURA_COMPRA *bufferCompra = NULL;

            /* Lambda que extrai o codigo do produto da compra*/
            auto extrairId = [](const ESTRUTURA_COMPRA *r) {return r->product_id;};

            mostrarMensagem(pesquisaBinaria<ESTRUTURA_COMPRA>(ARQUIVO_COMPRA, ARQUIVO_TEMP_COMPRA, produto, 0, -1, extrairId, &bufferCompra));

            if(bufferCompra != NULL){
                mostrarDadosCompra(bufferCompra, 1);
            }

            free(bufferCompra);
            break;
        }

        case 2: {
            ESTRUTURA_PRODUTO *bufferProduto = NULL;

            /* Lambda que extrai o codigo do produto */
            auto extrairId = [](const ESTRUTURA_PRODUTO *r) {return r->product_id;};

            mostrarMensagem(pesquisaBinaria<ESTRUTURA_PRODUTO>(ARQUIVO_PRODUTO, ARQUIVO_TEMP_PRODUTO, produto, 0, -1, extrairId, &bufferProduto));

            if(bufferProduto != NULL){
                mostrarDadosProduto(bufferProduto, 1);
            }

            free(bufferProduto);
            break;
        }

        default:{
            mostrarMensagem({0, "Opcao nao encontrada."});
        }
    }
}

void consultarDadosSequencial(){
    int opcao = mostrarMenuArquivo();

    mostrarMensagem({2, "Digite o codigo sequencial que sera procurado: "});
    int numero = escolherProduto();

    switch (opcao){
        case 1: {
            ESTRUTURA_COMPRA *bufferCompra = NULL;

            /* Lambda que extrai o numero sequencial da compra */
            auto extrairSeqCompra = [](const ESTRUTURA_COMPRA *r) -> int { 
                return r->numeracao; 
            };

            mostrarMensagem(pesquisaBinaria<ESTRUTURA_COMPRA>(ARQUIVO_COMPRA, ARQUIVO_TEMP_COMPRA, numero, 0, -1, extrairSeqCompra, &bufferCompra));

            if(bufferCompra != NULL){
                mostrarDadosCompra(bufferCompra, 1);
            }

            free(bufferCompra);
            break;
        }

        case 2: {
            ESTRUTURA_PRODUTO *bufferProduto = NULL;

            /* Lambda que extrai o numero sequencial do produto */
            auto extrairSeqProduto = [](const ESTRUTURA_PRODUTO *r) -> int { 
                return r->numeracao; 
            };

            mostrarMensagem(pesquisaBinaria<ESTRUTURA_PRODUTO>(ARQUIVO_PRODUTO, ARQUIVO_TEMP_PRODUTO, numero, 0, -1, extrairSeqProduto, &bufferProduto));

            if(bufferProduto != NULL){
                mostrarDadosProduto(bufferProduto, 1);
            }

            free(bufferProduto);
            break;
        }

        default:{
            mostrarMensagem({0, "Opcao nao encontrada."});
        }
    }    
}

void consultarDadosIndiceId(){
    int opcao = mostrarMenuArquivo();

    mostrarMensagem({2, "Digite o codigo do produto que sera procurado: "});
    int produto = escolherProduto();   

    LARGE_INTEGER inicioBusca = iniciarCronometro();       

    switch (opcao){
        case 1: {
            ESTRUTURA_COMPRA *bufferCompra = NULL;

            /* Lambdas para extrair os limites de ID do bloco de indice e o ID da compra */
            auto minBlocoId = [](const INDICE_COMPRA *b) -> int { return b->primeiro_produto_id; };
            auto maxBlocoId = [](const INDICE_COMPRA *b) -> int { return b->ultimo_produto_id; };
            auto extrairId  = [](const ESTRUTURA_COMPRA *r) -> int { return r->product_id; };

            mostrarMensagem(pesquisaIndice<ESTRUTURA_COMPRA, INDICE_COMPRA>(
                ARQUIVO_COMPRA,
                ARQUIVO_INDICE_COMPRA,
                ARQUIVO_TEMP_COMPRA,
                produto,
                minBlocoId,
                maxBlocoId,
                extrairId,
                &bufferCompra
            ));

            double tempoBuscaMs = finalizarCronometroMs(inicioBusca);

            if(bufferCompra != NULL){
                mostrarDadosCompra(bufferCompra, 1);
            }

            free(bufferCompra);
            
            mostrarTempo("Tempo de consulta no indice parcial:", tempoBuscaMs);    
            break;
        }

        case 2: {
            ESTRUTURA_PRODUTO *bufferProduto = NULL;

            /* Lambdas para extrair os limites de ID do bloco de indice e o ID do produto */
            auto minBlocoId = [](const INDICE_PRODUTO *b) -> int { return b->primeiro_produto_id; };
            auto maxBlocoId = [](const INDICE_PRODUTO *b) -> int { return b->ultimo_produto_id; };
            auto extrairId  = [](const ESTRUTURA_PRODUTO *r) -> int { return r->product_id; };

            mostrarMensagem(pesquisaIndice<ESTRUTURA_PRODUTO, INDICE_PRODUTO>(
                ARQUIVO_PRODUTO,
                ARQUIVO_INDICE_PRODUTO,
                ARQUIVO_TEMP_PRODUTO,
                produto,
                minBlocoId,
                maxBlocoId,
                extrairId,
                &bufferProduto
            ));

            if(bufferProduto != NULL){
                mostrarDadosProduto(bufferProduto, 1);
            }

            free(bufferProduto);

            double tempoBuscaMs = finalizarCronometroMs(inicioBusca);
            mostrarTempo("Tempo de consulta no indice parcial:", tempoBuscaMs);   
            break;
        }

        default:{
            mostrarMensagem({0, "Opcao nao encontrada."});
        }
    }
}

void consultarDadosIndiceSequencial(){
    int opcao = mostrarMenuArquivo();

    mostrarMensagem({2, "Digite o numero do produto que sera procurado: "});
    int numero = escolherProduto();   

    switch (opcao){
        case 1: {
            ESTRUTURA_COMPRA *bufferCompra = NULL;

            /* Lambdas para extrair os limites de numeracao do bloco de indice e a numeracao da compra */
            auto minBlocoId = [](const INDICE_COMPRA *b) -> int { return b->primeiro_numeracao; };
            auto maxBlocoId = [](const INDICE_COMPRA *b) -> int { return b->ultimo_numeracao; };
            auto extrairId  = [](const ESTRUTURA_COMPRA *r) -> int { return r->numeracao; };

            mostrarMensagem(pesquisaIndice<ESTRUTURA_COMPRA, INDICE_COMPRA>(
                ARQUIVO_COMPRA,
                ARQUIVO_INDICE_COMPRA,
                ARQUIVO_TEMP_COMPRA,
                numero,
                minBlocoId,
                maxBlocoId,
                extrairId,
                &bufferCompra
            ));

            if(bufferCompra != NULL){
                mostrarDadosCompra(bufferCompra, 1);
            }

            free(bufferCompra);
            break;
        }

        case 2: {
            ESTRUTURA_PRODUTO *bufferProduto = NULL;

            /* Lambdas para extrair os limites de numeracao do bloco de indice e a numeracao do produto */
            auto minBlocoId = [](const INDICE_PRODUTO *b) -> int { return b->primeiro_numeracao; };
            auto maxBlocoId = [](const INDICE_PRODUTO *b) -> int { return b->ultimo_numeracao; };
            auto extrairId  = [](const ESTRUTURA_PRODUTO *r) -> int { return r->numeracao; };

            mostrarMensagem(pesquisaIndice<ESTRUTURA_PRODUTO, INDICE_PRODUTO>(
                ARQUIVO_PRODUTO,
                ARQUIVO_INDICE_PRODUTO,
                ARQUIVO_TEMP_PRODUTO,
                numero,
                minBlocoId,
                maxBlocoId,
                extrairId,
                &bufferProduto
            ));

            if(bufferProduto != NULL){
                mostrarDadosProduto(bufferProduto, 1);
            }

            free(bufferProduto);
            break;
        }

        default:{
            mostrarMensagem({0, "Opcao nao encontrada."});
        }
    }    
}

void InicializarIndiceHash(){
    int numeroCompra;
    int continuar = 1;
    
    ESTRUTURA_COMPRA *bufferCompra = NULL;

    INDICE_HASH *tabelaHash = NULL;

    RETORNO_HASH retornoHash;

    mostrarMensagem({2, "Criando indice Hash na memoria."});

    LARGE_INTEGER inicio = iniciarCronometro();

    if(lerTodosRegistros(&bufferCompra).sucesso == 0){
        mostrarMensagem({0, "Erro: Nao foi possivel carregar compras para o hash."});
        return;
    }
    
    mostrarMensagem(criarIndiceHash(bufferCompra, &tabelaHash));

    free(bufferCompra);

    if(tabelaHash == NULL){
        return;
    }

    double tempoMs = finalizarCronometroMs(inicio);
    mostrarTempo("Tempo de criacao do indice Hash:", tempoMs);

    while(continuar == 1){
        ESTRUTURA_COMPRA *registro = NULL;

        mostrarMensagem({2, "Digite a numeracao da compra: "});
        scanf("%d", &numeroCompra);

        if(numeroCompra < 0){
            mostrarMensagem({0, "Numeracao invalida."});
            continue;
        }

        LARGE_INTEGER inicioBusca = iniciarCronometro();

        retornoHash = consultarIndiceHash(&tabelaHash, numeroCompra);
        
        if(retornoHash.arquivo == 1){
            mostrarMensagem(lerRegistroArquivo<ESTRUTURA_COMPRA>(ARQUIVO_COMPRA, retornoHash.posFisico, &registro));

        }else if(retornoHash.arquivo == 2){
            mostrarMensagem(lerRegistroArquivo<ESTRUTURA_COMPRA>(ARQUIVO_TEMP_COMPRA, retornoHash.posFisico, &registro));

        }else{
            mostrarMensagem({0, "Compra nao encontrada no indice hash."});
        }

        double tempoBuscaMs = finalizarCronometroMs(inicioBusca);

        if(registro != NULL){
            mostrarDadosCompra(registro, 1);
            free(registro);
        }

        mostrarTempo("Tempo de consulta no indice Hash:", tempoBuscaMs);

        mostrarMensagem({2, "Deseja realizar outra consulta no Hash? (1 - Sim / 0 - Nao): "});
        scanf("%d", &continuar);
    }

    limparIndiceHash(&tabelaHash);
}

void InicializarIndiceTree() {
    int idProduto = 0;
    int continuar = 1;

    ESTRUTURA_PRODUTO *bufferProduto = NULL;

    NODO_ARVORE_B *raizArvoreB = NULL;

    RETORNO_ARVORE retornoArvore;

    mostrarMensagem({2, "Criando indice em Arvore B na memoria."});

    LARGE_INTEGER inicio = iniciarCronometro();

    if (lerTodosRegistros(&bufferProduto).sucesso == 0) {
        mostrarMensagem({0, "Erro: Nao foi possivel carregar produtos para a arvore B."});
        return;
    }

    mostrarMensagem(criarIndiceArvoreB(bufferProduto, &raizArvoreB));

    free(bufferProduto);

    if(raizArvoreB == NULL){
        return;
    }

    double tempoMs = finalizarCronometroMs(inicio);
    mostrarTempo("Tempo de criacao do indice Arvore B:", tempoMs);

    while(continuar == 1){
        ESTRUTURA_PRODUTO *registro = NULL;

        mostrarMensagem({2, "Digite o product_id do produto: "});
        scanf("%d", &idProduto);

        LARGE_INTEGER inicioBusca = iniciarCronometro();        

        retornoArvore = consultarIndiceArvoreB(raizArvoreB, idProduto);

        if (retornoArvore.arquivo == 1) {
            mostrarMensagem(lerRegistroArquivo<ESTRUTURA_PRODUTO>(ARQUIVO_PRODUTO, retornoArvore.posFisico, &registro));

        } else if (retornoArvore.arquivo == 2) {
            mostrarMensagem(lerRegistroArquivo<ESTRUTURA_PRODUTO>(ARQUIVO_TEMP_PRODUTO, retornoArvore.posFisico, &registro));

        } else {
            mostrarMensagem({0, "Produto nao encontrado na arvore B."});
        }

        double tempoBuscaMs = finalizarCronometroMs(inicioBusca);

        if (registro != NULL) {
            mostrarDadosProduto(registro, 1);
            free(registro);
        }

        mostrarTempo("Tempo de consulta na arvore B:", tempoBuscaMs);        

        mostrarMensagem({2, "Deseja realizar outra consulta na B-tree? (1 - Sim / 0 - Nao): "});
        scanf("%d", &continuar);
    }

    limparIndiceArvoreB(&raizArvoreB);
}

void ConsultarExaustiva(){
    int continuar = 1;
    int numeroCompra = 0;

    while(continuar == 1){
        ESTRUTURA_COMPRA *registro = NULL;

        mostrarMensagem({2, "Digite a numeracao da compra: "});
        scanf("%d", &numeroCompra);

        LARGE_INTEGER inicioBusca = iniciarCronometro();       

        mostrarMensagem(pesquisaExaustiva(numeroCompra, &registro));

        double tempoBuscaMs = finalizarCronometroMs(inicioBusca);

        if(registro != NULL){
            mostrarDadosCompra(registro, 1);
            free(registro);
        }

        mostrarTempo("Tempo de consulta exaustiva:", tempoBuscaMs);    

        mostrarMensagem({2, "Deseja realizar outra consulta exaustiva? (1 - Sim / 0 - Nao): "});
        scanf("%d", &continuar);
    }
}

void inserirRegistro(){
int opcao = mostrarMenuArquivo();

    switch (opcao){
        case 1: {
            ESTRUTURA_COMPRA novaCompra = {};

            mostrarMensagem({2, "Digite o ID do produto (product_id): "});
            scanf("%d", &novaCompra.product_id);

            mostrarMensagem({2, "Digite o preco: "});
            scanf("%f", &novaCompra.price);

            mostrarMensagem({2, "Digite a marca (brand): "});
            scanf("%19s", novaCompra.brand);

            mostrarMensagem({2, "Digite a categoria (category_code): "});
            scanf("%49s", novaCompra.category_code);

            mostrarMensagem(inserirRegistro<ESTRUTURA_COMPRA>(ARQUIVO_COMPRA, ARQUIVO_TEMP_COMPRA, novaCompra));
            break;
        }

        case 2: {
            ESTRUTURA_PRODUTO novoProduto = {};

            mostrarMensagem({2, "Digite o ID do produto (product_id): "});
            scanf("%d", &novoProduto.product_id);

            mostrarMensagem({2, "Digite a marca (brand): "});
            scanf("%19s", novoProduto.brand);

            mostrarMensagem({2, "Digite a categoria (category_code): "});
            scanf("%49s", novoProduto.category_code);

            mostrarMensagem(inserirRegistro<ESTRUTURA_PRODUTO>(ARQUIVO_PRODUTO, ARQUIVO_TEMP_PRODUTO, novoProduto));
            break;
        }

        default:
            mostrarMensagem({0, "Opcao nao encontrada."});
            break;
    }
}

void excluirRegistroId(){
    int opcao = mostrarMenuArquivo();

    mostrarMensagem({2, "Digite o codigo do produto que sera excluido: "});
    int produto = escolherProduto();
    
    switch (opcao){
        case 1: {
            ESTRUTURA_COMPRA *bufferCompra = NULL;

            /* Lambdas para extrair os limites de numeracao do bloco de indice e a numeracao da compra */
            auto minBlocoId = [](const INDICE_COMPRA *b) -> int { return b->primeiro_produto_id; };
            auto maxBlocoId = [](const INDICE_COMPRA *b) -> int { return b->ultimo_produto_id; };
            auto extrairId  = [](const ESTRUTURA_COMPRA *r) -> int { return r->product_id; };

            mostrarMensagem(pesquisaIndice<ESTRUTURA_COMPRA, INDICE_COMPRA>(
                ARQUIVO_COMPRA,
                ARQUIVO_INDICE_COMPRA,
                ARQUIVO_TEMP_COMPRA,
                produto,
                minBlocoId,
                maxBlocoId,
                extrairId,
                &bufferCompra
            ));

            if(bufferCompra != NULL){
                mostrarDadosCompra(bufferCompra, 1);
                mostrarMensagem(excluirRegistro(ARQUIVO_COMPRA, ARQUIVO_TEMP_COMPRA, bufferCompra));
            }

            free(bufferCompra);
            break;
        }

        case 2: {
            ESTRUTURA_PRODUTO *bufferProduto = NULL;

            /* Lambdas para extrair os limites de numeracao do bloco de indice e a numeracao do produto */
            auto minBlocoId = [](const INDICE_PRODUTO *b) -> int { return b->primeiro_produto_id; };
            auto maxBlocoId = [](const INDICE_PRODUTO *b) -> int { return b->ultimo_produto_id; };
            auto extrairId  = [](const ESTRUTURA_PRODUTO *r) -> int { return r->product_id; };

            mostrarMensagem(pesquisaIndice<ESTRUTURA_PRODUTO, INDICE_PRODUTO>(
                ARQUIVO_PRODUTO,
                ARQUIVO_INDICE_PRODUTO,
                ARQUIVO_TEMP_PRODUTO,
                produto,
                minBlocoId,
                maxBlocoId,
                extrairId,
                &bufferProduto
            ));

            if(bufferProduto != NULL){
                mostrarDadosProduto(bufferProduto, 1);
                mostrarMensagem(excluirRegistro(ARQUIVO_PRODUTO, ARQUIVO_TEMP_PRODUTO, bufferProduto));
            }

            free(bufferProduto);
            break;
        }

        default:{
            mostrarMensagem({0, "Opcao nao encontrada."});
        }
    }    
}

void excluirRegistroSequencial(){
    int opcao = mostrarMenuArquivo();

    mostrarMensagem({2, "Digite o codigo do produto que sera excluido: "});
    int numero = escolherProduto();
    
    switch (opcao){
        case 1: {
            ESTRUTURA_COMPRA *bufferCompra = NULL;

            /* Lambdas para extrair os limites de numeracao do bloco de indice e a numeracao da compra */
            auto minBlocoId = [](const INDICE_COMPRA *b) -> int { return b->primeiro_numeracao; };
            auto maxBlocoId = [](const INDICE_COMPRA *b) -> int { return b->ultimo_numeracao; };
            auto extrairId  = [](const ESTRUTURA_COMPRA *r) -> int { return r->numeracao; };

            mostrarMensagem(pesquisaIndice<ESTRUTURA_COMPRA, INDICE_COMPRA>(
                ARQUIVO_COMPRA,
                ARQUIVO_INDICE_COMPRA,
                ARQUIVO_TEMP_COMPRA,
                numero,
                minBlocoId,
                maxBlocoId,
                extrairId,
                &bufferCompra
            ));

            if(bufferCompra != NULL){
                mostrarDadosCompra(bufferCompra, 1);
                mostrarMensagem(excluirRegistro(ARQUIVO_COMPRA, ARQUIVO_TEMP_COMPRA, bufferCompra));
            }

            free(bufferCompra);
            break;
        }

        case 2: {
            ESTRUTURA_PRODUTO *bufferProduto = NULL;

            /* Lambdas para extrair os limites de numeracao do bloco de indice e a numeracao do produto */
            auto minBlocoId = [](const INDICE_PRODUTO *b) -> int { return b->primeiro_numeracao; };
            auto maxBlocoId = [](const INDICE_PRODUTO *b) -> int { return b->ultimo_numeracao; };
            auto extrairId  = [](const ESTRUTURA_PRODUTO *r) -> int { return r->numeracao; };

            mostrarMensagem(pesquisaIndice<ESTRUTURA_PRODUTO, INDICE_PRODUTO>(
                ARQUIVO_PRODUTO,
                ARQUIVO_INDICE_PRODUTO,
                ARQUIVO_TEMP_PRODUTO,
                numero,
                minBlocoId,
                maxBlocoId,
                extrairId,
                &bufferProduto
            ));

            if(bufferProduto != NULL){
                mostrarDadosProduto(bufferProduto, 1);
                mostrarMensagem(excluirRegistro(ARQUIVO_PRODUTO, ARQUIVO_TEMP_PRODUTO, bufferProduto));
            }

            free(bufferProduto);
            break;
        }

        default:{
            mostrarMensagem({0, "Opcao nao encontrada."});
        }
    }    
}

void encerrarSistema(){
    mostrarMensagem({2, "Reorganizando arquivos dos produtos."});

    mostrarMensagem(reorganizarArquivo<ESTRUTURA_PRODUTO, INDICE_PRODUTO>(ARQUIVO_PRODUTO, ARQUIVO_TEMP_PRODUTO, ARQUIVO_INDICE_PRODUTO));

    mostrarMensagem({2, "Reorganizando arquivos das compras."});

    mostrarMensagem(reorganizarArquivo<ESTRUTURA_COMPRA, INDICE_COMPRA>(ARQUIVO_COMPRA, ARQUIVO_TEMP_COMPRA, ARQUIVO_INDICE_COMPRA));

    mostrarMensagem({1, "Sistema encerrado com sucesso."});
}

int main(){
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    while(1){
        int opcao = mostrarMenuInicial();

        switch (opcao){
            case 1:{
                inserirDadosIniciais();
                break;
            }

            case 2:{
                mostrarDados();
                break;
            }

            case 3:{
                consultarDadosId();
                break;
            }

            case 4:{
                consultarDadosSequencial();
                break;
            }

            case 5:{
                consultarDadosIndiceId();
                break;
            }

            case 6:{
                consultarDadosIndiceSequencial();
                break;
            }

            case 7:{
                inserirRegistro();
                break;
            }

            case 8:{
                excluirRegistroId();
                break;
            }

            case 9:{
                excluirRegistroSequencial();
                break;
            }

            case 10:{
                InicializarIndiceHash();
                break;
            }

            case 11:{
                InicializarIndiceTree();
                break;
            }

            case 12:{
                ConsultarExaustiva();
                break;
            }

            case 0:{
                encerrarSistema();
                exit(0);
            }

            default:{
                mostrarMensagem({0, "Opcao nao encontrada."});
            }
        }
    }
}
