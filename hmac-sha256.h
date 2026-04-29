#ifndef CRYPTO_HMAC_SHA256_H
#define CRYPTO_HMAC_SHA256_H

#include <stddef.h>
#include <stdint.h>

void hmac_sha256(uint8_t out[32], const uint8_t *data, size_t data_len,
		 const uint8_t *key, size_t key_len);

#endif
