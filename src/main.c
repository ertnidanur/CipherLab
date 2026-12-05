
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

#include "cipher.h"

#define MAX_TEXT 4096
#define MAX_PATH 512
#define MAX_KEY 128
#define HISTORY_SIZE 20

typedef enum
{
    TURKISH = 1,
    ENGLISH = 2
} Language;

typedef struct
{
    char operation[20];
    char algorithm[20];
    size_t characters;
} History;

typedef struct
{
    unsigned long encryptions;
    unsigned long decryptions;
    unsigned long totalCharacters;
} Statistics;

Language currentLanguage = TURKISH;

History history[HISTORY_SIZE];
int historyCount = 0;

Statistics statistics = {0, 0, 0};

/* Language helper */
const char *msg(const char *tr, const char *en)
{
    return currentLanguage == TURKISH ? tr : en;
}

/* Safe string input */
int readLine(const char *prompt, char *buffer, size_t capacity)
{
    size_t length;
    int ch;

    printf("%s", prompt);

    if (fgets(buffer, (int)capacity, stdin) == NULL)
        return 0;

    length = strlen(buffer);

    if (length > 0 && buffer[length - 1] == '\n')
    {
        buffer[length - 1] = '\0';
        return 1;
    }

    if (!feof(stdin))
    {
        ch = getchar();

        if (ch != '\n' && ch != EOF)
        {
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
                /* Discard remaining input */
            }

            return 0;
        }
    }

    return 1;
}

/* Safe integer input */
int readInteger(const char *prompt, int *value)
{
    char buffer[64];
    char *end;
    long number;

    if (!readLine(prompt, buffer, sizeof(buffer)))
        return 0;

    errno = 0;
    number = strtol(buffer, &end, 10);

    while (isspace((unsigned char)*end))
        end++;

    if (buffer[0] == '\0' ||
        *end != '\0' ||
        errno == ERANGE ||
        number < INT_MIN ||
        number > INT_MAX)
    {
        return 0;
    }

    *value = (int)number;

    return 1;
}

/* Display application banner */
void showBanner(void)
{
    printf("\n");
    printf("================================================\n");
    printf("                  CIPHER LAB\n");
    printf("        CLASSICAL CRYPTOGRAPHY TOOLKIT\n");
    printf("================================================\n");
    printf("                  VERSION 1.0.0\n");
    printf("================================================\n");
}

/* Main menu */
void showMainMenu(void)
{
    printf("\n");
    printf("--------------- %s ---------------\n",
           msg("ANA MENU", "MAIN MENU"));

    printf("  [1] %s\n", msg("Metin Sifreleme", "Text Encryption"));
    printf("  [2] %s\n", msg("Metin Cozme", "Text Decryption"));
    printf("  [3] %s\n", msg("Dosya Islemleri", "File Operations"));
    printf("  [4] %s\n", msg("Analiz", "Analysis"));
    printf("  [5] %s\n", msg("Islem Gecmisi", "Operation History"));
    printf("  [6] %s\n", msg("Dil Ayarlari", "Language Settings"));
    printf("  [0] %s\n", msg("Cikis", "Exit"));

    printf("------------------------------------------------\n");
}

/* Select encryption algorithm */
int selectAlgorithm(void)
{
    int choice;

    printf("\n");
    printf("--------------- %s ---------------\n",
           msg("ALGORITMA SECIMI", "ALGORITHM SELECTION"));

    printf("[1] Caesar Cipher\n");
    printf("[2] Vigenere Cipher\n");
    printf("[3] Atbash Cipher\n");

    if (!readInteger(msg("Seciminiz: ", "Your choice: "), &choice))
        return -1;

    if (choice < 1 || choice > 3)
        return -1;

    return choice;
}

/* Get algorithm name */
const char *algorithmName(int algorithm)
{
    switch (algorithm)
    {
        case 1:
            return "Caesar";

        case 2:
            return "Vigenere";

        case 3:
            return "Atbash";

        default:
            return "Unknown";
    }
}

