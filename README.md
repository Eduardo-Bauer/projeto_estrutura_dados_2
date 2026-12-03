# 📦 Organização de Arquivos Sequencial-Indexado com Índices em Memória e Criptografia

Trabalho prático desenvolvido para a disciplina de **Algoritmos e Estruturas de Dados II**. O projeto implementa uma organização de arquivos **sequencial-indexada** em memória secundária (disco) com arquivos binários de tamanho fixo, índices parciais em disco, manipulação de inserções/exclusões por área de extensão (overflow) e exclusão lógica, expandida com **índices em memória (Árvore B e Tabela Hash)**, **busca exaustiva**, **medição de desempenho** e **criptografia por substituição**.

---

## 🎯 1. Contexto e Base de Dados

O conjunto de dados explorado neste projeto refere-se ao comportamento de usuários em uma loja virtual de múltiplos departamentos (**"eCommerce behavior data from multi category store"**), disponibilizado publicamente no [Kaggle](https://www.kaggle.com/datasets/mkechinov/ecommerce-behavior-data-from-multi-category-store).

A partir da base bruta pré-processada, o sistema extrai e constrói **dois arquivos de dados binários independentes e ordenados**:
1. **Arquivo de Produtos (`ARQUIVO_PRODUTO`):** Catálogo contendo os produtos únicos comercializados no e-commerce, ordenados por `product_id` e numerados sequencialmente (`numeracao`).
2. **Arquivo de Compras (`ARQUIVO_COMPRA`):** Histórico contendo especificamente os eventos de conversão em vendas (`event_type == "purchase"`), armazenando o produto adquirido, preço praticado, marca e categoria.

---

## ❓ 2. Perguntas de Negócio (Consultas) e Hipóteses

Para validar as estratégias de acesso e indexação, foram definidas três questões principais respondidas diretamente pelas operações de busca do sistema:

### Pergunta 1: Conversão de Catálogo em Venda (Busca por `product_id`)
> *"Um determinado produto cadastrado chegou a ser comprado pelos usuários, e por qual valor e marca ele foi comercializado?"*

### Pergunta 2: Rastreamento Sequencial de Transações (Busca por `numeracao`)
> *"Qual foi o 900º registro de compra efetivada no e-commerce e a qual sua marca, preço e produto?"*

### Pergunta 3: Rastreamento Sequencial de Produtos (Busca por `numeracao`)
> *"Qual foi o 900º registro produto cadastrado no e-commerce e a qual sua marca e produto?"*

---

## 🗂️ 3. Descrição dos Arquivos de Dados e de Índices em Disco

Todos os arquivos são gravados em **modo binário** (`rb`, `wb`, `rb+`), garantindo registros de **tamanho fixo** pelo alinhamento nativo das estruturas (`sizeof(struct)`) e preenchimento com bytes nulos (`\0`) nos campos textuais, permitindo o acesso direto via deslocamento de bytes (`fseek`).

### 3.1. Arquivo de Dados de Produtos (`ESTRUTURA_PRODUTO`)
Armazena o catálogo único de produtos ordenado por `product_id`.

| Campo | Tipo | Descrição | Papel na Organização |
| :--- | :--- | :--- | :--- |
| `numeracao` | `int` / `unsigned long` | Número sequencial único gerado na criação | Chave primária sequencial (não repetida) |
| `product_id` | `int` | Identificador do produto no e-commerce | Chave de ordenação e busca (não repetida em Produtos) |
| `brand` | `char[]` | Marca do fabricante do produto (cifrada em disco) | Campo textual de tamanho fixo |
| `category_code` | `char[]` | Categoria/departamento do produto (cifrada em disco) | Campo textual de tamanho fixo |
| `elo` | `int` | Índice do próximo registro na área de extensão (`-1` se vazio) | Controle de encadeamento de overflow |
| `excluido` | `int` | Flag de status do registro (`0` = ativo, `1` = excluído) | Controle de remoção lógica |

### 3.2. Arquivo de Dados de Compras (`ESTRUTURA_COMPRA`)
Armazena os eventos de compras realizadas (`event_type == "purchase"`), ordenado por `product_id`.

| Campo | Tipo | Descrição | Papel na Organização |
| :--- | :--- | :--- | :--- |
| `numeracao` | `int` / `unsigned long` | Número sequencial único da transação de compra | Chave sequencial única (indexada na Tabela Hash) |
| `product_id` | `int` | Identificador do produto comprado | Chave de ordenação e busca por código |
| `price` | `float` | Preço pago pelo produto na transação | Atributo numérico da compra |
| `brand` | `char[]` | Marca do produto adquirido (cifrada em disco) | Campo textual de tamanho fixo |
| `category_code` | `char[]` | Categoria do produto adquirido (cifrada em disco) | Campo textual de tamanho fixo |
| `elo` | `int` | Índice do próximo registro na área de extensão (`-1` se vazio) | Controle de encadeamento de overflow |
| `excluido` | `int` | Flag de status do registro (`0` = ativo, `1` = excluído) | Controle de remoção lógica |

### 3.3. Arquivos de Índices Parciais (`INDICE_PRODUTO` e `INDICE_COMPRA`)
Para cada arquivo de dados, é construído um arquivo de **índice parcial por blocos** (nível 1), dividido em blocos de tamanho fixo definidos por `QUANTIDADE_REGISTRO_INDICE`. Cada entrada armazena as chaves do **primeiro** e do **último** registro do bloco:

| Campo | Tipo | Descrição |
| :--- | :--- | :--- |
| `primeiro_numeracao` | `int` | Posição/numeração inicial do bloco no arquivo de dados |
| `primeiro_produto_id` | `int` | Menor `product_id` contido no início do bloco |
| `ultimo_numeracao` | `int` | Posição/numeração final do bloco no arquivo de dados |
| `ultimo_produto_id` | `int` | Maior `product_id` contido no final do bloco |

---

## 🧠 4. Índices em Memória (Trabalho II)

Para acelerar as consultas sobre os arquivos de dados, foram implementadas duas estruturas de índice em memória RAM que armazenam a chave buscada e o endereço físico direto do registro em disco (`arquivo = 1` para o arquivo principal ou `arquivo = 2` para o arquivo temporário, acompanhado de `posFisico`).

### 🌳 4.1. Índice em Árvore B (Arquivo de Produtos)
* **Tipo:** Árvore B tradicional em memória (`src/utils/arvore.cpp`).
* **Chave indexada:** `product_id` (chave de ordenação do arquivo de produtos).
* **Dimensionamento por página ($4096\text{ bytes}$):** Grau mínimo $t = 102$ e **ordem $m = 204$**, permitindo entre $101$ e $203$ chaves por nodo (exceto a raiz) e até $204$ ponteiros para filhos.
* **Funcionamento:** Utiliza inserção com **divisão preventiva** (*split* na descida) promovendo a chave mediana ao nodo pai, e **pesquisa binária interna** em cada nodo durante a consulta ($O(\log n)$), seguida de acesso direto ao disco via `fseek`.

### #️⃣ 4.2. Índice em Tabela Hash (Arquivo de Compras)
* **Tipo:** Tabela Hash em memória (`src/utils/hash.cpp`).
* **Chave indexada:** `numeracao` (coluna distinta da chave de ordenação `product_id`).
* **Função de dispersão:** Método da divisão (`numeracao % VALOR_HASH`) com tabela de tamanho primo `VALOR_HASH = 1299709` para reduzir colisões.
* **Resolução de colisões:** **Encadeamento externo** (*separate chaining*) com listas encadeadas dinâmicas por meio do ponteiro `elo` em cada entrada `INDICE_HASH`.

---

## 🔐 5. Criptografia dos Arquivos de Dados

Os dois arquivos de dados (Produtos e Compras, incluindo seus arquivos temporários) utilizam **criptografia por cifragem de substituição monoalfabética** (`src/utils/criptografia.cpp`).

* **Campos protegidos:** Os campos textuais `brand` e `category_code` são cifrados antes de qualquer gravação em disco (`escritor.cpp`) e decifrados automaticamente ao retornar para a aplicação (`leitor.cpp`).
* **Integridade da indexação:** Os campos numéricos (`product_id`, `numeracao`, `price`) e de controle (`elo`, `excluido`) não são cifrados, preservando o tamanho fixo dos registros, a ordenação e o funcionamento dos índices.
* **Otimização $O(1)$ por acesso direto:** Em vez de busca linear em alfabetos, a cifragem e a decifragem utilizam duas tabelas estáticas de mapeamento bijetivo (`TABELA_CIFRAR[92]` e `TABELA_DECIFRAR[92]`) indexadas diretamente pelo deslocamento ASCII `uc - ' '` (cobrindo de `' '` até `'z'`, com 66 caracteres mapeados em correspondência 1-para-1).

---

## ⚙️ 6. Estratégias de Pesquisa, Manutenção e Medição de Desempenho

* **Pesquisa Binária Direta (`pesquisaBinaria`):** Busca diretamente em disco via `fseek`, verificando também a cadeia de elos na área de extensão.
* **Pesquisa pelo Índice Parcial (`pesquisaIndice`):** Localiza o bloco no arquivo de índice por busca binária e restringe a busca no arquivo de dados apenas àquele intervalo.
* **Busca Exaustiva (`pesquisaExaustiva`):** Varredura sequencial completa no arquivo principal e temporário de compras, utilizada como linha de base para comparação de desempenho com a Tabela Hash.
* **Inserção com Área de Extensão (`inserirRegistro`):** Grava novos registros no arquivo temporário e os vincula em ordem crescente por meio do campo `elo` (com tratamento especial caso o novo `product_id` seja menor que o registro da posição `0`).
* **Exclusão Lógica (`excluirRegistro`):** Marca `excluido = 1` diretamente na posição do registro em disco (regravando o registro cifrado) sem quebrar a cadeia de elos.
* **Reorganização (`reorganizarArquivo`):** Executada ao encerrar o sistema (`[0]`), consolida os registros ativos intercalando os elos, remove definitivamente os excluídos, renumera sequencialmente e reconstrói os índices parciais.
* **Benchmarking:** As operações de criação/recriação de índices e consultas são cronometradas em milissegundos (`ms`) com alta precisão utilizando `QueryPerformanceCounter` (`<windows.h>`).

---

## 📂 7. Estrutura de Diretórios do Projeto

```text
├── data/                       # Arquivos binários (dados, índices parciais e temporários)
├── include/                    # Cabeçalhos (.h)
│   ├── io/
│   │   ├── escritor.h          # Criação, inserção, exclusão e reorganização
│   │   ├── leitor.h            # Leitura, busca binária, indexada e exaustiva
│   │   └── tela.h              # Interface de console, menus e exibição de tempos
│   ├── models/
│   │   ├── arquivoCompra.h     # Struct ESTRUTURA_COMPRA
│   │   ├── arquivoProduto.h    # Struct ESTRUTURA_PRODUTO
│   │   ├── dataset.h           # Struct ESTRUTURA_DATASET
│   │   ├── indice.h            # Structs de índices parciais, Árvore B e Tabela Hash
│   │   └── status.h            # Struct RESULTADO para retorno padronizado
│   └── utils/
│       ├── arquivo.h           # Utilitário de abertura de arquivos
│       ├── arvore.h            # Assinaturas da Árvore B em memória
│       ├── constantes.h        # Caminhos, tamanhos de blocos, grau da árvore e primo do hash
│       ├── criptografia.h      # Assinaturas de cifragem e decifragem por substituição
│       └── hash.h              # Assinaturas da Tabela Hash em memória
├── src/                        # Implementação do código-fonte (.cpp)
│   ├── io/
│   │   ├── escritor.cpp        # Escrita cifrada, índices, inserção com elos e reorganização
│   │   ├── leitor.cpp          # Leitura decifrada, buscas binária, indexada e exaustiva
│   │   └── tela.cpp            # Menus interativos, exibição de registros e tempos
│   ├── utils/
│   │   ├── arquivo.cpp         # Encapsulamento de abertura de arquivos
│   │   ├── arvore.cpp          # Implementação da Árvore B (split, busca binária e liberação)
│   │   ├── criptografia.cpp    # Tabelas de substituição direta O(1) (ASCII offset)
│   │   └── hash.cpp            # Implementação da Tabela Hash com encadeamento externo
│   └── main.cpp                # Ponto de entrada, orquestração e cronometragem
└── makefile                    # Automação da compilação com g++
```

---

## 🚀 8. Como Compilar e Executar

### Pré-requisitos
* Compilador C++ compatível com C++17 (`g++` / MinGW-w64 no Windows).
* `mingw32-make` (para uso do `makefile`).

### Compilação
Na raiz do projeto, utilize o `makefile`:

```bash
mingw32-make
```

Ou compile manualmente via `g++`:

```bash
g++ -Wall -Wextra -std=c++17 -Iinclude src/main.cpp src/io/leitor.cpp src/io/escritor.cpp src/io/tela.cpp src/utils/arquivo.cpp src/utils/arvore.cpp src/utils/hash.cpp src/utils/criptografia.cpp -o ecommerce_indexado.exe
```

### Execução e Menu de Operações
```bash
./ecommerce_indexado.exe
```

1. **`[1]` - Inserir os dados iniciais:** Gera os arquivos binários de **Produtos** e **Compras** (já cifrados) e seus **Índices Parciais**.
2. **`[2]` - Mostrar os dados parcial:** Exibe registros ativos decifrados, intercalando os elos da área de extensão.
3. **`[3]` e `[4]` - Pesquisa Binária Direta:** Busca por `product_id` (`[3]`) ou `numeracao` (`[4]`) diretamente no arquivo.
4. **`[5]` e `[6]` - Pesquisa por Índice Parcial:** Busca usando o índice em disco por `product_id` (`[5]`, com medição de tempo) ou `numeracao` (`[6]`).
5. **`[7]` - Inserir dados:** Insere um novo registro cifrado na área de extensão mantendo a ordenação lógica por elos.
6. **`[8]` e `[9]` - Remover dados:** Realiza exclusão lógica por `product_id` (`[8]`) ou `numeracao` (`[9]`).
7. **`[10]` - Consultar tabela hash (compra):** Constrói o índice Hash em memória, exibe o tempo de criação e permite consultas cronometradas por `numeracao`.
8. **`[11]` - Consultar arvore B (produto):** Constrói a Árvore B em memória, exibe o tempo de criação e permite consultas cronometradas por `product_id`.
9. **`[12]` - Consultar exaustiva:** Realiza busca sequencial cronometrada no arquivo de compras por `numeracao`.
10. **`[0]` - Fechar programa:** Reorganiza fisicamente os arquivos, remove definitivamente os excluídos e reconstrói os índices parciais.