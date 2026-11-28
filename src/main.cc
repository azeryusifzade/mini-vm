#include <print>
#include <types.hpp>

constexpr int STACK_SIZE = 512; 

enum Insructions : U1
{
    PUSH,
    POP,
    ADD,
    SUB,
    MULT,
    PRINT,
    RET
};


S4 main()
{
    S4 program[] = {
        Insructions::PUSH, 12,
        Insructions::PUSH, 312,
        Insructions::ADD,
        Insructions::PUSH, 33,
        Insructions::MULT,
        Insructions::PRINT,
        Insructions::RET, 0
    };

    S4 stack [STACK_SIZE];
    S4 instruction_ptr = 0;
    S4 stack_ptr = 0;
    S4 a;
    S4 b;

    for (;;)
    {
        U4 opcode = program[instruction_ptr++];

        switch (opcode)
        {
        case Insructions::PUSH:
        {
            stack[stack_ptr++] = program[instruction_ptr++];
            break;
        }
        case Insructions::POP:
        {
            --stack_ptr;
            break;
        }
        case Insructions::ADD:
        {
            a = stack[--stack_ptr];
            b = stack[--stack_ptr];
            stack[stack_ptr++] = a + b;
            break;
        }
        case Insructions::SUB:
        {
            a = stack[--stack_ptr];
            b = stack[--stack_ptr];
            stack[stack_ptr++] = a - b;
            break;
        }
        case Insructions::MULT:
        {
            a = stack[--stack_ptr];
            b = stack[--stack_ptr];
            stack[stack_ptr++] = a * b;
            break;
        }
        case Insructions::PRINT:
        {
            std::println("{}",stack[stack_ptr - 1]);
            break;
        }
        case Insructions::RET:
        {
            return stack[instruction_ptr];
        }

        
        default:
            break;
        }
    }
}