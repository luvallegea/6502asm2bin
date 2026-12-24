#pragma once

#include <cctype>
#include <cstdio>
#include <optional>
#include <string>
#include <vector>

#include "instruction.hpp"

enum class TokenType {
    INT_LIT,
    HEX_LIT,  // #abab
    BIN_LIT,  // %1010

    ASSIGNMENT,
    PLUS,
    MINUS,
    MULTIPLY,
    MODULO,
    LSHIFT,
    RSHIFT,

    IDENTIFIER,      // something =
    DIRECTIVE,  // .something
    INSTRUCTION, // SMG
    REGISTER,  // X, Y, A
    PARENTHESIS_OPEN,
    PARENTHESIS_CLOSE,
    IMMEDIATE,
    COMMA,
    COLON
};

const char* tokenTypeToString(TokenType type) {
    static constexpr const char* names[] = {
        "INT_LIT", "HEX_LIT", "BIN_LIT",
        "ASSIGNMENT", "PLUS", "MINUS", "MULTIPLY", "MODULO",
        "LSHIFT", "RSHIFT",
        "IDENTIFIER", "DIRECTIVE", "INSTRUCTION", "REGISTER",
        "PARENTHESIS_OPEN", "PARENTHESIS_CLOSE", "IMMEDIATE", "COMMA", "COLON"
    };

    auto index = static_cast<size_t>(type);

    if (index >= std::size(names))
        return "UNKNOWN";

    return names[index];
}

struct Token {
    TokenType type;
    std::optional<std::string> value;
};

class Lexer {
  private:
    const std::string m_content;
    int m_idx;
    int m_line;
    int m_col;

  public:
    Lexer(std::string content) : m_content(std::move(content)), m_idx(0), m_line(1), m_col(0) {};

    std::vector<Token> tokenize() {
        std::vector<Token> tokens{};

        std::string buffer;

        while (peek().has_value()) {
            if (peek().value() == '.') {
                consume();
                while (peek().has_value() && std::isalpha(peek().value())) {
                    buffer.push_back(consume());
                }

                tokens.push_back({TokenType::DIRECTIVE, buffer});
                buffer.clear();
            }

            if (peek().value() == '#') {
                tokens.push_back({TokenType::IMMEDIATE, {}});
                consume();
            }

            if (peek().value() == '(') {
                tokens.push_back({TokenType::PARENTHESIS_OPEN, {}});
                consume();
            }

            if (peek().value() == ')') {
                tokens.push_back({TokenType::PARENTHESIS_CLOSE, {}});
                consume();
            }

            if (peek().value() == '=') {
                tokens.push_back({TokenType::ASSIGNMENT, {}});
                consume();
            }

            if (peek().value() == '+') {
                tokens.push_back({TokenType::PLUS, {}});
                consume();
            }

            if (peek().value() == '-') {
                tokens.push_back({TokenType::MINUS, {}});
                consume();
            }

            if (peek().value() == '*') {
                tokens.push_back({TokenType::MULTIPLY, {}});
                consume();
            }

            if (peek().value() == '%') {
                tokens.push_back({TokenType::MODULO, {}});
                consume();
            }

            if (peek().value() == ':') {
                tokens.push_back({TokenType::COLON, {}});
                consume();
            }

            if (peek().value() == ',') {
                tokens.push_back({TokenType::COMMA, {}});
                consume();
            }

            if (peek().value() == '>' && peek(1).has_value() && peek(1).value() == '>') {
                tokens.push_back({TokenType::RSHIFT, {}});
                consume();
                consume();
            }

            if (peek().value() == '<' && peek(1).has_value() && peek(1).value() == '<') {
                tokens.push_back({TokenType::LSHIFT, {}});
                consume();
                consume();
            }

            if (peek().value() == ';') {
                consume();
                while (peek().has_value() && peek().value() != '\n') {
                    consume();
                }
                continue;
            }

            if (peek().value() == '$') {
                consume();
                while (peek().has_value() && std::isxdigit(peek().value())) {
                    buffer.push_back(consume());
                }
                tokens.push_back({TokenType::HEX_LIT, buffer});
                buffer.clear();
            }

            if (peek().value() == '%') {
                consume();
                while (peek().has_value() && (peek().value() == '0' || peek().value() == '1')) {
                    buffer.push_back(consume());
                }
                tokens.push_back({TokenType::BIN_LIT, buffer});
                buffer.clear();
            }

            while(peek().has_value() && (std::isalnum(peek().value()) || peek().value() == '_')) {
                buffer.push_back(consume());
            }
            if (buffer.size()) {
                if (findInstruction(buffer)) {
                    tokens.push_back({TokenType::INSTRUCTION, buffer});
                } else {
                    tokens.push_back({TokenType::IDENTIFIER, buffer});

                }
                buffer.clear();
            }

            while(peek().has_value() && std::isdigit(peek().value())) {
                buffer.push_back(consume());
            }
            if (buffer.size()) {
                tokens.push_back({TokenType::INT_LIT, buffer});
                buffer.clear();
            }

            if (peek().has_value() && std::isspace(peek().value())) {
                    std::printf("line=%d, col=%d, idx=%d, ", m_line, m_col, m_idx);
                    std::printf("char=%c\n", consume());
                // while(std::isspace(peek().value())) {
                // }
            }
        }

        return tokens;
    };

    std::optional<char> peek(int n = 0) {
        if ((std::size_t)(m_idx + n) >= m_content.size()) {
            return {};
        }

        return m_content.at(m_idx + n);
    }

    char consume() {
        char c = m_content.at(m_idx);
        m_idx++;

        if (c == '\n') {
            m_line++;
            m_col = 0;
        } else {
            m_col++;
        }

        return c;
    }
};

// LABEL(PTR) ASSIGN HEX_LIT(00)
// LABEL(PAGES) ASSIGN HEX_LIT(02)

// LABEL
// INST(LDA) IMMEDIATE HEX_LIT(00)
// INST(STA) LABEL(PTR)
// INST(LDA) IMMEDIATE HEX_LIT(0C)
