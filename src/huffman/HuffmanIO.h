#pragma once
#include "HuffmanTree.h"
#include <string>
#include <unordered_map>

class HuffmanIO {
public:
    static std::string readFile(const std::string& path);
    static void writeFile(const std::string& path, const std::string& content);

    static void writeCompressed(const std::string& path, HuffmanNode* root,
                                 const std::string& bitString);
    static std::string readCompressed(const std::string& path, HuffmanTree& tree);

    static std::unordered_map<char, int> buildFreqMap(const std::string& content);

private:
    static void serializeTree(HuffmanNode* root, std::ofstream& out);
    static HuffmanNode* deserializeTree(std::ifstream& in);
};
