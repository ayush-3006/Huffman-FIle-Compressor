#include <iostream>
#include <chrono>
#include "huffman/HuffmanTree.h"
#include "huffman/HuffmanIO.h"

int compress(const std::string& input, const std::string& output) {
    std::string content = HuffmanIO::readFile(input);
    if (content.empty()) { std::cerr << "Empty file\n"; return 1; }

    auto freqMap = HuffmanIO::buildFreqMap(content);

    HuffmanTree tree;
    tree.build(freqMap);

    std::string bitString = tree.encode(content);
    HuffmanIO::writeCompressed(output, tree.getRoot(), bitString);

    long origSize = content.size();
    long compSize = (long)bitString.size() / 8;
    double ratio = (1.0 - (double)compSize / origSize) * 100;

    std::cout << "ORIGINAL:" << origSize << "\n";
    std::cout << "COMPRESSED:" << compSize << "\n";
    std::cout << "RATIO:" << ratio << "\n";
    return 0;
}

int decompress(const std::string& input, const std::string& output) {
    HuffmanTree tree;
    std::string bitString = HuffmanIO::readCompressed(input, tree);
    std::string decoded = tree.decode(bitString);
    HuffmanIO::writeFile(output, decoded);
    std::cout << "DECOMPRESSED:OK\n";
    return 0;
}

int main(int argc, char* argv[]) {
    if (argc < 4) {
        std::cerr << "Usage: huffman <compress|decompress> <input> <output>\n";
        return 1;
    }

    std::string mode = argv[1];
    auto start = std::chrono::high_resolution_clock::now();

    int result = (mode == "compress") ? compress(argv[2], argv[3])
                                      : decompress(argv[2], argv[3]);

    auto end = std::chrono::high_resolution_clock::now();
    double ms = std::chrono::duration<double, std::milli>(end - start).count();
    std::cout << "TIME:" << ms << "ms\n";
    return result;
}
