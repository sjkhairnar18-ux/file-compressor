#include "BitIO.h"

BitWriter::BitWriter(std::ofstream& out)
    : out(out), buffer(0), bitCount(0), totalBits(0) {}

void BitWriter::writeBit(int bit) {
    buffer = static_cast<unsigned char>((buffer << 1) | (bit & 1));
    bitCount++;
    totalBits++;
    if (bitCount == 8) {
        out.put(static_cast<char>(buffer));
        buffer = 0;
        bitCount = 0;
    }
}

void BitWriter::writeByte(unsigned char byte) {
    for (int i = 7; i >= 0; --i) {
        writeBit((byte >> i) & 1);
    }
}

void BitWriter::flush() {
    if (bitCount > 0) {
        buffer = static_cast<unsigned char>(buffer << (8 - bitCount));
        out.put(static_cast<char>(buffer));
        buffer = 0;
        bitCount = 0;
    }
    out.flush();
}

BitReader::BitReader(std::ifstream& in)
    : in(in), buffer(0), bitPos(8) {}

int BitReader::readBit() {
    if (bitPos == 8) {
        int c = in.get();
        if (c == EOF) {
            return -1;
        }
        buffer = static_cast<unsigned char>(c);
        bitPos = 0;
    }
    int bit = (buffer >> (7 - bitPos)) & 1;
    bitPos++;
    return bit;
}

bool BitReader::readByte(unsigned char& byte) {
    unsigned char value = 0;
    for (int i = 0; i < 8; ++i) {
        int bit = readBit();
        if (bit < 0) return false;
        value = static_cast<unsigned char>((value << 1) | bit);
    }
    byte = value;
    return true;
}
