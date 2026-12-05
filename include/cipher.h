
#ifndef CIPHER_H
#define CIPHER_H

#include <stddef.h>

void caesarEncrypt(
    const char *input,
    char *output,
    size_t capacity,
    int shift
);

void caesarDecrypt(
    const char *input,
    char *output,
    size_t capacity,
    int shift
);

int vigenereEncrypt(
    const char *input,
    char *output,
    size_t capacity,
    const char *key
);

int vigenereDecrypt(
    const char *input,
    char *output,
    size_t capacity,
    const char *key
);

void atbashTransform(
    const char *input,
    char *output,
    size_t capacity
);

#endif
