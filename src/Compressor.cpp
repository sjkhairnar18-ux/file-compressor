#include "Compressor.h"
#include "HuffmanTree.h"
#include "BitIO.h"

#include <fstream>
#include <vector>
#include <array>
#include <stdexcept>
#include <chrono>

CompressionStats compressFile(const std::string& inputPath, const std::string& outputPath) {
    auto start = std::chrono::steady_clock::now();

    std::ifstream in(inputPath, std::ios::binary);
    if (!in) {
        throw std::runtime_error("Cannot open input file: " + inputPath);
    }

    // Read the whole file into memory. Fine for the small/medium files
    // this educational tool targets.
    std::vector<unsigned char> data((std::istreambuf_iterator<char>(in)),
                                     std::istreambuf_iterator<char>());
    in.close();

    std::array<unsigned long long, 256> freq{};
    for (unsigned char b : data) {
        freq[b]++;
    }
    int distinctSymbols = 0;
    for (unsigned long long f : freq) if (f > 0) distinctSymbols++;

    HuffmanTree tree;
    tree.build(freq);
    auto codes = tree.generateCodes();

    std::ofstream out(outputPath, std::ios::binary);
    if (!out) {
        throw std::runtime_error("Cannot open output file: " + outputPath);
    }

    // ---- Header (raw bytes, not bit-packed) ----
    out.write(MAGIC, sizeof(MAGIC));
    out.put(static_cast<char>(FORMAT_VERSION));
    uint64_t originalSize = data.size();
    out.write(reinterpret_cast<const char*>(&originalSize), sizeof(originalSize));

    // ---- Body: Huffman tree (pre-order) followed by encoded data, as a
    //      single continuous bitstream ----
    {
        BitWriter writer(out);
        if (tree.root) {
            tree.serialize(writer);
            for (unsigned char b : data) {
                const std::string& code = codes.at(b);
                for (char bit : code) {
                    writer.writeBit(bit == '1' ? 1 : 0);
                }
            }
        }
        writer.flush();
    }
    out.close();

    // ---- Stats ----
    std::ifstream check(outputPath, std::ios::binary | std::ios::ate);
    unsigned long long compressedSize = static_cast<unsigned long long>(check.tellg());
    check.close();

    auto end = std::chrono::steady_clock::now();

    CompressionStats stats;
    stats.originalSize = originalSize;
    stats.compressedSize = compressedSize;
    stats.distinctSymbols = distinctSymbols;
    stats.ratioPercent = originalSize == 0
        ? 0.0
        : (1.0 - static_cast<double>(compressedSize) / static_cast<double>(originalSize)) * 100.0;
    stats.elapsedSeconds = std::chrono::duration<double>(end - start).count();

    return stats;
}
