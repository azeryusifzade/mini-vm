# Mini VM

```text
    __  ____    ____  ___
   /  |/  / |  / /  |/  /
  / /|_/ /| | / / /|_/ / 
 / /  / / | |/ / /  / /  
/_/  /_/  |___/_/  /_/   
```

A lightweight, experimental stack-based virtual machine written in C++, designed primarily for resource-constrained embedded systems and microcontrollers.

The project aims to provide a minimal bytecode execution environment with minimal memory footprint, with the main target of embedded operating systems and environments such as [MiniOS-ESP](https://github.com/VuqarAhadli/MiniOS-ESP).

Currently under active development.

## Architecture

The VM follows a stack-based execution model.

Its main components are:

- **Bytecode:** A sequence of instructions executed by the VM.
- **Instruction Pointer (IP):** Tracks the current instruction.
- **Operand Stack:** Stores operands and intermediate results.
- **Instruction Dispatcher:** Decodes opcodes and executes their corresponding operations.

## Instruction Set

| Instruction | Description | Operand |
|---|---|---|
| `PUSH` | Pushes a value onto the stack | `U4` |
| `POP` | Removes the top value from the stack | None |
| `GOTO` | Moves the instruction pointer to a specified location | `U8` |
| `ADD` | Adds the top two values | None |
| `SUB` | Subtracts the top value from the second value | None |
| `MULT` | Multiplies the top two values | None |
| `PRINT` | Prints the top stack value | None |
| `NOP` | No operation | None |
| `IFEQ` | Compares the top stack value with the operand. If equal, jumps to the second operand. | `U4` |
| `IFNEQ` | Compares the top stack value with the operand. If not equal, jumps to the second operand. | `U4` |
| `IFGT` | Compares the top stack value with the operand. If greater, jumps to the second operand. | `U4` |
| `RET` | Returns the top stack value and terminates execution | None |

# Build
In order to build mvm you need `cmake` and a modern C++ compiler installed on your computer.

### Linux / MacOS / BSD
```bash
cmake -S . -B build
cd build
cmake --build .
```
### Windows
```bash
cmake -S . -B build -G "MinGW Makefiles"
cd build
cmake --build .
```

