// include/ascon.h
#ifndef ASCON_H
#define ASCON_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#ifdef __cplusplus
extern "C" {
#endif

// ONLY declarations go here. No code bodies!
int crypto_aead_encrypt(uint8_t *c, size_t *clen,
                        const uint8_t *m, size_t mlen,
                        const uint8_t *ad, size_t adlen,
                        const uint8_t *nsec,
                        const uint8_t *npub,
                        const uint8_t *k);

int crypto_aead_decrypt(uint8_t *m, size_t *mlen,
                        uint8_t *nsec,
                        const uint8_t *c, size_t clen,
                        const uint8_t *ad, size_t adlen,
                        const uint8_t *npub,
                        const uint8_t *k);

#ifdef __cplusplus
}
#endif

#endif