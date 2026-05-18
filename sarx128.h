#ifndef SARX128_H
#define SARX128_H

#include <stdint.h>
#include <stddef.h>

// --- Definisi Internal Sponge ---
#define SARX_STATE_BYTES   32 // 256 bits (b)
#define SARX_RATE_BYTES    16 // 128 bits (r)

typedef struct {
    uint8_t state[SARX_STATE_BYTES];
    int byte_counter;
} SpongeState;

// --- Deklarasi Fungsi Publik ---
void sarx128_keystream(uint8_t *output, size_t output_len, const uint8_t *key, const uint8_t *iv);

// --- Deklarasi Fungsi Internal (agar bisa diakses main.c untuk pengujian) ---
void _initialize_sarx_permutation();
void _sarx_init(SpongeState *s);
void _sarx_absorb(SpongeState *s, const uint8_t *input, size_t input_len);
void _sarx_squeeze(SpongeState *s, uint8_t *output, size_t output_len);

/*
 * CATATAN: _sarx_finalize_absorb (padding 0x80/0x01 ala SHA-3) dihapus
 * karena BUKAN bagian dari spesifikasi SARX-128 (Algorithm 1 di paper).
 * Inisialisasi SARX-128 hanya: absorb K -> permute -> absorb N -> permute.
 */

#endif // SARX128_H