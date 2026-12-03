#include <stdio.h>
#include "utils/criptografia.h"

/* Tabelas de substituicao cobrindo ASCII 32 (' ') a 122 ('z') */
static const char TABELA_CIFRAR[92] =
    ".!\"#$%&'()*+,_-/"
    "7418529630"
    ":;<=>?@"
    "QWERTYUIOPASDFGHJKLZXCVBNM"
    "[\\]^ `"
    "qwertyuiopasdfghjklzxcvbnm";

static const char TABELA_DECIFRAR[92] =
    "_!\"#$%&'()*+,. /"
    "9258147036"
    ":;<=>?@"
    "KXVMCNOPHQRSZYIJADLEGWBUFT"
    "[\\]^-`"
    "kxvmcnophqrszyijadlegwbuft";

static char substituirCaractere(char c, const char *tabela) {
    unsigned char uc = (unsigned char)c;
    
    /* Se o valor não estiver mapeado nas tabelas é retornado o proprio valor */
    if (uc < ' ' || uc > 'z') {
        return c;
    }
    /* Retorna o valor que está na tabela em [valor ascii - 32] */
    return tabela[uc - ' '];
}

void cifrarTexto(char *texto) {
    if (texto == NULL) {
        return;
    }

    /* 1. Para cada caractere do texto é criptografado o seu valor */
    for (int i = 0; texto[i] != '\0'; i++) {
        texto[i] = substituirCaractere(texto[i], TABELA_CIFRAR);
    }
}

void decifrarTexto(char *texto) {
    if (texto == NULL) {
        return;
    }

     /* 1. Para cada caractere do texto é descriptografado para seu caractere original */
    for (int i = 0; texto[i] != '\0'; i++) {
        texto[i] = substituirCaractere(texto[i], TABELA_DECIFRAR);
    }
}

void cifrarRegistro(ESTRUTURA_COMPRA *registro) {
    if (registro == NULL) {
        return;
    }

    /* É cifrado apenas os campos brand e category_code */
    cifrarTexto(registro->brand);
    cifrarTexto(registro->category_code);
}

void decifrarRegistro(ESTRUTURA_COMPRA *registro) {
    if (registro == NULL) {
        return;
    }

    /* É decifrado apenas os campos brand e category_code */
    decifrarTexto(registro->brand);
    decifrarTexto(registro->category_code);
}

void cifrarRegistro(ESTRUTURA_PRODUTO *registro) {
    if (registro == NULL) {
        return;
    }

    /* É cifrado apenas os campos brand e category_code */
    cifrarTexto(registro->brand);
    cifrarTexto(registro->category_code);
}

void decifrarRegistro(ESTRUTURA_PRODUTO *registro) {
    if (registro == NULL) {
        return;
    }

    /* É decifrado apenas os campos brand e category_code */
    decifrarTexto(registro->brand);
    decifrarTexto(registro->category_code);
}