/* Record operations */
void addHistory(const char *operation,
                const char *algorithm,
                size_t characters)
{
    int i;

    if (historyCount == HISTORY_SIZE)
    {
        for (i = 1; i < HISTORY_SIZE; i++)
        {
            history[i - 1] = history[i];
        }

        historyCount--;
    }

    strncpy(history[historyCount].operation,
            operation,
            sizeof(history[historyCount].operation) - 1);

    history[historyCount].operation[
        sizeof(history[historyCount].operation) - 1] = '\0';

    strncpy(history[historyCount].algorithm,
            algorithm,
            sizeof(history[historyCount].algorithm) - 1);

    history[historyCount].algorithm[
        sizeof(history[historyCount].algorithm) - 1] = '\0';

    history[historyCount].characters = characters;

    historyCount++;

    if (strcmp(operation, "Encrypt") == 0)
        statistics.encryptions++;
    else
        statistics.decryptions++;

    statistics.totalCharacters += characters;
}

/* Apply selected cipher */
int transformText(
    const char *input,
    char *output,
    size_t capacity,
    int algorithm,
    int encrypt,
    int shift,
    const char *key)
{
    switch (algorithm)
    {
        case 1:
            if (encrypt)
                caesarEncrypt(input, output, capacity, shift);
            else
                caesarDecrypt(input, output, capacity, shift);

            return 1;

        case 2:
            if (encrypt)
                return vigenereEncrypt(input, output, capacity, key);

            return vigenereDecrypt(input, output, capacity, key);

        case 3:
            atbashTransform(input, output, capacity);
            return 1;

        default:
            return 0;
    }
}

/* Text encryption and decryption */
void textOperation(int encrypt)
{
    char input[MAX_TEXT];
    char output[MAX_TEXT];
    char key[MAX_KEY] = "";

    int algorithm;
    int shift = 0;

    const char *operationName = encrypt ? "Encrypt" : "Decrypt";

    printf("\n================================================\n");
    printf("             %s\n",
           encrypt
           ? msg("METIN SIFRELEME", "TEXT ENCRYPTION")
           : msg("METIN COZME", "TEXT DECRYPTION"));
    printf("================================================\n");

    algorithm = selectAlgorithm();

    if (algorithm == -1)
    {
        printf("%s\n", msg("Gecersiz algoritma secimi.",
                            "Invalid algorithm selection."));
        return;
    }

    if (algorithm == 1)
    {
        if (!readInteger(
                msg("Kaydirma miktari: ", "Shift amount: "),
                &shift))
        {
            printf("%s\n", msg("Gecersiz sayi.",
                                "Invalid number."));
            return;
        }
    }

    if (algorithm == 2)
    {
        if (!readLine(
                msg("Anahtar kelime: ", "Keyword: "),
                key,
                sizeof(key)))
        {
            printf("%s\n", msg("Gecersiz veya uzun giris.",
                                "Invalid or oversized input."));
            return;
        }

        if (key[0] == '\0')
        {
            printf("%s\n", msg("Anahtar bos olamaz.",
                                "Key cannot be empty."));
            return;
        }
    }

    if (!readLine(
            msg("Metni girin: ", "Enter text: "),
            input,
            sizeof(input)))
    {
        printf("%s\n", msg("Metin cok uzun.",
                            "Text is too long."));
        return;
    }

    if (input[0] == '\0')
    {
        printf("%s\n", msg("Metin bos olamaz.",
                            "Text cannot be empty."));
        return;
    }

    if (!transformText(
            input,
            output,
            sizeof(output),
            algorithm,
            encrypt,
            shift,
            key))
    {
        printf("%s\n", msg("Islem basarisiz. Anahtari kontrol edin.",
                            "Operation failed. Check your key."));
        return;
    }

    printf("\n================================================\n");
    printf("%s\n", msg("ISLEM SONUCU", "OPERATION RESULT"));
    printf("================================================\n");

    printf("%s: %s\n",
           msg("Algoritma", "Algorithm"),
           algorithmName(algorithm));

    printf("%s: %s\n",
           msg("Sonuc", "Result"),
           output);

    printf("================================================\n");

    addHistory(operationName,
               algorithmName(algorithm),
               strlen(input));
}

