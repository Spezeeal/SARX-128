#include <stdio.h>
#include <stdint.h>
#include "sarx128.h"

// Fungsi helper untuk print array byte dalam format hex
void print_hex(const char *label, const uint8_t *data, size_t len) {
    printf("%s: ", label);
    for (size_t i = 0; i < len; i++) {
        printf("%02x", (unsigned)data[i]);
    }
    printf("\n");
}

int main() {
    printf("Menjalankan tes SARX-128...\n");

    // Test Vector Sederhana
    const uint8_t key[16] = {
    0x54, 0x68, 0x65, 0x20, 0x71, 0x75, 0x69, 0x63,
    0x6b, 0x20, 0x62, 0x72, 0x6f, 0x77, 0x6e, 0x20
    };
    const uint8_t iv[16] = {
    0x66, 0x6f, 0x78, 0x20, 0x6a, 0x75, 0x6d, 0x70,
    0x73, 0x20, 0x6f, 0x76, 0x65, 0x72, 0x20, 0x74
    };

    // Panjang keystream yang ingin dihasilkan (misal 64 byte)
    const size_t keystream_len = 160; 
    uint8_t keystream_output[keystream_len];

    // Panggil fungsi utama SARX-128
    sarx128_keystream(keystream_output, keystream_len, key, iv);

    // Tampilkan hasilnya
    print_hex("Key       ", key, 16);
    print_hex("IV        ", iv, 16);
    print_hex("Keystream ", keystream_output, keystream_len);

    return 0;
}