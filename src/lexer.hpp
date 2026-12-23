#pragma once

#include <optional>
#include <string>
#include <vector>

enum class TokenType {
    INT_LIT, // Integer literal
    HEX_LIT, // hexadecimal literal
    BIN_LIT, // binary literal

    ASSIGNMENT,
    PLUS,
    MINUS,
    MULTIPLY,
    MODULO,
    LSHIFT,
    RSHIFT,

    LABEL,
    DIRECTIVE,
    INSTRUCTION,
    REGISTER,
    PARENTHESIS_OPEN,
    PARENTHESIS_CLOSE,
    IMMEDIATE,
    COMMA
};

struct Token {
    TokenType type;
    std::optional<std::string> value;
};

class Lexer {
  private:
    const std::string m_content;
    int m_idx;

  public:
    Lexer(std::string content) : m_content(std::move(content)), m_idx(0) {};

    std::vector<Token> tokenize() {
        std::vector<Token> tokens{};
    };

    void consumeUntil(char c) {
        while (m_content.at(m_idx) != c) {
            m_idx++;
        }
    }

    char peek(int n) {
    }
};

// LABEL(PTR) ASSIGN HEX_LIT(00)
// LABEL(PAGES) ASSIGN HEX_LIT(02)

// LABEL
// INST(LDA) IMMEDIATE HEX_LIT(00)
// INST(STA) LABEL(PTR)
// INST(LDA) IMMEDIATE HEX_LIT(0C)