#include "HuffmanNode.h"

HuffmanNode::HuffmanNode(char c, int f)
    : ch(c), freq(f), left(nullptr), right(nullptr) {}

bool HuffmanNode::isLeaf() const {
    return !left && !right;
}

bool HuffmanNode::Compare::operator()(HuffmanNode* a, HuffmanNode* b) {
    return a->freq > b->freq;
}
