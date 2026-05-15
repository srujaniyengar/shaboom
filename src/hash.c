#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "hash.h"

#define SHA256_BLOCK_SIZE 64
#define SHA256_DIGEST_SIZE 32

typedef struct {
	uint32_t h[8];
	uint64_t bit_length;
	uint8_t buffer[SHA256_BLOCK_SIZE];
	size_t buffer_len;
} sha256_ctx;

static const uint32_t K[64] = {
	0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
	0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
	0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
	0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
	0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
	0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
	0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
	0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
};

static uint32_t rotr32(uint32_t n, uint32_t b) {
	return (n >> b) | (n << (32 - b));
}

static void sha256_process_block(sha256_ctx *ctx, const uint8_t *block) {
	uint32_t w[64];
	for (int i = 0; i < 16; i++) {
		w[i] = ((uint32_t)block[i * 4] << 24) | ((uint32_t)block[i * 4 + 1] << 16) |
		       ((uint32_t)block[i * 4 + 2] << 8) | (uint32_t)block[i * 4 + 3];
	}
	for (int i = 16; i < 64; i++) {
		uint32_t s0 = rotr32(w[i - 15], 7) ^ rotr32(w[i - 15], 18) ^ (w[i - 15] >> 3);
		uint32_t s1 = rotr32(w[i - 2], 17) ^ rotr32(w[i - 2], 19) ^ (w[i - 2] >> 10);
		w[i] = w[i - 16] + s0 + w[i - 7] + s1;
	}

	uint32_t a = ctx->h[0];
	uint32_t b = ctx->h[1];
	uint32_t c = ctx->h[2];
	uint32_t d = ctx->h[3];
	uint32_t e = ctx->h[4];
	uint32_t f = ctx->h[5];
	uint32_t g = ctx->h[6];
	uint32_t h = ctx->h[7];

	for (int i = 0; i < 64; i++) {
		uint32_t S1 = rotr32(e, 6) ^ rotr32(e, 11) ^ rotr32(e, 25);
		uint32_t ch = (e & f) ^ ((~e) & g);
		uint32_t temp1 = h + S1 + ch + K[i] + w[i];
		uint32_t S0 = rotr32(a, 2) ^ rotr32(a, 13) ^ rotr32(a, 22);
		uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
		uint32_t temp2 = S0 + maj;

		h = g;
		g = f;
		f = e;
		e = d + temp1;
		d = c;
		c = b;
		b = a;
		a = temp1 + temp2;
	}

	ctx->h[0] += a;
	ctx->h[1] += b;
	ctx->h[2] += c;
	ctx->h[3] += d;
	ctx->h[4] += e;
	ctx->h[5] += f;
	ctx->h[6] += g;
	ctx->h[7] += h;
}

static void sha256_init(sha256_ctx *ctx) {
	ctx->h[0] = 0x6a09e667;
	ctx->h[1] = 0xbb67ae85;
	ctx->h[2] = 0x3c6ef372;
	ctx->h[3] = 0xa54ff53a;
	ctx->h[4] = 0x510e527f;
	ctx->h[5] = 0x9b05688c;
	ctx->h[6] = 0x1f83d9ab;
	ctx->h[7] = 0x5be0cd19;
	ctx->bit_length = 0;
	ctx->buffer_len = 0;
}

static void sha256_update(sha256_ctx *ctx, const uint8_t *data, size_t len) {
	for (size_t i = 0; i < len; i++) {
		ctx->buffer[ctx->buffer_len++] = data[i];
		if (ctx->buffer_len == SHA256_BLOCK_SIZE) {
			sha256_process_block(ctx, ctx->buffer);
			ctx->buffer_len = 0;
		}
	}
	ctx->bit_length += len * 8;
}

static void sha256_finalize(sha256_ctx *ctx, uint8_t *digest) {
	uint64_t final_bit_length = ctx->bit_length;

	// Append 0x80 byte
	ctx->buffer[ctx->buffer_len++] = 0x80;

	// Append zeros until we reach 56 bytes mod 64
	while ((ctx->buffer_len % SHA256_BLOCK_SIZE) != 56) {
		ctx->buffer[ctx->buffer_len++] = 0x00;
	}

	// Append length as big-endian 64-bit
	for (int i = 0; i < 8; i++) {
		ctx->buffer[ctx->buffer_len++] = (final_bit_length >> (56 - i * 8)) & 0xff;
	}

	// Process the final block(s)
	for (size_t i = 0; i < ctx->buffer_len; i += SHA256_BLOCK_SIZE) {
		sha256_process_block(ctx, ctx->buffer + i);
	}

	// Output digest
	for (int i = 0; i < 8; i++) {
		uint32_t h = ctx->h[i];
		digest[i * 4] = (h >> 24) & 0xff;
		digest[i * 4 + 1] = (h >> 16) & 0xff;
		digest[i * 4 + 2] = (h >> 8) & 0xff;
		digest[i * 4 + 3] = h & 0xff;
	}
}

void hash_bytes(const uint8_t *data, size_t len, uint8_t *digest) {
	sha256_ctx ctx;
	sha256_init(&ctx);
	sha256_update(&ctx, data, len);
	sha256_finalize(&ctx, digest);
}

int hash_file(const char *filepath) {
	FILE *f = fopen(filepath, "rb");
	if (!f) {
		perror("Error opening file");
		return 3;
	}

	sha256_ctx ctx;
	sha256_init(&ctx);

	uint8_t buf[4096];
	size_t n;
	while ((n = fread(buf, 1, sizeof(buf), f)) > 0) {
		sha256_update(&ctx, buf, n);
	}

	if (ferror(f)) {
		perror("Error reading file");
		fclose(f);
		return 3;
	}

	fclose(f);

	uint8_t digest[SHA256_DIGEST_SIZE];
	sha256_finalize(&ctx, digest);

	for (int i = 0; i < SHA256_DIGEST_SIZE; i++) {
		printf("%02x", digest[i]);
	}
	printf("  %s\n", filepath);

	return 0;
}
