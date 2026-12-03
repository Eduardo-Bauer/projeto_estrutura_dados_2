#include <stddef.h>
#include "utils/criptografia.h"

/* Tabela de substituicao monoalfabetica (66 caracteres, correspondencia 1-para-1) */
static const char ALFABETO_ORIGINAL[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._- ";
static const char ALFABETO_CIFRADO[]  = "qwertyuiopasdfghjklzxcvbnmQWERTYUIOPASDFGHJKLZXCVBNM7418529630- _.";

static char substituirCaractere(char c, const char *origem, const char *destino) {
    for (int i = 0; origem[i] != '\0'; i++) {
        if (origem[i] == c) {
            return destino[i];
        }
    }
    return c;
}

void cifrarTexto(char *texto) {
    if (texto == NULL) {
        return;
    }

    for (int i = 0; texto[i] != '\0'; i++) {
        texto[i] = substituirCaractere(texto[i], ALFABETO_ORIGINAL, ALFABETO_CIFRADO);
    }
}

void decifrarTexto(char *texto) {
    if (texto == NULL) {
        return;
    }

    for (int i = 0; texto[i] != '\0'; i++) {
        texto[i] = substituirCaractere(texto[i], ALFABETO_CIFRADO, ALFABETO_ORIGINAL);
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
