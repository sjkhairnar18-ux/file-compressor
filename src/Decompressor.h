#ifndef DECOMPRESSOR_H
#define DECOMPRESSOR_H

#include <string>
#include "Compressor.h" // CompressionStats

// Decompresses a .bin file previously produced by compressFile() back
// into outputPath. Throws std::runtime_error on malformed input or I/O
// failure.
CompressionStats decompressFile(const std::string& inputPath, const std::string& outputPath);

#endif // DECOMPRESSOR_H
