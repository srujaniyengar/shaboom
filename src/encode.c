#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "encode.h"

static const char BASE64_TABLE[] =
	"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

static int base64_char_value(char c) {
	if (c >= 'A' && c <= 'Z') return c - 'A';
	if (c >= 'a' && c <= 'z') return 26 + c - 'a';
	if (c >= '0' && c <= '9') return 52 + c - '0';
	if (c == '+') return 62;
	if (c == '/') return 63;
	return -1;
}

int encode_string(const char *input) {
	if (!input) {
		fprintf(stderr, "Error: null input\n");
		return 1;
	}

	size_t len = strlen(input);
	size_t out_len = ((len + 2) / 3) * 4;
	char *output = malloc(out_len + 1);
	if (!output) {
		fprintf(stderr, "Error: memory allocation failed\n");
		return 4;
	}

	size_t pos = 0;
	for (size_t i = 0; i < len; i += 3) {
		uint32_t buf = 0;
		int bytes = (len - i > 3) ? 3 : (len - i);

		for (int j = 0; j < bytes; j++) {
			buf |= ((uint8_t)input[i + j]) << ((2 - j) * 8);
		}

		output[pos++] = BASE64_TABLE[(buf >> 18) & 0x3f];
		output[pos++] = BASE64_TABLE[(buf >> 12) & 0x3f];
		output[pos++] = (bytes > 1) ? BASE64_TABLE[(buf >> 6) & 0x3f] : '=';
		output[pos++] = (bytes > 2) ? BASE64_TABLE[buf & 0x3f] : '=';
	}

	output[out_len] = '\0';
	printf("%s\n", output);
	free(output);
	return 0;
}

int decode_string(const char *input) {
	if (!input) {
		fprintf(stderr, "Error: null input\n");
		return 1;
	}

	size_t len = strlen(input);
	if (len % 4 != 0) {
		fprintf(stderr, "Error: invalid base64 length\n");
		return 1;
	}

	size_t out_len = (len / 4) * 3;
	uint8_t *output = malloc(out_len + 1);
	if (!output) {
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
			free(output);
			return 1;
		}

		uint32_t buf = ((uint32_t)c1 << 18) | ((uint32_t)c2 << 12);
		if (c3 >= 0) buf |= (uint32_t)c3 << 6;
		if (c4 >= 0) buf |= (uint32_t)c4;

		output[pos++] = (buf >> 16) & 0xff;
		if (input[i + 2] != '=') output[pos++] = (buf >> 8) & 0xff;
		if (input[i + 3] != '=') output[pos++] = buf & 0xff;
	}

	output[pos] = '\0';
	printf("%s\n", (char *)output);
	free(output);
	return 0;
}
