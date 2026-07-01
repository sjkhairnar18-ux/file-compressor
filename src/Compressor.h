#ifndef COMPRESSOR_H
#define COMPRESSOR_H

#include <string>
#include <cstdint>

// Magic bytes identifying our compressed format, and the current
// format version (bumped if the on-disk layout ever changes).
constexpr char MAGIC[4] = {'H', 'U', 'F', 'F'};
constexpr uint8_t FORMAT_VERSION = 1;

struct CompressionStats {
    unsigned long long originalSize = 0;
    unsigned long long compressedSize = 0;
    double ratioPercent = 0.0;      // % size reduction
    double elapsedSeconds = 0.0;
    int distinctSymbols = 0;
};

// Compresses inputPath into outputPath using Huffman coding.
// Throws std::runtime_error on I/O failure.
CompressionStats compressFile(const std::string& inputPath, const std::string& outputPath);

#endif // COMPRESSOR_H
