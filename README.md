# shaboom

A lightweight, minimalist Linux CLI tool written in C. Fast, simple, and modular.

## Quick Start

```bash
# Hash a string (utf8 default)
shaboom encode "hello"
# 2cf24dba5fb0a30e26e83b2ac5b9e29e1b161e5c1fa7425e73043362938b9824

# Hash a file
shaboom hash myfile.txt

# Decode base64
shaboom decode base64 "aGVsbG8="
# hello

# Encode from hex
shaboom encode hex "68656c6c6f"
# 2cf24dba5fb0a30e26e83b2ac5b9e29e1b161e5c1fa7425e73043362938b9824
```

 
## Setup

```bash
# Build
make all

# Test
make test

# Install to PATH
sudo cp build/shaboom /usr/local/bin/
```

## Usage Examples

```bash
# Encode string (default utf8)
shaboom encode "password123"

# Encode from different input format
shaboom encode base64 "cGFzc3dvcmQxMjM="
shaboom encode hex "70617373776f726431323"

# Hash a file
shaboom hash /etc/passwd

# Decode (returns original string)
shaboom decode base64 "aGVsbG8="
shaboom decode hex "48656c6c6f"

# Show version
shaboom version
```

## Command Reference

| Command | Usage | Output |
|---------|-------|--------|
| `encode [encoding] <string>` | `shaboom encode "text"` | SHA256 hex hash |
| `hash <file>` | `shaboom hash file.txt` | SHA256 hex + filename |
| `decode <encoding> <string>` | `shaboom decode base64 "dGV..."` | Decoded string |
| `version` | `shaboom version` | Version number |

## Encodings

- `utf8` (default) — UTF-8 string
- `hex` — Hexadecimal input
- `base64` — Base64 input
- `utf16le` — UTF-16 little-endian
- `utf16be` — UTF-16 big-endian

## Building & Testing

```bash
make all       # Build release binary
make test      # Run tests with sanitizers
make debug     # Build with debug symbols
make clean     # Clean artifacts
make help      # Show targets
```
 