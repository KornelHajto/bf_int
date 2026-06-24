#include <cstdint>
#include <iostream>
#include <string_view>
#include <vector>
#include <stack>
#include <unordered_map>

enum class OP {
    LDUCK,    // <
    RDUCK,    // >
    PLUS,     // +
    MINUS,    // -
    DOT,      // .
    COMMA,    // ,
    LBRACKET, // [
    RBRACKET, // ]
};

std::vector<OP> lex(std::string_view source) {
    std::vector<OP> operations;

    for (auto c : source) {
        switch (c) {
            case '<': operations.emplace_back(OP::LDUCK); break;
            case '>': operations.emplace_back(OP::RDUCK); break;
            case '+': operations.emplace_back(OP::PLUS);  break;
            case '-': operations.emplace_back(OP::MINUS); break;
            case '.': operations.emplace_back(OP::DOT);   break;
            case ',': operations.emplace_back(OP::COMMA); break;
            case '[': operations.emplace_back(OP::LBRACKET); break;
            case ']': operations.emplace_back(OP::RBRACKET); break;
            default:
                // Silently skip comments as per the Brainfuck specification
                break;
        }
    }
    return operations;
}

std::unordered_map<size_t, size_t> precompute_jumps(const std::vector<OP>& operations) {
    std::unordered_map<size_t, size_t> jump_table;
    std::stack<size_t> bracket_stack;

    for (size_t i = 0; i < operations.size(); ++i) {
        if (operations[i] == OP::LBRACKET) {
            bracket_stack.push(i);
        }
        else if (operations[i] == OP::RBRACKET) {
            if (bracket_stack.empty()) {
                std::cerr << "Syntax Error: Unmatched ']' at index " << i << std::endl;
                exit(1);
            }
            size_t open_index = bracket_stack.top();
            bracket_stack.pop();

            jump_table[open_index] = i;
            jump_table[i] = open_index;
        }
    }

    if (!bracket_stack.empty()) {
        std::cerr << "Syntax Error: Unmatched '[' left open!" << std::endl;
        exit(1);
    }

    return jump_table;
}

void run(const std::vector<OP>& operations, const std::unordered_map<size_t, size_t>& jump_table) {
    std::vector<uint8_t> tape(30000, 0);
    size_t data_ptr = 0;
    size_t instr_ptr = 0;

    while (instr_ptr < operations.size()) {
        switch (operations[instr_ptr]) {
            case OP::PLUS:
                tape[data_ptr]++;
                break;
            case OP::MINUS:
                tape[data_ptr]--;
                break;
            case OP::RDUCK:
                data_ptr++;
                break;
            case OP::LDUCK:
                data_ptr--;
                break;
            case OP::DOT:
                std::cout << static_cast<char>(tape[data_ptr]);
                break;
            case OP::COMMA:
                tape[data_ptr] = std::cin.get();
                break;
            case OP::LBRACKET:
                if (tape[data_ptr] == 0) {
                    instr_ptr = jump_table.at(instr_ptr);
                }
                break;
            case OP::RBRACKET:
                if (tape[data_ptr] != 0) {
                    instr_ptr = jump_table.at(instr_ptr);
                }
                break;
        }
        instr_ptr++;
    }
}

int main() {
    std::string_view hello_world = "++++++++[>++++[>++>+++>+++>+<<<<-]>+>+>->>+[<]<-]>>.>---.+++++++..+++.>>.<-.<.+++.------.--------.>>+.>++.";

    std::vector<OP> operations = lex(hello_world);
    std::unordered_map<size_t, size_t> jump_table = precompute_jumps(operations);

    run(operations, jump_table);

    std::cout << std::endl;
    return 0;
}
