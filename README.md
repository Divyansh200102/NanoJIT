# NanoJIT: In-Browser Virtual Machine & Compiler

**NanoJIT** is a custom language compiler and virtual machine running entirely in the browser. It demonstrates the core principles of language design: **Tokenization**, **Intermediate Representation (IR)** generation, and **Stack-based Execution**.

By compiling the C++ engine to WebAssembly, this project allows users to write, compile, and execute code instantly client-side with near-native performance, bypassing the JavaScript interpreter for the execution logic.


![alt text](image.png)

## 🚀 Live Demo

**[Try the Online Compiler Here](https://www.google.com/search?q=https://yourusername.github.io/NanoJIT)**

## ⚡ Key Features

* **Custom Bytecode Compiler:** Translates high-level text commands (e.g., `ADD`, `SET`) into a compact vector of `Instruction` structs (Intermediate Representation).
* **Stack-Based Virtual Machine:** Implements a classic stack machine architecture (similar to Java JVM or WebAssembly itself) to evaluate expressions.
* **Memory Management:** Supports variable storage and retrieval using a hash map-based symbol table (`std::unordered_map`).
* **Visual Disassembly:** Shows the internal "Assembly" (IR) alongside the output, demystifying how compilers "see" code.

## 🛠️ Technical Implementation

### 1. The Virtual Machine (Stack Architecture)

The core of NanoJIT is a `while` loop that iterates through instructions. Unlike a register-based machine (like x86), NanoJIT uses a `std::vector<int>` stack for all calculations.

* **Example:** `ADD` pops the last two integers, adds them, and pushes the result back.
* **Benefit:** This simplifies code generation and eliminates the need for complex register allocation algorithms.

```cpp
// The Core Execution Loop
switch (instr.op) {
    case OP_PUSH: stack.push_back(instr.operand); break;
    case OP_ADD: {
        int b = stack.back(); stack.pop_back();
        int a = stack.back(); stack.pop_back();
        stack.push_back(a + b);
        break;
    }
    // ...
}

```

### 2. Intermediate Representation (IR)

The compiler does not execute code directly. It converts text into a strictly typed `Instruction` format. This separation of concerns allows for potential optimization passes (like constant folding) before execution.

```cpp
enum OpCode { OP_PUSH, OP_ADD, OP_STORE, OP_LOAD, ... };

struct Instruction {
    OpCode op;
    int operand;      // Used for PUSH
    std::string name; // Used for Variables
};

```

### 3. WebAssembly Interface

The project uses `EMSCRIPTEN_KEEPALIVE` to export C++ functions to the JavaScript runtime.

* `compileAndRun(source)`: Resets the VM, compiles source to IR, runs it, and returns stdout.
* `getBytecode(source)`: Returns the human-readable disassembly of the compiled IR.

## 💻 Language Syntax (NanoLang)

NanoLang is a low-level, assembly-like language.

| Command | Description | Example |
| --- | --- | --- |
| `PUSH <n>` | Pushes number `n` to stack | `PUSH 10` |
| `ADD / SUB / MUL` | Math on top 2 items | `ADD` |
| `SET <var>` | Pops stack to variable `var` | `SET x` |
| `GET <var>` | Pushes variable `var` to stack | `GET x` |
| `PRINT` | Prints the top value | `PRINT` |

**Example Program:**

```text
PUSH 10
SET width
PUSH 20
SET height
GET width
GET height
MUL
PRINT  ; Outputs 200

```

## ⚙️ Build & Run

### Prerequisites

* **Emscripten SDK (emsdk)**
* **Python 3** (for local testing)

### Compilation

Run the following command to compile the C++ VM into WebAssembly:

```bash
emcc main.cpp -o nanojit.js \
    -s EXPORTED_FUNCTIONS="['_compileAndRun', '_getBytecode']" \
    -s EXPORTED_RUNTIME_METHODS="['ccall']" \
    -O3 \
    -s ALLOW_MEMORY_GROWTH=1

```

### Running Locally

```bash
python3 -m http.server

```

Visit `http://localhost:8000`.

## 🔮 Future Roadmap

* **Control Flow:** Implementing `JUMP` and `JUMP_IF` opcodes to support `if/else` and loops.
* **Type System:** Expanding the stack to support `float` and `string` types (using `std::variant`).
* **AST Parser:** Upgrading the compiler to support algebraic expressions (e.g., `x = 10 + 5`) instead of RPN-style commands.
