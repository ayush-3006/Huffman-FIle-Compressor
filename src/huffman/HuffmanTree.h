#pragma once
#include "HuffmanNode.h"
#include <unordered_map>
#include <string>

class HuffmanTree {
public:
    HuffmanTree();
    ~HuffmanTree();

    void build(const std::unordered_map<char, int>& freqMap);
    void generateCodes(std::unordered_map<char, std::string>& codes) const;
    std::string encode(const std::string& input) const;
    std::string decode(const std::string& bitString) const;

    HuffmanNode* getRoot() const;
    void setRoot(HuffmanNode* node);

private:
    HuffmanNode* root;
    void buildCodes(HuffmanNode* node, const std::string& code,
                    std::unordered_map<char, std::string>& codes) const;
    void freeTree(HuffmanNode* node);
};
