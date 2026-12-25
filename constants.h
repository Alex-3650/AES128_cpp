

#ifndef CONSTANTS_H
#define CONSTANTS_H

typedef unsigned char Byte;

// AES-128 dimensions
const int BLOCK_SIZE = 16;
const int KEY_SIZE = 16;
const int NUM_ROUNDS = 10;
const int ROUND_KEYS_SIZE = BLOCK_SIZE * (NUM_ROUNDS + 1);
const int STATE_DIM = 4;
const int WORD_SIZE = 4;
const int KEY_WORDS = ROUND_KEYS_SIZE / WORD_SIZE;
const int WORDS_PER_ROUND_KEY = BLOCK_SIZE / WORD_SIZE;
const int BYTE_VALUES = 256;

// Arithmetic in GF(2^8)
const Byte HIGH_BIT_MASK = 0x80;
const Byte LOWEST_BIT_MASK = 0x01;
const Byte REDUCTION_POLYNOMIAL = 0x1B;
const Byte FIRST_ROUND_CONSTANT = 0x01;

const Byte MIX_MATRIX[STATE_DIM][STATE_DIM] = {
    {0x02, 0x03, 0x01, 0x01},
    {0x01, 0x02, 0x03, 0x01},
    {0x01, 0x01, 0x02, 0x03},
    {0x03, 0x01, 0x01, 0x02}
};

const Byte INV_MIX_MATRIX[STATE_DIM][STATE_DIM] = {
    {0x0E, 0x0B, 0x0D, 0x09},
    {0x09, 0x0E, 0x0B, 0x0D},
    {0x0D, 0x09, 0x0E, 0x0B},
    {0x0B, 0x0D, 0x09, 0x0E}
};

// Text and buffer limits
const int MAX_MESSAGE_LENGTH = 1000;
const int MAX_PADDED_LENGTH = MAX_MESSAGE_LENGTH + BLOCK_SIZE;
const int HEX_DIGITS_PER_BYTE = 2;
const int MAX_HEX_LENGTH = MAX_PADDED_LENGTH * HEX_DIGITS_PER_BYTE;
// One extra character so that a line that is too long is detected instead of silently cut.
const int LINE_BUFFER_SIZE = MAX_HEX_LENGTH + 2;

// Hexadecimal conversion
const char HEX_DIGITS[] = "0123456789abcdef";
const int NIBBLE_BITS = 4;
const Byte NIBBLE_MASK = 0x0F;
const int FIRST_LETTER_VALUE = 10;

const char RESULT_FILE_NAME[] = "result.txt";

#endif
