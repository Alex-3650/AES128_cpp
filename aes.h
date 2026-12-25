

#ifndef AES_H
#define AES_H

#include "constants.h"

// Expands the 16-byte key into ROUND_KEYS_SIZE bytes (11 round keys of 16 bytes).
void keyExpansion(const Byte* key, Byte* roundKeys);

// Encrypts / decrypts exactly one block of BLOCK_SIZE bytes.
void encryptBlock(const Byte* input, Byte* output, const Byte* roundKeys);
void decryptBlock(const Byte* input, Byte* output, const Byte* roundKeys);

#endif
