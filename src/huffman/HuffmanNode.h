#pragma once
#include <string>

class HuffmanNode {
public:
    char ch;
    int freq;
    HuffmanNode* left;
    HuffmanNode* right;

    HuffmanNode(char c, int f);
    bool isLeaf() const;

    struct Compare {
        bool operator()(HuffmanNode* a, HuffmanNode* b);
    };
};
