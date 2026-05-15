#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hash.h"
#include "encode.h"

#define SHABOOM_VERSION "0.1.0"

static void print_usage(void) {
	fprintf(stderr, "Usage: shaboom <command> [options] [args]\n");
	fprintf(stderr, "\nCommands:\n");
	fprintf(stderr, "  hash <file>                     Compute SHA-256 hash of a file\n");
	fprintf(stderr, "  encode [encoding] <string>      Hash string, output as hex (lowercase)\n");
	fprintf(stderr, "  decode <encoding> <string>      Decode string from encoding\n");
	fprintf(stderr, "  version                         Print version\n");
	fprintf(stderr, "  --help, -h                      Show this help message\n");
	fprintf(stderr, "\nEncodings: utf8 (default), utf16le, utf16be, hex, base64\n");
}

static void print_version(void) {
	printf("shaboom version %s\n", SHABOOM_VERSION);
}

int main(int argc, char *argv[]) {
	if (argc < 2) {
		print_usage();
		return 2;
	}

	const char *cmd = argv[1];

	if (strcmp(cmd, "--help") == 0 || strcmp(cmd, "-h") == 0) {
		print_usage();
		return 0;
	}

	if (strcmp(cmd, "version") == 0) {
		print_version();
		return 0;
	}

	if (strcmp(cmd, "hash") == 0) {
		if (argc < 3) {
			fprintf(stderr, "Error: hash requires a file argument\n");
			print_usage();
			return 2;
		}
		return hash_file(argv[2]);
	}

	if (strcmp(cmd, "encode") == 0) {
		if (argc < 3) {
			fprintf(stderr, "Error: encode requires a string argument\n");
			fprintf(stderr, "Usage: encode [encoding] <string>\n");
			fprintf(stderr, "Encodings: utf8 (default), utf16le, utf16be, hex, base64\n");
			return 2;
		}
		// If 2 args: encode <string> (default utf8)
		// If 3+ args: encode <encoding> <string>
		if (argc == 3) {
			return encode_string("utf8", argv[2]);
		} else {
			return encode_string(argv[2], argv[3]);
		}
	}

	if (strcmp(cmd, "decode") == 0) {
		if (argc < 4) {
			fprintf(stderr, "Error: decode requires encoding and string arguments\n");
			fprintf(stderr, "Usage: decode <encoding> <string>\n");
			fprintf(stderr, "Encodings: base64, hex\n");
			return 2;
		}
		return decode_string(argv[2], argv[3]);
	}

	fprintf(stderr, "Error: unknown command '%s'\n", cmd);
	print_usage();
	return 2;
}
