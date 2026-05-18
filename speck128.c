#include "speck128.h"

// Parameter rotasi untuk Speck128
#define ALPHA 8
#define BETA 3

// Fungsi helper statis (hanya terlihat di file ini)
static inline uint64_t rotr(uint64_t x, int r) {
    return (x >> r) | (x << (64 - r));
}

static inline uint64_t rotl(uint64_t x, int r) {
    return (x << r) | (x >> (64 - r));
}

// Satu putaran enkripsi Speck
static void speck_round(uint64_t* x, uint64_t* y, uint64_t k) {
    *x = rotr(*x, ALPHA);
    *x += *y;
    *x ^= k;
    *y = rotl(*y, BETA);
    *y ^= *x;
}

// Implementasi dari speck128_init
void speck128_init(speck128_state* state, const uint64_t key[2]) {
    uint64_t b = key[1];
    uint64_t a = key[0];

    state->round_keys[0] = a;
    // Menggunakan ROUNDS yang sudah didefinisikan di header
    for (int i = 0; i < ROUNDS - 1; ++i) {
        speck_round(&b, &a, i);
        state->round_keys[i + 1] = a;
    }
}

// Implementasi dari speck128_encrypt
void speck128_encrypt(const speck128_state* state, uint64_t block[2]) {
    uint64_t x = block[0];
    uint64_t y = block[1];

    for (int i = 0; i < ROUNDS; ++i) {
        speck_round(&x, &y, state->round_keys[i]);
    }

    block[0] = x;
    block[1] = y;
}