/* Read text file */
int readFileContent(const char *path,
                    char *buffer,
                    size_t capacity,
                    size_t *length)
{
    FILE *file;
    size_t bytesRead;
    int extra;

    file = fopen(path, "rb");

    if (file == NULL)
        return 0;

    bytesRead = fread(buffer, 1, capacity - 1, file);

    if (ferror(file))
    {
        fclose(file);
        return 0;
    }

    extra = fgetc(file);

    if (extra != EOF)
    {
        fclose(file);
        return 0;
    }

    if (memchr(buffer, '\0', bytesRead) != NULL)
    {
        fclose(file);
        return 0;
    }

    if (fclose(file) != 0)
        return 0;

    buffer[bytesRead] = '\0';
    *length = bytesRead;

    return 1;
}

/* Write output file */
int writeFileContent(const char *path,
                     const char *content,
                     size_t length)
{
    FILE *file;
    size_t written;

    file = fopen(path, "wb");

    if (file == NULL)
        return 0;

    written = fwrite(content, 1, length, file);

    if (written != length)
    {
        fclose(file);
        return 0;
    }

    if (fclose(file) != 0)
        return 0;

    return 1;
}

/* File operations */
void fileOperation(void)
{
    char inputPath[MAX_PATH];
    char outputPath[MAX_PATH];

    char input[MAX_TEXT];
    char output[MAX_TEXT];
    char key[MAX_KEY] = "";

    size_t length;

    int operation;
    int algorithm;
    int shift = 0;

    printf("\n================================================\n");
    printf("              %s\n",
           msg("DOSYA ISLEMLERI", "FILE OPERATIONS"));
    printf("================================================\n");

    printf("[1] %s\n", msg("Dosya Sifrele", "Encrypt File"));
    printf("[2] %s\n", msg("Dosya Coz", "Decrypt File"));

    if (!readInteger(msg("Seciminiz: ", "Your choice: "), &operation))
    {
        printf("%s\n", msg("Gecersiz giris.",
                            "Invalid input."));
        return;
    }

    if (operation != 1 && operation != 2)
    {
        printf("%s\n", msg("Gecersiz secim.",
                            "Invalid selection."));
        return;
    }

    algorithm = selectAlgorithm();

    if (algorithm == -1)
    {
        printf("%s\n", msg("Gecersiz algoritma.",
                            "Invalid algorithm."));
        return;
    }

    if (algorithm == 1)
    {
        if (!readInteger(
                msg("Kaydirma miktari: ", "Shift amount: "),
                &shift))
        {
            printf("%s\n", msg("Gecersiz sayi.",
                                "Invalid number."));
            return;
        }
    }

    if (algorithm == 2)
    {
        if (!readLine(
                msg("Anahtar kelime: ", "Keyword: "),
                key,
                sizeof(key)) || key[0] == '\0')
        {
            printf("%s\n", msg("Gecersiz anahtar.",
                                "Invalid key."));
            return;
        }
    }

    if (!readLine(
            msg("Girdi dosyasinin yolu: ", "Input file path: "),
            inputPath,
            sizeof(inputPath)) || inputPath[0] == '\0')
    {
        printf("%s\n", msg("Gecersiz dosya yolu.",
                            "Invalid file path."));
        return;
    }

    if (!readFileContent(
            inputPath,
            input,
            sizeof(input),
            &length))
    {
        printf("%s\n", msg(
            "Dosya okunamadi. Dosyayi, boyutunu ve turunu kontrol edin.",
            "Could not read file. Check its path, size and type."));
        return;
    }

    if (length == 0)
    {
        printf("%s\n", msg("Dosya bos.",
                            "File is empty."));
        return;
    }

    if (!transformText(
            input,
            output,
            sizeof(output),
            algorithm,
            operation == 1,
            shift,
            key))
    {
        printf("%s\n", msg("Donusturme basarisiz.",
                            "Transformation failed."));
        return;
    }

    if (!readLine(
            msg("Cikti dosyasinin yolu: ", "Output file path: "),
            outputPath,
            sizeof(outputPath)) || outputPath[0] == '\0')
    {
        printf("%s\n", msg("Gecersiz cikti yolu.",
                            "Invalid output path."));
        return;
    }

    if (strcmp(inputPath, outputPath) == 0)
    {
        printf("%s\n", msg(
            "Girdi ve cikti dosyasi ayni olamaz.",
            "Input and output paths must be different."));
        return;
    }

    if (!writeFileContent(outputPath, output, length))
    {
        printf("%s\n", msg("Dosya yazilamadi.",
                            "Could not write output file."));
        return;
    }

    printf("\n%s: %s\n",
           msg("Dosya basariyla kaydedildi", "File saved successfully"),
           outputPath);

    addHistory(
        operation == 1 ? "Encrypt" : "Decrypt",
        algorithmName(algorithm),
        length);
}

