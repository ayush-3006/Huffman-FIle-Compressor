#include "HuffmanTree.h"
#include <queue>

HuffmanTree::HuffmanTree() : root(nullptr) {}

HuffmanTree::~HuffmanTree() {
    freeTree(root);
}

void HuffmanTree::build(const std::unordered_map<char, int>& freqMap) {
    std::priority_queue<HuffmanNode*, std::vector<HuffmanNode*>, HuffmanNode::Compare> pq;

    for (auto& p : freqMap)
        pq.push(new HuffmanNode(p.first, p.second));

    while (pq.size() > 1) {
        HuffmanNode* l = pq.top(); pq.pop();
        HuffmanNode* r = pq.top(); pq.pop();
        HuffmanNode* merged = new HuffmanNode('\0', l->freq + r->freq);
        merged->left = l;
        merged->right = r;
        pq.push(merged);
    }

    root = pq.top();
}

void HuffmanTree::generateCodes(std::unordered_map<char, std::string>& codes) const {
    buildCodes(root, "", codes);
}

std::string HuffmanTree::encode(const std::string& input) const {
    std::unordered_map<char, std::string> codes;
    generateCodes(codes);
    std::string result;
    for (char c : input) result += codes[c];
    return result;
}

std::string HuffmanTree::decode(const std::string& bitString) const {
    std::string result;
    HuffmanNode* curr = root;
    for (char bit : bitString) {
        curr = (bit == '0') ? curr->left : curr->right;
        if (curr->isLeaf()) {
            result += curr->ch;
            curr = root;
        }
    }
    return result;
}

HuffmanNode* HuffmanTree::getRoot() const { return root; }
void HuffmanTree::setRoot(HuffmanNode* node) { root = node; }

void HuffmanTree::buildCodes(HuffmanNode* node, const std::string& code,
                              std::unordered_map<char, std::string>& codes) const {
    if (!node) return;
    if (node->isLeaf()) {
        codes[node->ch] = code.empty() ? "0" : code;
        return;
    }
    buildCodes(node->left, code + "0", codes);
    buildCodes(node->right, code + "1", codes);
}

void HuffmanTree::freeTree(HuffmanNode* node) {
    if (!node) return;
    freeTree(node->left);
    freeTree(node->right);
    delete node;
}
