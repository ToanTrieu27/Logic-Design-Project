/*
 * Ascon-AEAD128 — NIST SP 800-232 Compliant
 * Full compact reference-style implementation.
 *
 * Ready for ESP32 / embedded / Linux.
 *
 * STATE = 320 bits = 5 × 64-bit words
 * rate = 16 bytes
 * a = 12 rounds (outer permutation)
 * b = 8 rounds  (inner permutation)
 */

#include "ascon.h"

/* ---------------- PARAMETERS ---------------- */

#define ASCON_KEYBYTES    16
#define ASCON_NONCEBYTES  16
#define ASCON_TAGBYTES    16
#define ASCON_RATE        16     /* 16-byte rate for AEAD128 */
#define ASCON_A_ROUNDS    12
#define ASCON_B_ROUNDS     8

/* NIST SP 800-232 IV (64-bit big-endian) */
#define ASCON_IV 0x00001000808c0001ULL

/* Round constants for p[12] */
static const uint8_t RC[12] = {
    0xf0,0xe1,0xd2,0xc3,0xb4,0xa5,
    0x96,0x87,0x78,0x69,0x5a,0x4b
};

/* ---------------- UTILITIES ---------------- */

static uint64_t load64_le(const uint8_t *p) {
    uint64_t x = 0;
    for (int i = 0; i < 8; i++)
        x |= (uint64_t)p[i] << (8 * i);
    return x;
}

static void store64_le(uint8_t *p, uint64_t x) {
    for (int i = 0; i < 8; i++)
        p[i] = x >> (8 * i);
}

static inline uint64_t rotr64(uint64_t x, int n) {
    return (x >> n) | (x << (64 - n));
}

static void pad(uint8_t *block, size_t len) {
    block[len] = 0x80;
    for (size_t i = len + 1; i < ASCON_RATE; i++)
        block[i] = 0x00;
}

static int ct_memcmp(const uint8_t *a, const uint8_t *b, size_t n) {
    uint8_t diff = 0;
    for (size_t i = 0; i < n; i++)
        diff |= a[i] ^ b[i];
    return diff ? -1 : 0;
}

/* ---------------- PERMUTATION ---------------- */

static void ascon_permute(uint64_t s[5], int rounds) {
    for (int i = 12 - rounds; i < 12; i++) {

        /* add round constant to x2 */
        s[2] ^= (uint64_t)RC[i] << 56;

        /* substitution layer */
        s[0] ^= s[4];  s[4] ^= s[3];  s[2] ^= s[1];
        uint64_t t0 = ~s[0] & s[1];
        uint64_t t1 = ~s[1] & s[2];
        uint64_t t2 = ~s[2] & s[3];
        uint64_t t3 = ~s[3] & s[4];
        uint64_t t4 = ~s[4] & s[0];
        s[0] ^= t1; s[1] ^= t2; s[2] ^= t3; s[3] ^= t4; s[4] ^= t0;
        s[1] ^= s[0]; s[0] ^= s[4]; s[3] ^= s[2]; s[2] = ~s[2];

        /* diffusion layer */
        s[0] ^= rotr64(s[0], 19) ^ rotr64(s[0], 28);
        s[1] ^= rotr64(s[1], 61) ^ rotr64(s[1], 39);
        s[2] ^= rotr64(s[2], 1 ) ^ rotr64(s[2], 6 );
        s[3] ^= rotr64(s[3], 10) ^ rotr64(s[3], 17);
        s[4] ^= rotr64(s[4], 7 ) ^ rotr64(s[4], 41);
    }
}

/* ---------------- INITIALIZATION ---------------- */

static void ascon_init(uint64_t s[5],
                       const uint8_t *k, const uint8_t *n)
{
    s[0] = ASCON_IV;
    s[1] = load64_le(k);
    s[2] = load64_le(k + 8);
    s[3] = load64_le(n);
    s[4] = load64_le(n + 8);

    ascon_permute(s, ASCON_A_ROUNDS);

    s[3] ^= load64_le(k);
    s[4] ^= load64_le(k + 8);
}

/* ---------------- ASSOC DATA ---------------- */

static void ascon_absorb_ad(uint64_t s[5], const uint8_t *ad, size_t adlen) {
    uint8_t block[ASCON_RATE];

    while (adlen >= ASCON_RATE) {
        s[0] ^= load64_le(ad);
        s[1] ^= load64_le(ad + 8);
        ascon_permute(s, ASCON_B_ROUNDS);
        ad += ASCON_RATE;
        adlen -= ASCON_RATE;
    }

    if (adlen) {
        memset(block, 0, ASCON_RATE);
        memcpy(block, ad, adlen);
        pad(block, adlen);
        s[0] ^= load64_le(block);
        s[1] ^= load64_le(block + 8);
        ascon_permute(s, ASCON_B_ROUNDS);
    }

    /* domain separation */
    s[4] ^= 1;
}

