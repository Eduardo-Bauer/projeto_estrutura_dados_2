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
    if (uc < ' ' || uc > 'z') {
        return c;
    }
    return tabela[uc - ' '];
}

void cifrarTexto(char *texto) {
    if (texto == NULL) {
        return;
    }

    for (int i = 0; texto[i] != '\0'; i++) {
        texto[i] = substituirCaractere(texto[i], TABELA_CIFRAR);
    }
}

void decifrarTexto(char *texto) {
    if (texto == NULL) {
        return;
    }

    for (int i = 0; texto[i] != '\0'; i++) {
        texto[i] = substituirCaractere(texto[i], TABELA_DECIFRAR);
    }
}

void cifrarRegistro(ESTRUTURA_COMPRA *registro) {
    if (registro == NULL) {
        return;
    }

    cifrarTexto(registro->brand);
    cifrarTexto(registro->category_code);
}

void decifrarRegistro(ESTRUTURA_COMPRA *registro) {
    if (registro == NULL) {
        return;
    }

    decifrarTexto(registro->brand);
    decifrarTexto(registro->category_code);
}

void cifrarRegistro(ESTRUTURA_PRODUTO *registro) {
    if (registro == NULL) {
        return;
    }

    cifrarTexto(registro->brand);
    cifrarTexto(registro->category_code);
}

void decifrarRegistro(ESTRUTURA_PRODUTO *registro) {
    if (registro == NULL) {
        return;
    }

    decifrarTexto(registro->brand);
    decifrarTexto(registro->category_code);
}
