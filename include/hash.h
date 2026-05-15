#ifndef SHABOOM_HASH_H
#define SHABOOM_HASH_H

#include <stddef.h>
#include <stdint.h>

int hash_file(const char *filepath);
void hash_bytes(const uint8_t *data, size_t len, uint8_t *digest);

#endif
