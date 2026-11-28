#include <print>

#include <types.hpp>
#include <binary_reader.hpp>

constexpr int STACK_SIZE = 512;

enum Instructions : U8
{
    PUSH,
    POP,
    ADD,
    SUB,
    MULT,
    PRINT,
    RET
};

S4 main(int argc, char* argv[])
{
    if (argc < 2)
    {
        std::println("Enter a file name");
        return -1;
    }

    BinaryReader reader(argv[1]);
    std::vector<U8> program;

    while (auto val = reader.readU8())
    {
        program.push_back(*val);
    }

    S4 stack[STACK_SIZE];
    std::size_t instruction_ptr = 0;
    std::size_t stack_ptr = 0;

    for (;;)
    {
        if (instruction_ptr >= program.size())
        {
            std::println("Error: unexpected end of program");
            return -1;
        }

        U8 opcode = program[instruction_ptr++];

        switch (opcode)
        {
        case Instructions::PUSH:
        {
            if (instruction_ptr >= program.size())
            {
                std::println("Error: missing PUSH operand");
                return -1;
            }

            if (stack_ptr >= STACK_SIZE)
            {
                std::println("Error: stack overflow");
                return -1;
            }

            stack[stack_ptr++] = static_cast<S4>(program[instruction_ptr++]);
            break;
        }

        case Instructions::POP:
        {
            if (stack_ptr == 0)
            {
                std::println("Error: stack underflow");
                return -1;
            }

            --stack_ptr;
            break;
        }

        case Instructions::ADD:
        {
            if (stack_ptr < 2)
            {
                std::println("Error: stack underflow");
                return -1;
            }

            S4 b = stack[--stack_ptr];
            S4 a = stack[--stack_ptr];

            stack[stack_ptr++] = a + b;
            break;
        }

        case Instructions::SUB:
        {
            if (stack_ptr < 2)
            {
                std::println("Error: stack underflow");
                return -1;
            }

            S4 b = stack[--stack_ptr];
            S4 a = stack[--stack_ptr];

            stack[stack_ptr++] = a - b;
            break;
        }

        case Instructions::MULT:
        {
            if (stack_ptr < 2)
            {
                std::println("Error: stack underflow");
                return -1;
            }

            S4 b = stack[--stack_ptr];
            S4 a = stack[--stack_ptr];

            stack[stack_ptr++] = a * b;
            break;
        }

        case Instructions::PRINT:
        {
            if (stack_ptr == 0)
            {
                std::println("Error: stack underflow");
                return -1;
            }

            std::println("{}", stack[stack_ptr - 1]);
            break;
        }

        case Instructions::RET:
        {
            if (stack_ptr == 0)
            {
                std::println("Error: stack underflow");
                return -1;
            }

            return stack[--stack_ptr];
        }

        default:
            std::println("Error: invalid opcode {}", opcode);
            return -1;
        }
    }
}