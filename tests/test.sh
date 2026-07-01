#!/usr/bin/env bash
# Round-trip test suite for the Huffman file compressor.
# Builds a handful of edge-case inputs, compresses + decompresses each,
# and verifies the restored file is byte-for-byte identical to the original.

set -euo pipefail

BIN="./compressor"
TMP_DIR="$(mktemp -d)"
trap 'rm -rf "$TMP_DIR"' EXIT

pass=0
fail=0

run_case() {
    local name="$1"
    local input="$2"
    local bin_out="$TMP_DIR/${name}.bin"
    local restored="$TMP_DIR/${name}.restored"

    "$BIN" -c "$input" "$bin_out" > /dev/null
    "$BIN" -d "$bin_out" "$restored" > /dev/null

    if cmp -s "$input" "$restored"; then
        echo "PASS: $name"
        pass=$((pass + 1))
    else
        echo "FAIL: $name (restored file differs from original)"
        fail=$((fail + 1))
    fi
}

# 1. Provided sample text file
run_case "sample_text" "examples/sample.txt"

# 2. Empty file
: > "$TMP_DIR/empty.txt"
run_case "empty_file" "$TMP_DIR/empty.txt"

# 3. Single repeated character (forces the single-symbol tree edge case)
python3 -c "print('a' * 2000, end='')" > "$TMP_DIR/single_char.txt" 2>/dev/null \
    || printf 'a%.0s' {1..2000} > "$TMP_DIR/single_char.txt"
run_case "single_char" "$TMP_DIR/single_char.txt"

# 4. Single byte file
printf 'x' > "$TMP_DIR/one_byte.txt"
run_case "one_byte" "$TMP_DIR/one_byte.txt"

# 5. Pseudo-random binary data (worst case: little/no compression)
head -c 20000 /dev/urandom > "$TMP_DIR/random.bin" 2>/dev/null || true
if [ -s "$TMP_DIR/random.bin" ]; then
    run_case "random_binary" "$TMP_DIR/random.bin"
fi

echo "-----------------------------------------"
echo "Results: $pass passed, $fail failed"
if [ "$fail" -ne 0 ]; then
    exit 1
fi
