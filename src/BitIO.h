#ifndef BITIO_H
#define BITIO_H

#include <fstream>

// BitWriter buffers individual bits into bytes and flushes them to an
// output stream. Bits are packed MSB-first, matching BitReader below.
class BitWriter {
public:
    explicit BitWriter(std::ofstream& out);

    void writeBit(int bit);
    void writeByte(unsigned char byte);   // convenience: writes 8 bits MSB-first

    // Flushes any partially filled byte (padded with zero bits) to the stream.
    // Must be called once writing is finished.
    void flush();

    unsigned long long bitsWritten() const { return totalBits; }

private:
    std::ofstream& out;
    unsigned char buffer;
    int bitCount;
    unsigned long long totalBits;
};

// BitReader reads a bitstream MSB-first from an input stream, one bit
// (or one byte) at a time.
class BitReader {
public:
    explicit BitReader(std::ifstream& in);

    // Returns 0 or 1, or -1 if the stream is exhausted.
    int readBit();
    // Reads 8 bits into a byte (MSB-first). Returns false on EOF mid-read.
    bool readByte(unsigned char& byte);

private:
    std::ifstream& in;
    unsigned char buffer;
    int bitPos; // next bit to read within buffer, 0..7 ; 8 means "need refill"
};

#endif // BITIO_H
