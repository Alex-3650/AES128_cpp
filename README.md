# AES-128 in C++

A console application that encrypts and decrypts text with AES-128, written from scratch without crypto libraries. A learning project for FMI, Sofia University.

> Educational use only. Do not use it to protect real data.

## Features

- Encrypt and decrypt text with a 16-character key
- Input from the console or a text file
- Ciphertext shown in hex

## How it works

The text is split into 16-byte blocks, and each block goes through 10 rounds.

```mermaid
flowchart LR
    P[Plaintext] --> A[Key XOR] --> R[9 full rounds] --> F[Final round] --> C[Ciphertext]
```

Each round replaces bytes (SubBytes), shifts rows (ShiftRows), mixes columns (MixColumns, skipped in the last round) and XORs a round key (AddRoundKey). Decryption reverses these steps.

## Build and run

```bash
g++ -Wall -Wextra -o aes128 *.cpp
./aes128
```

For file input, put the message (or hex ciphertext) on line 1 and the key on line 2. The result is saved to `result.txt`.

## What I learned

- Bit operations and arithmetic in GF(2^8)
- How a symmetric block cipher works
- Arrays, pointers, functions and files in C++
- Splitting a program into multiple files
