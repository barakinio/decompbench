#ifndef CRYPT_CORE_H
#define CRYPT_CORE_H

#include <stdint.h>

/* 127-bit unsigned integer as four little-endian 32-bit limbs. */
typedef struct {
    uint32_t w[4];
} crypt_u128;

/* Block cipher: 16-round Feistel network on a 64-bit block. */
uint64_t crypt_block_encrypt(uint64_t key, uint64_t in);
uint64_t crypt_block_decrypt(uint64_t key, uint64_t in);

/* Modular exponentiation modulo 2^127 - 1. */
void crypt_powmod(const crypt_u128 *base, const crypt_u128 *exp, crypt_u128 *out);

/* Parse hex (1..32 digits) into a value < 2^127. Returns 1 on success. */
int  crypt_u128_from_hex(const char *hex, crypt_u128 *out);
/* Write lowercase hex without leading zeros (output buffer >= 33 bytes). */
void crypt_u128_to_hex(const crypt_u128 *v, char *out);

#endif
