#include "HuffmanIO.h"
#include <fstream>
#include <bitset>
#include <stdexcept>

std::string HuffmanIO::readFile(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) throw std::runtime_error("Cannot open file: " + path);
    return std::string((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
}

void HuffmanIO::writeFile(const std::string& path, const std::string& content) {
    std::ofstream out(path, std::ios::binary);
    if (!out) throw std::runtime_error("Cannot write file: " + path);
    out << content;
}

std::unordered_map<char, int> HuffmanIO::buildFreqMap(const std::string& content) {
    std::unordered_map<char, int> freq;
    for (char c : content) freq[c]++;
    return freq;
}

void HuffmanIO::writeCompressed(const std::string& path, HuffmanNode* root,
                                  const std::string& bitString) {
    int padding = (8 - bitString.size() % 8) % 8;
    std::string padded = bitString + std::string(padding, '0');

    std::ofstream out(path, std::ios::binary);
    if (!out) throw std::runtime_error("Cannot write compressed file: " + path);

    serializeTree(root, out);
    out.put((char)padding);

    for (size_t i = 0; i < padded.size(); i += 8) {
        std::bitset<8> byte(padded.substr(i, 8));
        out.put((char)byte.to_ulong());
    }
}

std::string HuffmanIO::readCompressed(const std::string& path, HuffmanTree& tree) {
    std::ifstream in(path, std::ios::binary);
    if (!in) throw std::runtime_error("Cannot open compressed file: " + path);

    HuffmanNode* root = deserializeTree(in);
    tree.setRoot(root);

    char paddingChar; in.get(paddingChar);
    int padding = (unsigned char)paddingChar;

    std::string bitString;
    char byte;
    while (in.get(byte)) {
        std::bitset<8> bits((unsigned char)byte);
        bitString += bits.to_string();
    }

    if (padding > 0) bitString = bitString.substr(0, bitString.size() - padding);
    return bitString;
}

void HuffmanIO::serializeTree(HuffmanNode* root, std::ofstream& out) {
    if (!root) { out.put('0'); return; }
    if (root->isLeaf()) { out.put('1'); out.put(root->ch); return; }
    out.put('2');
    serializeTree(root->left, out);
    serializeTree(root->right, out);
}

HuffmanNode* HuffmanIO::deserializeTree(std::ifstream& in) {
    char type; in.get(type);
    if (type == '0') return nullptr;
    if (type == '1') {
        char ch; in.get(ch);
        return new HuffmanNode(ch, 0);
    }
    HuffmanNode* node = new HuffmanNode('\0', 0);
    node->left = deserializeTree(in);
    node->right = deserializeTree(in);
    return node;
}
