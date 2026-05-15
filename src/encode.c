#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <ctype.h>
#include "encode.h"
#include "hash.h"

#define SHA256_DIGEST_SIZE 32

static int base64_char_value(char c) {
	if (c >= 'A' && c <= 'Z') return c - 'A';
	if (c >= 'a' && c <= 'z') return 26 + c - 'a';
	if (c >= '0' && c <= '9') return 52 + c - '0';
	if (c == '+') return 62;
	if (c == '/') return 63;
	return -1;
}

static int decode_base64(const char *input, uint8_t **out, size_t *out_len) {
	size_t len = strlen(input);
	if (len % 4 != 0) {
		fprintf(stderr, "Error: invalid base64 length\n");
		return 1;
	}

	*out_len = (len / 4) * 3;
	*out = malloc(*out_len + 1);
	if (!*out) {
		fprintf(stderr, "Error: memory allocation failed\n");
		return 4;
	}

	size_t pos = 0;
	for (size_t i = 0; i < len; i += 4) {
		int c1 = base64_char_value(input[i]);
		int c2 = base64_char_value(input[i + 1]);
		int c3 = base64_char_value(input[i + 2]);
		int c4 = base64_char_value(input[i + 3]);

		if (c1 < 0 || c2 < 0) {
			fprintf(stderr, "Error: invalid base64 character\n");
			free(*out);
			return 1;
		}

		uint32_t buf = ((uint32_t)c1 << 18) | ((uint32_t)c2 << 12);
		if (c3 >= 0) buf |= (uint32_t)c3 << 6;
		if (c4 >= 0) buf |= (uint32_t)c4;

		(*out)[pos++] = (buf >> 16) & 0xff;
		if (input[i + 2] != '=') (*out)[pos++] = (buf >> 8) & 0xff;
		if (input[i + 3] != '=') (*out)[pos++] = buf & 0xff;
	}

	*out_len = pos;
	return 0;
}

static int decode_hex(const char *input, uint8_t **out, size_t *out_len) {
	size_t len = strlen(input);
	if (len % 2 != 0) {
		fprintf(stderr, "Error: invalid hex length (must be even)\n");
		return 1;
	}

	*out_len = len / 2;
	*out = malloc(*out_len);
	if (!*out) {
		fprintf(stderr, "Error: memory allocation failed\n");
		return 4;
	}

	for (size_t i = 0; i < len; i += 2) {
		char buf[3] = {input[i], input[i + 1], '\0'};
		if (!isxdigit(input[i]) || !isxdigit(input[i + 1])) {
			fprintf(stderr, "Error: invalid hex character\n");
			free(*out);
			return 1;
		}
		(*out)[i / 2] = (uint8_t)strtol(buf, NULL, 16);
	}

	return 0;
}

static int decode_utf16le(const char *input, uint8_t **out, size_t *out_len) {
	size_t len = strlen(input);
	*out_len = len * 2;
	*out = malloc(*out_len);
	if (!*out) {
		fprintf(stderr, "Error: memory allocation failed\n");
		return 4;
	}

	for (size_t i = 0; i < len; i++) {
		uint16_t val = (uint16_t)((unsigned char)input[i]);
		(*out)[i * 2] = val & 0xff;
		(*out)[i * 2 + 1] = (val >> 8) & 0xff;
	}

	return 0;
}

static int decode_utf16be(const char *input, uint8_t **out, size_t *out_len) {
	size_t len = strlen(input);
	*out_len = len * 2;
	*out = malloc(*out_len);
	if (!*out) {
		fprintf(stderr, "Error: memory allocation failed\n");
		return 4;
	}

	for (size_t i = 0; i < len; i++) {
		uint16_t val = (uint16_t)((unsigned char)input[i]);
		(*out)[i * 2] = (val >> 8) & 0xff;
		(*out)[i * 2 + 1] = val & 0xff;
	}

	return 0;
}

static int output_sha256_hex(const uint8_t *data, size_t len) {
	uint8_t digest[SHA256_DIGEST_SIZE];
	hash_bytes(data, len, digest);

	for (int i = 0; i < SHA256_DIGEST_SIZE; i++) {
		printf("%02x", digest[i]);
	}
	printf("\n");
	return 0;
}

int encode_string(const char *encoding, const char *input) {
	if (!encoding || !input) {
		fprintf(stderr, "Error: null arguments\n");
		return 1;
	}

	uint8_t *decoded = NULL;
	size_t decoded_len = 0;
	int err = 0;

	if (strcmp(encoding, "utf8") == 0 || strcmp(encoding, "UTF-8") == 0) {
		decoded = (uint8_t *)input;
		decoded_len = strlen(input);
	} else if (strcmp(encoding, "utf16le") == 0 || strcmp(encoding, "UTF-16LE") == 0) {
		err = decode_utf16le(input, &decoded, &decoded_len);
	} else if (strcmp(encoding, "utf16be") == 0 || strcmp(encoding, "UTF-16BE") == 0) {
		err = decode_utf16be(input, &decoded, &decoded_len);
	} else if (strcmp(encoding, "hex") == 0) {
		err = decode_hex(input, &decoded, &decoded_len);
	} else if (strcmp(encoding, "base64") == 0) {
		err = decode_base64(input, &decoded, &decoded_len);
	} else {
		fprintf(stderr, "Error: unknown encoding '%s'\n", encoding);
		fprintf(stderr, "Supported: utf8, utf16le, utf16be, hex, base64\n");
		return 1;
	}

	if (err) {
		if (decoded && (strcmp(encoding, "utf8") != 0)) {
			free(decoded);
		}
		return err;
	}

	int result = output_sha256_hex(decoded, decoded_len);

	if (strcmp(encoding, "utf8") != 0) {
		free(decoded);
	}

	return result;
}

int decode_string(const char *encoding, const char *input) {
	if (!encoding || !input) {
		fprintf(stderr, "Error: null arguments\n");
		return 1;
	}

	uint8_t *decoded = NULL;
	size_t decoded_len = 0;
	int err = 0;

	if (strcmp(encoding, "base64") == 0) {
		err = decode_base64(input, &decoded, &decoded_len);
	} else if (strcmp(encoding, "hex") == 0) {
		err = decode_hex(input, &decoded, &decoded_len);
	} else {
		fprintf(stderr, "Error: decode only supports base64 and hex\n");
		return 1;
	}

	if (err) {
		free(decoded);
		return err;
	}

	printf("%.*s\n", (int)decoded_len, (char *)decoded);
	free(decoded);
	return 0;
}
