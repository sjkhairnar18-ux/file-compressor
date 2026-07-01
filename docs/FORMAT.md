# Compressed File Format (`.bin`)

This document specifies the on-disk layout produced by `compressor -c`
and consumed by `compressor -d`. It is the "codebook-free" format: the
Huffman tree is embedded in the file itself, so no separate dictionary
file is ever needed to decompress.

## Layout overview

```
+-----------+-----------+------------------------+-----------------------------+
| Magic     | Version   | Original size          | Bitstream: tree + data      |
| 4 bytes   | 1 byte    | 8 bytes (uint64, LE)   | variable, packed MSB-first  |
| "HUFF"    | 0x01      |                        |                              |
+-----------+-----------+------------------------+-----------------------------+
```

The first 13 bytes are plain (byte-aligned) fields. Everything after
that is a single continuous **bitstream**, packed most-significant-bit
first into bytes, with zero-padding on the final byte.

### 1. Magic (4 bytes)

The ASCII bytes `H`, `U`, `F`, `F`. Used by the decompressor to reject
files that weren't produced by this tool (or that got corrupted).

### 2. Version (1 byte)

Currently always `1`. Lets a future version of the tool detect and
reject/adapt to older or newer file layouts.

### 3. Original size (8 bytes, little-endian `uint64_t`)

The exact size, in bytes, of the original uncompressed file. This is
what tells the decompressor when to stop decoding symbols — Huffman
codes are prefix-free but the *last* byte of the bitstream is
zero-padded, so without a known stop count the decoder can't tell
padding bits apart from real ones.

### 4. Bitstream: Huffman tree + encoded data

The tree is written first, in **pre-order**, using one of two patterns
per node:

| Node type | Encoding                                   |
|-----------|---------------------------------------------|
| Leaf      | bit `1`, followed by the 8 bits of the byte value it represents |
| Internal  | bit `0`, followed by the encoding of its left subtree, then its right subtree |

This is fully self-terminating: the decoder recursively rebuilds the
tree without needing a separate node count.

Immediately after the tree, the encoded file data follows as a
sequence of Huffman codes (root traversal: `0` = left, `1` = right)
for each original byte, back to back with no separators. Because the
tree is prefix-free, code boundaries are unambiguous.

### Special cases

- **Empty input file**: no tree is written at all (original size is
  `0`, so the decompressor never attempts to read one).
- **File with exactly one distinct byte value**: a single real leaf
  can't get a valid non-empty code, so the compressor injects one
  dummy leaf (frequency 0, a different byte value) purely to give the
  tree depth 1. The dummy is never actually encoded into the data
  section since it doesn't appear in the input.

## Example

Compressing a file containing only `"aaab"` (freq: `a`=3, `b`=1)
produces a two-leaf tree like:

```
        (root)
        /    \
      'a'    'b'
     (bit0) (bit1)
```

Tree bits: `0` (internal) `1 01100001` (leaf 'a') `1 01100010` (leaf
'b') → `0` + `1` + `01100001` + `1` + `01100010`.

Data bits for `"aaab"`: `0 0 0 1` (a, a, a, b).

The full bitstream is the tree bits followed immediately by the data
bits, then zero-padded to a whole number of bytes.
