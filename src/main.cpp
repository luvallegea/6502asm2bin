#include <cstdio>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>

#include "./lexer.hpp"

std::string read_file(const std::string &path) {
    std::ifstream instream(path, std::ios::binary);
    if (!instream || !instream.is_open()) {
        throw std::runtime_error("Failed to open file " + path);
    }

    return std::string(std::istreambuf_iterator<char>(instream), std::istreambuf_iterator<char>());
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        std::cout << "Usage: asmer input.asm output.bin" << std::endl;
        return EXIT_FAILURE;
    }

    std::string content = read_file(argv[1]);

    Lexer lexer(content);
    auto tokens = lexer.tokenize();

    // std::cout << content << std::endl;
    for (auto &token: tokens) {
        std::printf("token_id=%s, value=%s\n", tokenTypeToString(token.type), token.value.has_value() ? token.value->c_str() : "none");
    }

    return EXIT_SUCCESS;
}
