#include <iostream>
#include <iomanip>
#include <string>
#include <cstring>

#include "Compressor.h"
#include "Decompressor.h"

namespace {

void printUsage(const char* progName) {
    std::cerr << "File Compressor - Huffman-based file compression tool\n\n"
              << "Usage:\n"
              << "  " << progName << " -c <input> <output>   Compress input into output\n"
              << "  " << progName << " -d <input> <output>   Decompress input into output\n"
              << "  " << progName << " -h                    Show this help message\n\n"
              << "Examples:\n"
              << "  " << progName << " -c examples/sample.txt sample.bin\n"
              << "  " << progName << " -d sample.bin sample_restored.txt\n";
}

void printStats(const CompressionStats& stats, bool isCompress) {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "-----------------------------------------\n";
    std::cout << (isCompress ? "Compression complete\n" : "Decompression complete\n");
    std::cout << "-----------------------------------------\n";
    std::cout << "Original size    : " << stats.originalSize   << " bytes\n";
    std::cout << "Compressed size   : " << stats.compressedSize << " bytes\n";
    if (isCompress) {
        std::cout << "Distinct symbols  : " << stats.distinctSymbols << "\n";
        std::cout << "Size reduction    : " << stats.ratioPercent << " %\n";
    }
    std::cout << "Time taken        : " << stats.elapsedSeconds << " s\n";
    std::cout << "-----------------------------------------\n";
}

} // namespace

int main(int argc, char* argv[]) {
    if (argc == 2 && (std::strcmp(argv[1], "-h") == 0 || std::strcmp(argv[1], "--help") == 0)) {
        printUsage(argv[0]);
        return 0;
    }

    if (argc != 4) {
        printUsage(argv[0]);
        return 1;
    }

    std::string mode = argv[1];
    std::string inputPath = argv[2];
    std::string outputPath = argv[3];

    try {
        if (mode == "-c") {
            CompressionStats stats = compressFile(inputPath, outputPath);
            printStats(stats, true);
        } else if (mode == "-d") {
            CompressionStats stats = decompressFile(inputPath, outputPath);
            printStats(stats, false);
        } else {
            printUsage(argv[0]);
            return 1;
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
