#include <array>
#include <string>
#include <cctype>
#include <string_view>
#include <algorithm>

enum class AddressingMode {
    IMPLIED,
    ACCUMULATOR,
    IMMEDIATE,
    ZERO_PAGE,
    ZERO_PAGE_X,
    ZERO_PAGE_Y,
    ABSOLUTE,
    ABSOLUTE_X,
    ABSOLUTE_Y,
    INDIRECT,
    INDEXED_INDIRECT,
    INDIRECT_INDEXED,
    RELATIVE
};

struct Instruction {
    std::string_view name;
    AddressingMode mode;
    int opcode;
};

constexpr std::array INSTRUCTIONS = {
    // ADC
    Instruction{"ADC", AddressingMode::IMMEDIATE,        0x69},
    Instruction{"ADC", AddressingMode::ZERO_PAGE,        0x65},
    Instruction{"ADC", AddressingMode::ZERO_PAGE_X,      0x75},
    Instruction{"ADC", AddressingMode::ABSOLUTE,         0x6D},
    Instruction{"ADC", AddressingMode::ABSOLUTE_X,       0x7D},
    Instruction{"ADC", AddressingMode::ABSOLUTE_Y,       0x79},
    Instruction{"ADC", AddressingMode::INDEXED_INDIRECT, 0x61},
    Instruction{"ADC", AddressingMode::INDIRECT_INDEXED, 0x71},

    // AND
    Instruction{"AND", AddressingMode::IMMEDIATE,        0x29},
    Instruction{"AND", AddressingMode::ZERO_PAGE,        0x25},
    Instruction{"AND", AddressingMode::ZERO_PAGE_X,      0x35},
    Instruction{"AND", AddressingMode::ABSOLUTE,         0x2D},
    Instruction{"AND", AddressingMode::ABSOLUTE_X,       0x3D},
    Instruction{"AND", AddressingMode::ABSOLUTE_Y,       0x39},
    Instruction{"AND", AddressingMode::INDEXED_INDIRECT, 0x21},
    Instruction{"AND", AddressingMode::INDIRECT_INDEXED, 0x31},

    // ASL
    Instruction{"ASL", AddressingMode::ACCUMULATOR, 0x0A},
    Instruction{"ASL", AddressingMode::ZERO_PAGE,   0x06},
    Instruction{"ASL", AddressingMode::ZERO_PAGE_X, 0x16},
    Instruction{"ASL", AddressingMode::ABSOLUTE,    0x0E},
    Instruction{"ASL", AddressingMode::ABSOLUTE_X,  0x1E},

    // Branches
    Instruction{"BCC", AddressingMode::RELATIVE, 0x90},
    Instruction{"BCS", AddressingMode::RELATIVE, 0xB0},
    Instruction{"BEQ", AddressingMode::RELATIVE, 0xF0},
    Instruction{"BMI", AddressingMode::RELATIVE, 0x30},
    Instruction{"BNE", AddressingMode::RELATIVE, 0xD0},
    Instruction{"BPL", AddressingMode::RELATIVE, 0x10},
    Instruction{"BVC", AddressingMode::RELATIVE, 0x50},
    Instruction{"BVS", AddressingMode::RELATIVE, 0x70},

    // BIT
    Instruction{"BIT", AddressingMode::ZERO_PAGE, 0x24},
    Instruction{"BIT", AddressingMode::ABSOLUTE,  0x2C},

    // BRK
    Instruction{"BRK", AddressingMode::IMPLIED, 0x00},

    // CMP
    Instruction{"CMP", AddressingMode::IMMEDIATE,        0xC9},
    Instruction{"CMP", AddressingMode::ZERO_PAGE,        0xC5},
    Instruction{"CMP", AddressingMode::ZERO_PAGE_X,      0xD5},
    Instruction{"CMP", AddressingMode::ABSOLUTE,         0xCD},
    Instruction{"CMP", AddressingMode::ABSOLUTE_X,       0xDD},
    Instruction{"CMP", AddressingMode::ABSOLUTE_Y,       0xD9},
    Instruction{"CMP", AddressingMode::INDEXED_INDIRECT, 0xC1},
    Instruction{"CMP", AddressingMode::INDIRECT_INDEXED, 0xD1},

    // CPX
    Instruction{"CPX", AddressingMode::IMMEDIATE, 0xE0},
    Instruction{"CPX", AddressingMode::ZERO_PAGE, 0xE4},
    Instruction{"CPX", AddressingMode::ABSOLUTE,  0xEC},

    // CPY
    Instruction{"CPY", AddressingMode::IMMEDIATE, 0xC0},
    Instruction{"CPY", AddressingMode::ZERO_PAGE, 0xC4},
    Instruction{"CPY", AddressingMode::ABSOLUTE,  0xCC},

    // DEC
    Instruction{"DEC", AddressingMode::ZERO_PAGE,   0xC6},
    Instruction{"DEC", AddressingMode::ZERO_PAGE_X, 0xD6},
    Instruction{"DEC", AddressingMode::ABSOLUTE,    0xCE},
    Instruction{"DEC", AddressingMode::ABSOLUTE_X,  0xDE},

    // DEX, DEY
    Instruction{"DEX", AddressingMode::IMPLIED, 0xCA},
    Instruction{"DEY", AddressingMode::IMPLIED, 0x88},

    // EOR
    Instruction{"EOR", AddressingMode::IMMEDIATE,        0x49},
    Instruction{"EOR", AddressingMode::ZERO_PAGE,        0x45},
    Instruction{"EOR", AddressingMode::ZERO_PAGE_X,      0x55},
    Instruction{"EOR", AddressingMode::ABSOLUTE,         0x4D},
    Instruction{"EOR", AddressingMode::ABSOLUTE_X,       0x5D},
    Instruction{"EOR", AddressingMode::ABSOLUTE_Y,       0x59},
    Instruction{"EOR", AddressingMode::INDEXED_INDIRECT, 0x41},
    Instruction{"EOR", AddressingMode::INDIRECT_INDEXED, 0x51},

    // INC
    Instruction{"INC", AddressingMode::ZERO_PAGE,   0xE6},
    Instruction{"INC", AddressingMode::ZERO_PAGE_X, 0xF6},
    Instruction{"INC", AddressingMode::ABSOLUTE,    0xEE},
    Instruction{"INC", AddressingMode::ABSOLUTE_X,  0xFE},

    // INX, INY
    Instruction{"INX", AddressingMode::IMPLIED, 0xE8},
    Instruction{"INY", AddressingMode::IMPLIED, 0xC8},

    // JMP
    Instruction{"JMP", AddressingMode::ABSOLUTE, 0x4C},
    Instruction{"JMP", AddressingMode::INDIRECT, 0x6C},

    // JSR
    Instruction{"JSR", AddressingMode::ABSOLUTE, 0x20},

    // LDA
    Instruction{"LDA", AddressingMode::IMMEDIATE,        0xA9},
    Instruction{"LDA", AddressingMode::ZERO_PAGE,        0xA5},
    Instruction{"LDA", AddressingMode::ZERO_PAGE_X,      0xB5},
    Instruction{"LDA", AddressingMode::ABSOLUTE,         0xAD},
    Instruction{"LDA", AddressingMode::ABSOLUTE_X,       0xBD},
    Instruction{"LDA", AddressingMode::ABSOLUTE_Y,       0xB9},
    Instruction{"LDA", AddressingMode::INDEXED_INDIRECT, 0xA1},
    Instruction{"LDA", AddressingMode::INDIRECT_INDEXED, 0xB1},

    // LDX
    Instruction{"LDX", AddressingMode::IMMEDIATE,   0xA2},
    Instruction{"LDX", AddressingMode::ZERO_PAGE,   0xA6},
    Instruction{"LDX", AddressingMode::ZERO_PAGE_Y, 0xB6},
    Instruction{"LDX", AddressingMode::ABSOLUTE,    0xAE},
    Instruction{"LDX", AddressingMode::ABSOLUTE_Y,  0xBE},

    // LDY
    Instruction{"LDY", AddressingMode::IMMEDIATE,   0xA0},
    Instruction{"LDY", AddressingMode::ZERO_PAGE,   0xA4},
    Instruction{"LDY", AddressingMode::ZERO_PAGE_X, 0xB4},
    Instruction{"LDY", AddressingMode::ABSOLUTE,    0xAC},
    Instruction{"LDY", AddressingMode::ABSOLUTE_X,  0xBC},

    // LSR
    Instruction{"LSR", AddressingMode::ACCUMULATOR, 0x4A},
    Instruction{"LSR", AddressingMode::ZERO_PAGE,   0x46},
    Instruction{"LSR", AddressingMode::ZERO_PAGE_X, 0x56},
    Instruction{"LSR", AddressingMode::ABSOLUTE,    0x4E},
    Instruction{"LSR", AddressingMode::ABSOLUTE_X,  0x5E},

    // NOP
    Instruction{"NOP", AddressingMode::IMPLIED, 0xEA},

    // ORA
    Instruction{"ORA", AddressingMode::IMMEDIATE,        0x09},
    Instruction{"ORA", AddressingMode::ZERO_PAGE,        0x05},
    Instruction{"ORA", AddressingMode::ZERO_PAGE_X,      0x15},
    Instruction{"ORA", AddressingMode::ABSOLUTE,         0x0D},
    Instruction{"ORA", AddressingMode::ABSOLUTE_X,       0x1D},
    Instruction{"ORA", AddressingMode::ABSOLUTE_Y,       0x19},
    Instruction{"ORA", AddressingMode::INDEXED_INDIRECT, 0x01},
    Instruction{"ORA", AddressingMode::INDIRECT_INDEXED, 0x11},

    // Stack operations
    Instruction{"PHA", AddressingMode::IMPLIED, 0x48},
    Instruction{"PHP", AddressingMode::IMPLIED, 0x08},
    Instruction{"PLA", AddressingMode::IMPLIED, 0x68},
    Instruction{"PLP", AddressingMode::IMPLIED, 0x28},

    // ROL
    Instruction{"ROL", AddressingMode::ACCUMULATOR, 0x2A},
    Instruction{"ROL", AddressingMode::ZERO_PAGE,   0x26},
    Instruction{"ROL", AddressingMode::ZERO_PAGE_X, 0x36},
    Instruction{"ROL", AddressingMode::ABSOLUTE,    0x2E},
    Instruction{"ROL", AddressingMode::ABSOLUTE_X,  0x3E},

    // ROR
    Instruction{"ROR", AddressingMode::ACCUMULATOR, 0x6A},
    Instruction{"ROR", AddressingMode::ZERO_PAGE,   0x66},
    Instruction{"ROR", AddressingMode::ZERO_PAGE_X, 0x76},
    Instruction{"ROR", AddressingMode::ABSOLUTE,    0x6E},
    Instruction{"ROR", AddressingMode::ABSOLUTE_X,  0x7E},

    // RTI, RTS
    Instruction{"RTI", AddressingMode::IMPLIED, 0x40},
    Instruction{"RTS", AddressingMode::IMPLIED, 0x60},

    // SBC
    Instruction{"SBC", AddressingMode::IMMEDIATE,        0xE9},
    Instruction{"SBC", AddressingMode::ZERO_PAGE,        0xE5},
    Instruction{"SBC", AddressingMode::ZERO_PAGE_X,      0xF5},
    Instruction{"SBC", AddressingMode::ABSOLUTE,         0xED},
    Instruction{"SBC", AddressingMode::ABSOLUTE_X,       0xFD},
    Instruction{"SBC", AddressingMode::ABSOLUTE_Y,       0xF9},
    Instruction{"SBC", AddressingMode::INDEXED_INDIRECT, 0xE1},
    Instruction{"SBC", AddressingMode::INDIRECT_INDEXED, 0xF1},

    // Flag operations
    Instruction{"CLC", AddressingMode::IMPLIED, 0x18},
    Instruction{"CLD", AddressingMode::IMPLIED, 0xD8},
    Instruction{"CLI", AddressingMode::IMPLIED, 0x58},
    Instruction{"CLV", AddressingMode::IMPLIED, 0xB8},
    Instruction{"SEC", AddressingMode::IMPLIED, 0x38},
    Instruction{"SED", AddressingMode::IMPLIED, 0xF8},
    Instruction{"SEI", AddressingMode::IMPLIED, 0x78},

    // STA
    Instruction{"STA", AddressingMode::ZERO_PAGE,        0x85},
    Instruction{"STA", AddressingMode::ZERO_PAGE_X,      0x95},
    Instruction{"STA", AddressingMode::ABSOLUTE,         0x8D},
    Instruction{"STA", AddressingMode::ABSOLUTE_X,       0x9D},
    Instruction{"STA", AddressingMode::ABSOLUTE_Y,       0x99},
    Instruction{"STA", AddressingMode::INDEXED_INDIRECT, 0x81},
    Instruction{"STA", AddressingMode::INDIRECT_INDEXED, 0x91},

    // STX
    Instruction{"STX", AddressingMode::ZERO_PAGE,   0x86},
    Instruction{"STX", AddressingMode::ZERO_PAGE_Y, 0x96},
    Instruction{"STX", AddressingMode::ABSOLUTE,    0x8E},

    // STY
    Instruction{"STY", AddressingMode::ZERO_PAGE,   0x84},
    Instruction{"STY", AddressingMode::ZERO_PAGE_X, 0x94},
    Instruction{"STY", AddressingMode::ABSOLUTE,    0x8C},

    // Transfers
    Instruction{"TAX", AddressingMode::IMPLIED, 0xAA},
    Instruction{"TAY", AddressingMode::IMPLIED, 0xA8},
    Instruction{"TSX", AddressingMode::IMPLIED, 0xBA},
    Instruction{"TXA", AddressingMode::IMPLIED, 0x8A},
    Instruction{"TXS", AddressingMode::IMPLIED, 0x9A},
    Instruction{"TYA", AddressingMode::IMPLIED, 0x98}
};

bool findInstruction(const std::string inst) {
    std::string formatted(inst);
    std::transform(
        formatted.begin(), formatted.end(), formatted.begin(),
        [](unsigned char c) { return std::toupper(c); }
    );

    for (auto &instStruct: INSTRUCTIONS) {
        if (instStruct.name == formatted) {
            return true;
        }
    }

    return false;
}
