#include "Decompressor.h"
#include "HuffmanTree.h"
#include "BitIO.h"

#include <fstream>
#include <stdexcept>
#include <chrono>
#include <cstring>

CompressionStats decompressFile(const std::string& inputPath, const std::string& outputPath) {
    auto start = std::chrono::steady_clock::now();

    std::ifstream in(inputPath, std::ios::binary);
    if (!in) {
        throw std::runtime_error("Cannot open input file: " + inputPath);
    }

    char magic[4];
    in.read(magic, sizeof(magic));
    if (in.gcount() != static_cast<std::streamsize>(sizeof(magic)) ||
        std::memcmp(magic, MAGIC, sizeof(magic)) != 0) {
        throw std::runtime_error("Not a valid .bin file produced by this tool (bad magic)");
    }

    uint8_t version = 0;
    in.read(reinterpret_cast<char*>(&version), sizeof(version));
    if (version != FORMAT_VERSION) {
        throw std::runtime_error("Unsupported format version: " + std::to_string(version));
    }

    uint64_t originalSize = 0;
    in.read(reinterpret_cast<char*>(&originalSize), sizeof(originalSize));
    if (!in) {
        throw std::runtime_error("Truncated header while reading original size");
    }

    std::ofstream out(outputPath, std::ios::binary);
    if (!out) {
        throw std::runtime_error("Cannot open output file: " + outputPath);
    }

    Node* root = nullptr;
    if (originalSize > 0) {
        BitReader reader(in);
        root = HuffmanTree::deserialize(reader);

        Node* cur = root;
        uint64_t written = 0;
        while (written < originalSize) {
            int bit = reader.readBit();
            if (bit < 0) {
                HuffmanTree::destroy(root);
                throw std::runtime_error("Unexpected end of stream while decoding data");
            }
            cur = bit ? cur->right : cur->left;
            if (!cur) {
                HuffmanTree::destroy(root);
                throw std::runtime_error("Corrupt Huffman stream: invalid path");
            }
            if (cur->isLeaf()) {
                out.put(static_cast<char>(cur->ch));
                written++;
                cur = root;
            }
        }
    }
    HuffmanTree::destroy(root);
    out.close();
    in.close();

    std::ifstream inCheck(inputPath, std::ios::binary | std::ios::ate);
    unsigned long long compressedSize = static_cast<unsigned long long>(inCheck.tellg());

    auto end = std::chrono::steady_clock::now();

    CompressionStats stats;
    stats.originalSize = originalSize;
    stats.compressedSize = compressedSize;
    stats.ratioPercent = originalSize == 0
        ? 0.0
        : (1.0 - static_cast<double>(compressedSize) / static_cast<double>(originalSize)) * 100.0;
    stats.elapsedSeconds = std::chrono::duration<double>(end - start).count();

    return stats;
}
