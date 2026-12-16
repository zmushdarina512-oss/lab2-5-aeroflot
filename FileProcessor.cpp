#include "FileProcessor.h"
#define _CRT_SECURE_NO_WARNINGS
#include "FileProcessor.h"
#include <fstream>
#include <sstream>
#include <vector>
#include <stdexcept>
#include <iostream>

void processFileReverseThreeSentences(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open())
        throw std::runtime_error("Cannot open file: " + filename);

    std::stringstream ss;
    ss << in.rdbuf();
    std::string text = ss.str();
    in.close();

    std::vector<std::string> sentences;
    std::string cur;
    for (char c : text) {
        cur += c;
        if (c == '.' || c == '!' || c == '?') {
            sentences.push_back(cur);
            cur.clear();
        }
    }
    if (!cur.empty()) sentences.push_back(cur);

    if (sentences.size() < 3)
        throw std::runtime_error("File contains fewer than three sentences");

    std::cout << "Three sentences in reverse order:\n";
    for (int i = 2; i >= 0; --i)
        std::cout << sentences[i] << "\n";
}