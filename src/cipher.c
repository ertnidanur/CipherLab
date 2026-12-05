
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "cipher.h"

/* Caesar Encryption */
void caesarEncrypt(
    const char *input,
    char *output,
    size_t capacity,
    int shift)
{
    size_t i;
    size_t length;

    if (input == NULL || output == NULL || capacity == 0)
        return;

    length = strlen(input);

    if (length >= capacity)
        return;

    shift = ((shift % 26) + 26) % 26;

    for (i = 0; i < length; i++)
    {
        unsigned char ch = (unsigned char)input[i];

        if (isupper(ch))
        {
            output[i] = (char)(
                ((ch - 'A' + shift) % 26) + 'A'
            );
        }
        else if (islower(ch))
        {
            output[i] = (char)(
                ((ch - 'a' + shift) % 26) + 'a'
            );
        }
        else
        {
            output[i] = (char)ch;
        }
    }

    output[i] = '\0';
}

void caesarDecrypt(
    const char *input,
    char *output,
    size_t capacity,
    int shift)
{
    shift = ((shift % 26) + 26) % 26;

    caesarEncrypt(input, output, capacity, 26 - shift);
}

int vigenereEncrypt(
    const char *input,
    char *output,
    size_t capacity,
    const char *key)
{
    size_t i;
    size_t keyIndex = 0;
    size_t keyLength;
    size_t inputLength;

    if (input == NULL || output == NULL || key == NULL)
        return 0;

    keyLength = strlen(key);
    inputLength = strlen(input);

    if (keyLength == 0 || inputLength >= capacity)
        return 0;

    for (i = 0; i < keyLength; i++)
    {
        if (!isalpha((unsigned char)key[i]) ||
            (unsigned char)key[i] >= 128)
        {
            return 0;
        }
    }

    for (i = 0; i < inputLength; i++)
    {
        unsigned char ch = (unsigned char)input[i];

        if (isupper(ch))
        {
            int shift = toupper((unsigned char)key[keyIndex % keyLength]) - 'A';

            output[i] = (char)(
                ((ch - 'A' + shift) % 26) + 'A'
            );

            keyIndex++;
        }
        else if (islower(ch))
        {
            int shift = toupper((unsigned char)key[keyIndex % keyLength]) - 'A';

            output[i] = (char)(
                ((ch - 'a' + shift) % 26) + 'a'
            );

            keyIndex++;
        }
        else
        {
            output[i] = (char)ch;
        }
    }

    output[i] = '\0';

    return 1;
}

/* Vigenere Decryption */
int vigenereDecrypt(
    const char *input,
    char *output,
    size_t capacity,
    const char *key)
{
    size_t i;
    size_t keyIndex = 0;
    size_t keyLength;
    size_t inputLength;

    if (input == NULL || output == NULL || key == NULL)
        return 0;

    keyLength = strlen(key);
    inputLength = strlen(input);

    if (keyLength == 0 || inputLength >= capacity)
        return 0;

    for (i = 0; i < keyLength; i++)
    {
        if (!isalpha((unsigned char)key[i]) ||
            (unsigned char)key[i] >= 128)
        {
            return 0;
        }
    }

    for (i = 0; i < inputLength; i++)
    {
        unsigned char ch = (unsigned char)input[i];

        if (isupper(ch))
        {
            int shift = toupper((unsigned char)key[keyIndex % keyLength]) - 'A';

            output[i] = (char)(
                ((ch - 'A' - shift + 26) % 26) + 'A'
            );

            keyIndex++;
        }
        else if (islower(ch))
        {
            int shift = toupper((unsigned char)key[keyIndex % keyLength]) - 'A';

            output[i] = (char)(
                ((ch - 'a' - shift + 26) % 26) + 'a'
            );

            keyIndex++;
        }
        else
        {
            output[i] = (char)ch;
        }
    }

    output[i] = '\0';

    return 1;
}

/* Atbash Encryption / Decryption */
void atbashTransform(
    const char *input,
    char *output,
    size_t capacity)
{
    size_t i;
    size_t length;

    if (input == NULL || output == NULL || capacity == 0)
        return;

    length = strlen(input);

    if (length >= capacity)
        return;

    for (i = 0; i < length; i++)
    {
        unsigned char ch = (unsigned char)input[i];

        if (isupper(ch))
        {
            output[i] = (char)('Z' - (ch - 'A'));
        }
        else if (islower(ch))
        {
            output[i] = (char)('z' - (ch - 'a'));
        }
        else
        {
            output[i] = (char)ch;
        }
    }

    output[i] = '\0';
}
