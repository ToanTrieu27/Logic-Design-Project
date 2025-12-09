#ifndef ASCON_CRYPTO_H
#define ASCON_CRYPTO_H

#include <Arduino.h>
#include <vector>
#include "ascon.h"

class AsconCrypto {
private:
    uint8_t key[16];
    uint8_t nonce[16];

public:
    // Constructor: Pass Key and Nonce as arrays
    AsconCrypto(const uint8_t* key_in, const uint8_t* nonce_in) {
        memcpy(key, key_in, 16);
        memcpy(nonce, nonce_in, 16);
    }

    // Encrypt a String -> Returns raw bytes (Vector)
    std::vector<uint8_t> encryptString(const String& message, const String& ad = "") {
        size_t mlen = message.length();
        size_t clen = mlen + 16; // Ascon adds 16 bytes for tag
        std::vector<uint8_t> output(clen);
        size_t out_len_written = 0;

        crypto_aead_encrypt(
            output.data(), &out_len_written,
            (const uint8_t*)message.c_str(), mlen,
            (const uint8_t*)ad.c_str(), ad.length(),
            NULL, nonce, key
        );
        
        return output;
    }

    // Decrypt raw bytes -> Returns String (or "AUTH_FAILED" if invalid)
    String decryptData(const std::vector<uint8_t>& ciphertext, const String& ad = "") {
        if (ciphertext.size() < 16) return "AUTH_FAILED";

        size_t clen = ciphertext.size();
        size_t mlen = clen - 16;
        std::vector<uint8_t> plaintext(mlen + 1); // +1 for null terminator
        size_t out_len_written = 0;

        int result = crypto_aead_decrypt(
            plaintext.data(), &out_len_written,
            NULL,
            ciphertext.data(), clen,
            (const uint8_t*)ad.c_str(), ad.length(),
            nonce, key
        );

        if (result == 0) {
            plaintext[out_len_written] = 0; // Null terminate
            return String((char*)plaintext.data());
        }
        return "AUTH_FAILED";
    }
};

#endif