#include "sarx128.h"
#include "speck128.h"
#include <string.h>
#include <stdint.h>

// --- Helper Functions untuk Memory Alignment (tetap static) ---
static uint64_t load64(const uint8_t *x) {
    uint64_t ret = 0;
    for (int i = 0; i < 8; i++) {
        ret |= (uint64_t)x[i] << (i * 8);
    }
    return ret;
}

static void store64(uint8_t *x, uint64_t w) {
    for (int i = 0; i < 8; i++) {
        x[i] = (uint8_t)(w >> (i * 8));
    }
}


// --- Permutasi Internal f_SARX128 (tetap static) ---
static speck128_state speck_st;
static int permutation_initialized = 0;
static void f_SARX128(uint8_t *state); // forward declaration

// Hapus 'static' dari sini
void _initialize_sarx_permutation() {
    if (!permutation_initialized) {
        const uint64_t fixed_key[2] = { 0xf3a9d4c7b16e5082, 0x07c5e9a12d0b3f84 };
        speck128_init(&speck_st, fixed_key);
        permutation_initialized = 1;
    }
}

static void f_SARX128(uint8_t *state) {
    uint64_t s0 = load64(state);
    uint64_t s1 = load64(state + 8);
    uint64_t s2 = load64(state + 16);
    uint64_t s3 = load64(state + 24);

    uint64_t T0[2] = {s0, s1};
    uint64_t T1_in[2] = {s2, s3};

    speck128_encrypt(&speck_st, T0);
    uint64_t T1[2] = {T1_in[0] ^ T0[0], T1_in[1] ^ T0[1]};
    speck128_encrypt(&speck_st, T1);
    
    store64(state,      T1[0]);
    store64(state + 8,  T1[1]);
    store64(state + 16, T0[0]);
    store64(state + 24, T0[1]);
}

// --- Logika Sponge ---

/*
 * Helper internal: XOR satu blok rate ke state lalu jalankan permutasi.
 * Dipanggil setelah byte_counter penuh (== SARX_RATE_BYTES).
 */
static void _sarx_absorb_block(SpongeState *s) {
    f_SARX128(s->state);
    s->byte_counter = 0;
}

void _sarx_init(SpongeState *s) {
    memset(s->state, 0, SARX_STATE_BYTES);
    s->byte_counter = 0;
}

void _sarx_absorb(SpongeState *s, const uint8_t *input, size_t input_len) {
    size_t i = 0;
    while (i < input_len) {
        s->state[s->byte_counter] ^= input[i];
        i++;
        s->byte_counter++;
        if (s->byte_counter == SARX_RATE_BYTES) {
            _sarx_absorb_block(s);
        }
    }
}

void _sarx_squeeze(SpongeState *s, uint8_t *output, size_t output_len) {
    size_t i = 0;
    while (i < output_len) {
        if (s->byte_counter == SARX_RATE_BYTES) {
            f_SARX128(s->state);
            s->byte_counter = 0;
        }
        output[i] = s->state[s->byte_counter];
        i++;
        s->byte_counter++;
    }
}

/*
 * sarx128_keystream — implementasi Algorithm 1 & 2 dari paper.
 *
 * Inisialisasi (Algorithm 1):
 *   S <- 0^256
 *   XOR Key (128-bit) ke rate (S0), apply f_SARX128
 *   XOR Nonce (128-bit) ke rate (S0), apply f_SARX128
 *   -> State siap
 *
 * Pembangkitan Keystream (Algorithm 2):
 *   Z <- Z || rate(S)
 *   S <- f_SARX128(S)
 *   (diulang sampai panjang terpenuhi)
 *
 * CATATAN: Tidak ada padding / finalization step.
 *   _sarx_finalize_absorb (padding SHA-3 style: 0x80/0x01) BUKAN bagian
 *   dari spesifikasi SARX-128 dan tidak boleh dipanggil di sini.
 */
void sarx128_keystream(uint8_t *output, size_t output_len, const uint8_t *key, const uint8_t *iv) {
    SpongeState state;

    _initialize_sarx_permutation();

    /* Algorithm 1, baris 1: S <- 0^256 */
    _sarx_init(&state);

    /*
     * Algorithm 1, baris 5-8 (loop i=0 dan i=1):
     *   Iterasi 0: XOR Key  (M0 = K) ke rate -> permutasi
     *   Iterasi 1: XOR Nonce (M1 = N) ke rate -> permutasi
     *
     * _sarx_absorb memproses 16 byte sekaligus. Setiap kali byte_counter
     * mencapai SARX_RATE_BYTES (16), _sarx_absorb_block dipanggil otomatis
     * yang menjalankan f_SARX128 dan mereset byte_counter ke 0.
     * Key dan Nonce masing-masing tepat 128-bit = SARX_RATE_BYTES, sehingga
     * dua permutasi dipastikan terpicu dengan benar.
     */
    _sarx_absorb(&state, key, SARX_RATE_BYTES);   /* absorb K, lalu permute */
    _sarx_absorb(&state, iv,  SARX_RATE_BYTES);   /* absorb N, lalu permute */

    /* Algorithm 2: squeeze keystream dari ready state */
    _sarx_squeeze(&state, output, output_len);
}