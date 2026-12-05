# Cipher Lab 🔐

A bilingual (Turkish/English) terminal-based classical cryptography toolkit written in C.

C diliyle geliştirilmiş, Türkçe ve İngilizce destekli terminal tabanlı klasik şifreleme aracı.

## Features | Özellikler

- Caesar Cipher
- Vigenère Cipher
- Atbash Cipher
- Text and file encryption/decryption
- Operation history and statistics
- Turkish and English language support

## Technologies | Teknolojiler

- C
- GCC

## Build & Run | Derleme ve Çalıştırma

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -Iinclude src/main.c src/cipher.c -o CipherLab.exe
./CipherLab.exe
```

## Note | Not

This project is for educational purposes. Classical ciphers are not suitable for real-world security.

Bu proje eğitim amaçlıdır. Klasik şifreleme algoritmaları gerçek güvenlik için uygun değildir.