#ifndef SPECK128_H
#define SPECK128_H

#include <stdint.h>

// Nama konstanta disamakan jadi ROUNDS
#define ROUNDS 32

// Struct yang hilang sekarang ditambahkan
typedef struct {
    uint64_t round_keys[ROUNDS];
} speck128_state;

// Deklarasi fungsi disesuaikan dengan implementasi di .c
void speck128_init(speck128_state* state, const uint64_t key[2]);
void speck128_encrypt(const speck128_state* state, uint64_t block[2]);

#endif // SPECK128_H