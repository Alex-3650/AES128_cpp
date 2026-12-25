
#ifndef TEXT_CIPHER_H
#define TEXT_CIPHER_H

#include "constants.h"

int textLength(const char* text);

// Return true if the key has exactly KEY_SIZE characters; otherwise set errorMessage.
bool isKeyValid(const char* key, const char*& errorMessage);

// PKCS#7 padding. addPadding returns the padded length; removePadding shrinks length (false if invalid).
int addPadding(const char* message, int messageLength, Byte* padded);
bool removePadding(Byte* data, int& length);

// hex must have room for 2 * length + 1 characters. hexToBytes returns false for invalid hexadecimal.
void bytesToHex(const Byte* bytes, int length, char* hex);
bool hexToBytes(const char* hex, Byte* bytes, int& length);

// Both results are NUL-terminated and need a buffer of LINE_BUFFER_SIZE characters.
// On failure they return false and set errorMessage to a text for the user.
bool encryptText(const char* message, const char* key, char* hexResult, const char*& errorMessage);
bool decryptText(const char* hexCipher, const char* key, char* message, const char*& errorMessage);

#endif
