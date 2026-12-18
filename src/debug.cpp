#include <debug.hpp>

void printStack(const S4 (&stack)[STACK_SIZE], size_t sp)
{
    std::cout << "Stack:" << "\n";
    for (int i = 0; i < sp; i++)
    {
        std::cout << stack[i] << "\n";
    }
}