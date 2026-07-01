# File Compressor — Huffman Coding in C++

A from-scratch implementation of Huffman coding for lossless file
compression, written in modern C++ (C++17). Compresses any file
(text or binary) into a compact `.bin` format and restores it
byte-for-byte identical, with no external dependencies and no
separate codebook file.

Built as a self-project to get hands-on with binary trees, greedy
algorithms, bit-level I/O, and custom binary file formats.

## Features

- **Huffman-based compression** — a priority-queue-driven binary tree
  assigns shorter bit codes to more frequent bytes and longer codes to
  rarer ones.
- **Bit-level encoding/decoding** — data is packed and unpacked one
  bit at a time via a custom `BitWriter` / `BitReader`, not byte-ish
  approximations.
- **Self-contained binary format** — the Huffman tree is serialized
  in pre-order directly into the compressed file, so decompression
  never needs an external dictionary.
- **Full I/O pipeline** — works on any file type (`.txt`, `.bin`,
  images, etc.), not just text, with round-trip integrity guaranteed.
- **Transparent stats** — every run reports original size, compressed
  size, distinct symbol count, compression ratio, and time taken.
- **Handles edge cases** — empty files, single-byte files, and files
  with only one distinct byte value are all handled correctly.

## How it works

1. **Frequency analysis** — scan the input file and count how often
   each of the 256 possible byte values occurs.
2. **Tree construction** — push one node per distinct byte into a
   min-priority-queue keyed on frequency. Repeatedly pop the two
   lowest-frequency nodes and merge them under a new parent until one
   node (the root) remains.
3. **Code generation** — walk the tree from the root; each left branch
   appends a `0`, each right branch a `1`. The path to a leaf is that
   byte's Huffman code — frequent bytes end up near the root (short
   codes), rare bytes end up deep (long codes).
4. **Serialization** — write a small header (magic bytes, format
   version, original file size), then the tree itself in pre-order,
   then the encoded data — all as one continuous, bit-packed stream.
5. **Decompression** — reverse the process: rebuild the tree from the
   pre-order bitstream, then walk left/right through it as bits come
   in, emitting a byte every time a leaf is reached, until the
   original file size is reached.

See [`docs/FORMAT.md`](docs/FORMAT.md) for the exact byte-level layout
of the compressed format.

## Project structure

```
file-compressor/
├── src/
│   ├── main.cpp           # CLI entry point
│   ├── HuffmanTree.h/.cpp # Tree construction, code generation, (de)serialization
│   ├── Compressor.h/.cpp  # Compression pipeline + stats
│   ├── Decompressor.h/.cpp# Decompression pipeline + stats
│   └── BitIO.h/.cpp       # Bit-level reader/writer
├── examples/
│   └── sample.txt         # Sample input for trying the tool
├── tests/
│   └── test.sh            # Round-trip integrity test suite
├── docs/
│   └── FORMAT.md           # Binary format specification
├── Makefile
├── LICENSE
└── README.md
```

## Building

Requires a C++17-capable compiler (g++ or clang++) and `make`.

```bash
git clone https://github.com/<your-username>/file-compressor.git
cd file-compressor
make
```

This produces a `compressor` executable in the project root.

## Usage

```bash
# Compress
./compressor -c <input_file> <output_file.bin>

# Decompress
./compressor -d <input_file.bin> <output_file>

# Help
./compressor -h
```

### Example

```bash
$ ./compressor -c examples/sample.txt sample.bin
-----------------------------------------
Compression complete
-----------------------------------------
Original size    : 611 bytes
Compressed size   : 396 bytes
Distinct symbols  : 35
Size reduction    : 35.19 %
Time taken        : 0.00 s
-----------------------------------------

$ ./compressor -d sample.bin restored.txt
-----------------------------------------
Decompression complete
-----------------------------------------
Original size    : 611 bytes
Compressed size   : 396 bytes
Time taken        : 0.00 s
-----------------------------------------

$ diff examples/sample.txt restored.txt && echo "Files are identical"
Files are identical
```

Compression ratio depends heavily on how skewed the byte-frequency
distribution of the input is — natural-language text typically sees
30–60% size reduction, while already-compressed or high-entropy data
(e.g. random bytes, JPEGs, ZIPs) may not shrink at all, or can grow
slightly due to the small header/tree overhead — this is expected and
inherent to entropy coding, not a bug.

## Running tests

A small round-trip test suite is included, covering plain text, an
empty file, a single-byte file, a file with only one distinct byte
value, and pseudo-random binary data:

```bash
make test
```

## Possible future improvements

- Adaptive/streaming Huffman coding for files too large to load into
  memory at once.
- Combine with a preprocessing pass (e.g. run-length encoding or
  LZ77-style dictionary matching) to also compress already-structured
  redundancy that plain Huffman coding can't exploit on its own.
- Canonical Huffman codes to shrink the serialized tree further.

## License

Released under the [MIT License](LICENSE).
