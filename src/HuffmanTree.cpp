#include "HuffmanTree.h"
#include <queue>
#include <vector>
#include <stdexcept>

namespace {
struct Compare {
    bool operator()(const Node* a, const Node* b) const {
        // Min-heap on frequency.
        return a->freq > b->freq;
    }
};
} // namespace

HuffmanTree::HuffmanTree() : root(nullptr) {}

HuffmanTree::~HuffmanTree() {
    destroy(root);
}

void HuffmanTree::destroy(Node* node) {
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

void HuffmanTree::build(const std::array<unsigned long long, 256>& freq) {
    std::priority_queue<Node*, std::vector<Node*>, Compare> pq;

    int distinctSymbols = 0;
    for (int b = 0; b < 256; ++b) {
        if (freq[b] > 0) {
            pq.push(new Node(static_cast<unsigned char>(b), freq[b]));
            distinctSymbols++;
        }
    }

    if (distinctSymbols == 0) {
        // Empty input file: leave root null; caller must handle this case.
        root = nullptr;
        return;
    }

    if (distinctSymbols == 1) {
        // A single distinct byte would get a zero-length code. Inject a
        // dummy leaf (freq 0, different byte value) so the real symbol
        // gets a valid 1-bit code. The dummy never appears in the actual
        // data stream, so it's simply never decoded.
        unsigned char onlyByte = pq.top()->ch;
        unsigned char dummyByte = static_cast<unsigned char>((onlyByte + 1) % 256);
        pq.push(new Node(dummyByte, 0));
    }

    while (pq.size() > 1) {
        Node* a = pq.top(); pq.pop();
        Node* b = pq.top(); pq.pop();
        Node* parent = new Node(0, a->freq + b->freq, a, b);
        pq.push(parent);
    }

    root = pq.top();
}

std::unordered_map<unsigned char, std::string> HuffmanTree::generateCodes() const {
    std::unordered_map<unsigned char, std::string> codes;
    if (!root) return codes;
    std::string code;
    generateCodesHelper(root, code, codes);
    return codes;
}

void HuffmanTree::generateCodesHelper(Node* node, std::string& code,
                                       std::unordered_map<unsigned char, std::string>& codes) {
    if (!node) return;
    if (node->isLeaf()) {
        codes[node->ch] = code.empty() ? "0" : code;
        return;
    }
    code.push_back('0');
    generateCodesHelper(node->left, code, codes);
    code.pop_back();

    code.push_back('1');
    generateCodesHelper(node->right, code, codes);
    code.pop_back();
}

void HuffmanTree::serialize(BitWriter& writer) const {
    serializeHelper(root, writer);
}

void HuffmanTree::serializeHelper(Node* node, BitWriter& writer) {
    if (!node) return;
    if (node->isLeaf()) {
        writer.writeBit(1);
        writer.writeByte(node->ch);
    } else {
        writer.writeBit(0);
        serializeHelper(node->left, writer);
        serializeHelper(node->right, writer);
    }
}

Node* HuffmanTree::deserialize(BitReader& reader) {
    int bit = reader.readBit();
    if (bit < 0) {
        throw std::runtime_error("Unexpected end of stream while reading Huffman tree");
    }
    if (bit == 1) {
        unsigned char ch;
        if (!reader.readByte(ch)) {
            throw std::runtime_error("Unexpected end of stream while reading tree leaf");
        }
        return new Node(ch, 0);
    }
    Node* left = deserialize(reader);
    Node* right = deserialize(reader);
    return new Node(0, 0, left, right);
}
