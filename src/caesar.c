
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#include "caesar.h"

void caesarSifrele(const char *metin, char *sonuc, int kaydirma)
{
    int i;

    kaydirma = ((kaydirma % 26) + 26) % 26;

    for (i = 0; metin[i] != '\0'; i++)
    {
        char karakter = metin[i];

        if (isupper((unsigned char)karakter))
        {
            sonuc[i] = (char)(((karakter - 'A' + kaydirma) % 26) + 'A');
        }
        else if (islower((unsigned char)karakter))
        {
            sonuc[i] = (char)(((karakter - 'a' + kaydirma) % 26) + 'a');
        }
        else
        {
            sonuc[i] = karakter;
        }
    }

    sonuc[i] = '\0';
}

void caesarCoz(const char *metin, char *sonuc, int kaydirma)
{
    caesarSifrele(metin, sonuc, -kaydirma);
}
