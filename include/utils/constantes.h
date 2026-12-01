#ifndef CONSTANTES_H
#define CONSTANTES_H

/* Nome do arquivo dataset. */
#define DATASET "src/data/dataset.bin"

/* Nome do arquivo com os dados das conpras realizadas. */
#define ARQUIVO_COMPRA "src/data/compras.bin"

/* Nome do arquivo com os dados das conpras realizadas. */
#define ARQUIVO_PRODUTO "src/data/produtos.bin"

/* Nome do arquivo indice dos produtos. */
#define ARQUIVO_INDICE_PRODUTO "src/data/indiceProduto.bin"

/* Nome do arquivo indice das compras. */
#define ARQUIVO_INDICE_COMPRA "src/data/indiceCompra.bin"

/* Nome do arquivo dos produtos recem adicionados. */
#define ARQUIVO_TEMP_PRODUTO "src/data/temp/produtos_temp.bin"

/* Nome do arquivo das compras recem adicionados. */
#define ARQUIVO_TEMP_COMPRA  "src/data/temp/compras_temp.bin"

/* Nome do arquivo auxiliar para organizar os arquivos ao finalizar programa. */
#define ARQUIVO_REORGANIZACAO "src/data/temp/reorg_aux.bin"

/* Tamanho para a criacao do buffer. */
#define TAMANHO_BUFFER 65000000UL

/* Quantidade de registros que serao lidos. */
#define QUANTIDADE_REGISTRO 1000

/* Quantidade de registros dentro de um bloco do indice. */
#define QUANTIDADE_REGISTRO_INDICE 10000UL

/* Valor para calcular o valor hash. */
#define VALOR_HASH 1299709

/* Calculo para pagina de 4096 bytes em arquitetura 64 bits:
   - Metadados (qtdChaves + ehFolha): 8 bytes
   - CHAVE_ARVORE (3 ints): 12 bytes
   - Ponteiro para filho: 8 bytes
   Com grau minimo t = 102 (ordem m = 204):
   - Maximo de chaves: 2*t - 1 = 203 -> 203 * 12 = 2436 bytes (+ 4 bytes de alinhamento = 2440)
   - Maximo de filhos: 2*t     = 204 -> 204 * 8  = 1632 bytes
   - Total do nodo: 8 + 2440 + 1632 = 4080 bytes <= 4096 bytes */
#define GRAU_MINIMO_ARVORE_B 102
#define MAX_CHAVES_ARVORE_B (2 * GRAU_MINIMO_ARVORE_B - 1)
#define MAX_FILHOS_ARVORE_B (2 * GRAU_MINIMO_ARVORE_B)

#endif