/* ---------------- ENCRYPT ---------------- */

static void ascon_encrypt_msg(uint64_t s[5],
                              uint8_t *c, const uint8_t *m, size_t mlen)
{
    uint8_t block[ASCON_RATE];

    while (mlen >= ASCON_RATE) {
        s[0] ^= load64_le(m);
        s[1] ^= load64_le(m + 8);

        store64_le(c, s[0]);
        store64_le(c + 8, s[1]);

        ascon_permute(s, ASCON_B_ROUNDS);

        m += ASCON_RATE;
        c += ASCON_RATE;
        mlen -= ASCON_RATE;
    }

    if (mlen) {
        memset(block, 0, ASCON_RATE);
        memcpy(block, m, mlen);
        pad(block, mlen);

        s[0] ^= load64_le(block);
        s[1] ^= load64_le(block + 8);

        uint8_t tmp[ASCON_RATE];
        store64_le(tmp, s[0]);
        store64_le(tmp + 8, s[1]);
        memcpy(c, tmp, mlen);
    }
}

/* ---------------- DECRYPT ---------------- */

static void ascon_decrypt_msg(uint64_t s[5],
                              uint8_t *m, const uint8_t *c, size_t clen)
{
    uint8_t block[ASCON_RATE];

    while (clen >= ASCON_RATE) {
        uint64_t c0 = load64_le(c);
        uint64_t c1 = load64_le(c + 8);

        store64_le(m,     s[0] ^ c0);
        store64_le(m + 8, s[1] ^ c1);

        s[0] = c0;
        s[1] = c1;

        ascon_permute(s, ASCON_B_ROUNDS);

        c += ASCON_RATE;
        m += ASCON_RATE;
        clen -= ASCON_RATE;
    }

        if (clen) {
        uint8_t tmp[ASCON_RATE];
        store64_le(tmp,     s[0]);
        store64_le(tmp + 8, s[1]);

        /* recover plaintext and absorb it exactly like encryption */
        for (size_t i = 0; i < clen; i++) {
            m[i] = tmp[i] ^ c[i];  /* plaintext */
            tmp[i] = c[i];         /* state bytes become ciphertext */
        }

        /* apply padding to state */
        tmp[clen] ^= 0x80;

        /* write back state */
        s[0] = load64_le(tmp);
        s[1] = load64_le(tmp + 8);
    }
}

/* ---------------- FINALIZATION ---------------- */

static void ascon_finalize(uint64_t s[5],
                           const uint8_t *k, uint8_t tag[16])
{
    s[2] ^= load64_le(k);
    s[3] ^= load64_le(k + 8);

    ascon_permute(s, ASCON_A_ROUNDS);

    s[3] ^= load64_le(k);
    s[4] ^= load64_le(k + 8);

    store64_le(tag,     s[3]);
    store64_le(tag + 8, s[4]);
}

/* ---------------- PUBLIC API ---------------- */

int crypto_aead_encrypt(uint8_t *c, size_t *clen,
                        const uint8_t *m, size_t mlen,
                        const uint8_t *ad, size_t adlen,
                        const uint8_t *nsec,
                        const uint8_t *npub,
                        const uint8_t *k)
{
    (void)nsec;

    uint64_t s[5];
    uint8_t tag[16];

    ascon_init(s, k, npub);
    ascon_absorb_ad(s, ad, adlen);
    ascon_encrypt_msg(s, c, m, mlen);
    ascon_finalize(s, k, tag);

    memcpy(c + mlen, tag, 16);
    *clen = mlen + 16;

    return 0;
}

int crypto_aead_decrypt(uint8_t *m, size_t *mlen,
                        uint8_t *nsec,
                        const uint8_t *c, size_t clen,
                        const uint8_t *ad, size_t adlen,
                        const uint8_t *npub,
                        const uint8_t *k)
{
    (void)nsec;

    if (clen < 16)
        return -1;

    size_t ctext_len = clen - 16;
    const uint8_t *tag_in = c + ctext_len;

    uint64_t s[5];
    uint8_t tag_calc[16];

    ascon_init(s, k, npub);
    ascon_absorb_ad(s, ad, adlen);
    ascon_decrypt_msg(s, m, c, ctext_len);
    ascon_finalize(s, k, tag_calc);

    if (ct_memcmp(tag_calc, tag_in, 16) != 0) {
        memset(m, 0, ctext_len);
        return -1;
    }

    *mlen = ctext_len;
    return 0;
}