/* Analysis screen */
void showAnalysis(void)
{
    printf("\n================================================\n");
    printf("                 %s\n",
           msg("ANALIZ", "ANALYSIS"));
    printf("================================================\n");

    printf("%s: %lu\n",
           msg("Sifreleme islemleri", "Encryption operations"),
           statistics.encryptions);

    printf("%s: %lu\n",
           msg("Cozme islemleri", "Decryption operations"),
           statistics.decryptions);

    printf("%s: %lu\n",
           msg("Toplam islenen karakter",
              "Total processed characters"),
           statistics.totalCharacters);

    printf("%s: %d / %d\n",
           msg("Gecmis kayitlari", "History records"),
           historyCount,
           HISTORY_SIZE);

    printf("================================================\n");
}

/* Operation history */
void showHistory(void)
{
    int i;

    printf("\n================================================\n");
    printf("              %s\n",
           msg("ISLEM GECMISI", "OPERATION HISTORY"));
    printf("================================================\n");

    if (historyCount == 0)
    {
        printf("%s\n",
               msg("Henuz islem yapilmadi.",
                   "No operations have been performed yet."));
        return;
    }

    for (i = historyCount - 1; i >= 0; i--)
    {
        printf("\n%d. %s | %s | %lu %s\n",
               historyCount - i,
               history[i].operation,
               history[i].algorithm,
               (unsigned long)history[i].characters,
               msg("karakter", "characters"));
    }

    printf("\n================================================\n");
}

/* Language selection */
void selectLanguage(void)
{
    int choice;

    printf("\n");
    printf("========================================\n");
    printf("             LANGUAGE / DIL\n");
    printf("========================================\n");

    printf("[1] Turkce\n");
    printf("[2] English\n");

    if (!readInteger("Your choice / Seciminiz: ", &choice))
    {
        printf("Invalid input / Gecersiz giris.\n");
        return;
    }

    if (choice == 1)
    {
        currentLanguage = TURKISH;
        printf("Dil Turkce olarak ayarlandi.\n");
    }
    else if (choice == 2)
    {
        currentLanguage = ENGLISH;
        printf("Language changed to English.\n");
    }
    else
    {
        printf("Invalid selection / Gecersiz secim.\n");
    }
}

/* Main application */
int main(void)
{
    int choice;

    showBanner();

    while (1)
    {
        showMainMenu();

        if (!readInteger(
                msg("Seciminiz: ", "Your choice: "),
                &choice))
        {
            printf("%s\n",
                   msg("Hatali giris! Bir sayi girin.",
                       "Invalid input! Enter a number."));
            continue;
        }

        switch (choice)
        {
            case 1:
                textOperation(1);
                break;

            case 2:
                textOperation(0);
                break;

            case 3:
                fileOperation();
                break;

            case 4:
                showAnalysis();
                break;

            case 5:
                showHistory();
                break;

            case 6:
                selectLanguage();
                break;

            case 0:
                printf("\n%s\n",
                       msg("Cipher Lab kullanildigi icin tesekkurler!",
                           "Thank you for using Cipher Lab!"));
                return 0;

            default:
                printf("%s\n",
                       msg("Gecersiz secim. Tekrar deneyin.",
                           "Invalid selection. Try again."));
                break;
        }
    }
}
