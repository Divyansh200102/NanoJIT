#include <emscripten/emscripten.h>
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <unordered_map>
#include <cctype>

enum OpCode {
    OP_PUSH,
    OP_ADD,
    OP_SUB,
    OP_MUL,
    OP_PRINT,
    OP_STORE,
    OP_LOAD,
    OP_HALT
};

struct Instruction {
    OpCode op;
    int operand;
    std::string name;
};

class VirtualMachine {
    std::vector<int> stack;
    std::unordered_map<std::string, int> memory;
    std::vector<std::string> outputLog;

public:
    void reset() {
        stack.clear();
        memory.clear();
        outputLog.clear();
    }

    void run(const std::vector<Instruction>& code) {
        int ip = 0;
        while (ip < code.size()) {
            const auto& instr = code[ip];
            switch (instr.op) {
                case OP_PUSH:  stack.push_back(instr.operand); break;
                
                case OP_ADD: {
                    if (stack.size() < 2) return;
                    int b = stack.back(); stack.pop_back();
                    int a = stack.back(); stack.pop_back();
                    stack.push_back(a + b);
                    break;
                }
                case OP_SUB: {
                    if (stack.size() < 2) return;
                    int b = stack.back(); stack.pop_back();
                    int a = stack.back(); stack.pop_back();
                    stack.push_back(a - b);
                    break;
                }
                case OP_MUL: {
                    if (stack.size() < 2) return;
                    int b = stack.back(); stack.pop_back();
                    int a = stack.back(); stack.pop_back();
                    stack.push_back(a * b);
                    break;
                }
                case OP_PRINT: {
                    if (stack.empty()) {
                        outputLog.push_back("Error: Stack empty");
                    } else {
                        outputLog.push_back(std::to_string(stack.back()));
                    }
                    break;
                }
                case OP_STORE: {
                    if (stack.empty()) return;
                    memory[instr.name] = stack.back();
                    break;
                }
                case OP_LOAD: {
                    if (memory.find(instr.name) != memory.end()) {
                        stack.push_back(memory[instr.name]);
                    } else {
                        stack.push_back(0);
                    }
                    break;
                }
                case OP_HALT: return;
            }
            ip++;
        }
    }

    std::string getOutput() {
        std::string res = "";
        for (const auto& s : outputLog) res += s + "\n";
        return res;
    }
};

class Compiler {
public:
    std::vector<Instruction> compile(std::string source) {
        std::vector<Instruction> bytecode;
        std::stringstream ss(source);
        std::string token;

        while (ss >> token) {
            if (token == "PUSH") {
                int val; ss >> val;
                bytecode.push_back({OP_PUSH, val});
            } 
            else if (token == "ADD") bytecode.push_back({OP_ADD});
            else if (token == "SUB") bytecode.push_back({OP_SUB});
            else if (token == "MUL") bytecode.push_back({OP_MUL});
            else if (token == "PRINT") bytecode.push_back({OP_PRINT});
            else if (token == "SET") {
                std::string varName; ss >> varName;
                bytecode.push_back({OP_STORE, 0, varName});
            }
            else if (token == "GET") {
                std::string varName; ss >> varName;
                bytecode.push_back({OP_LOAD, 0, varName});
            }
        }
        bytecode.push_back({OP_HALT});
        return bytecode;
    }
    
    std::string disassemble(const std::vector<Instruction>& code) {
        std::stringstream out;
        int idx = 0;
        for (const auto& i : code) {
            out << idx++ << ": ";
            if (i.op == OP_PUSH) out << "PUSH " << i.operand;
            else if (i.op == OP_ADD) out << "ADD";
            else if (i.op == OP_SUB) out << "SUB";
            else if (i.op == OP_MUL) out << "MUL";
            else if (i.op == OP_PRINT) out << "PRINT";
            else if (i.op == OP_STORE) out << "STORE " << i.name;
            else if (i.op == OP_LOAD) out << "LOAD " << i.name;
            else if (i.op == OP_HALT) out << "HALT";
            out << "\n";
        }
        return out.str();
    }
};

VirtualMachine vm;
Compiler compiler;

extern "C" {

    EMSCRIPTEN_KEEPALIVE
    const char* compileAndRun(const char* sourceCode) {
        vm.reset();
        std::vector<Instruction> ir = compiler.compile(std::string(sourceCode));
        vm.run(ir);
        static std::string lastOutput;
        lastOutput = vm.getOutput();
        return lastOutput.c_str();
    }

    EMSCRIPTEN_KEEPALIVE
    const char* getBytecode(const char* sourceCode) {
        std::vector<Instruction> ir = compiler.compile(std::string(sourceCode));
        static std::string disassembly;
        disassembly = compiler.disassemble(ir);
        return disassembly.c_str();
    }
}
