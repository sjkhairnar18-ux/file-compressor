#ifndef HUFFMAN_TREE_H
#define HUFFMAN_TREE_H

#include <array>
#include <string>
#include <unordered_map>
#include "BitIO.h"

struct Node {
    unsigned char ch;
    unsigned long long freq;
    Node* left;
    Node* right;

    Node(unsigned char ch, unsigned long long freq, Node* left = nullptr, Node* right = nullptr)
        : ch(ch), freq(freq), left(left), right(right) {}

    bool isLeaf() const { return left == nullptr && right == nullptr; }
};

// Builds, (de)serializes, and generates codes for a Huffman tree over
// the 256 possible byte values.
class HuffmanTree {
public:
    Node* root;

    HuffmanTree();
    ~HuffmanTree();

    // Disable copying (owns raw pointers); moving is fine.
    HuffmanTree(const HuffmanTree&) = delete;
    HuffmanTree& operator=(const HuffmanTree&) = delete;

    // Builds the tree from a 256-entry frequency table.
    // If fewer than 2 distinct symbols are present, a dummy symbol is
    // injected so every real symbol still gets a valid (non-empty) code.
    void build(const std::array<unsigned long long, 256>& freq);

    // Walks the tree and fills in a byte -> bit-string code map.
    std::unordered_map<unsigned char, std::string> generateCodes() const;

    // Serializes the tree structure (not the data) in pre-order:
    //   leaf     -> bit 1, followed by the 8 bits of the byte value
    //   internal -> bit 0, followed by left subtree, then right subtree
    void serialize(BitWriter& writer) const;

    // Reconstructs a tree previously written by serialize(). Caller owns
    // the returned root and must free it (e.g. via HuffmanTree::destroy).
    static Node* deserialize(BitReader& reader);

    static void destroy(Node* node);

private:
    static void generateCodesHelper(Node* node, std::string& code,
                                     std::unordered_map<unsigned char, std::string>& codes);
    static void serializeHelper(Node* node, BitWriter& writer);
};

#endif // HUFFMAN_TREE_H
