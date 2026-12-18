/*
 * Mini-VM (mvm)
 * Copyright (C) 2026 Azer Yusifzade & Vugar Ahadli
 * Contact: azeryusifzade29@gmail.com | vuqar@div.edu.az
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <https://www.gnu.org/licenses/>.
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include <stdio.h>
#include <types.hpp>
#include <binary_reader.hpp>
#include <instructions.hpp>
#include <common.hpp>
#include <debug.hpp>



S4 main(int argc, char* argv[])
{
    if (argc == 2)
    {
        printf("Debug mode enabled\n");
        debugMode = true;
        // return -1;
    }

    // BinaryReader reader(argv[1]);

    std::vector<U4> program 
    {
        Instructions::PUSH, 2,
        Instructions::PUSH, 6,
        Instructions::ADD,
        Instructions::PRINT,
        Instructions::PUSH, 2,
        Instructions::MULT,
        Instructions::PRINT,
        Instructions::PUSH, 2,
        Instructions::SUB, 
        Instructions::IFEQ, 14, 9,
        Instructions::PRINT,
        Instructions::IFNEQ, 10, 9,
        Instructions::RET
    };

    /*
    while (auto val = reader.readU8())
    {
        program.push_back(*val);
    }
    */

    S4 stack[STACK_SIZE];
    std::size_t instruction_ptr = 0;
    std::size_t stack_ptr = 0;

    for (;;)
    {
        if (instruction_ptr >= program.size())
        {
            printf("Error: unexpected end of program\n");
            return -1;
        }

        U4 opcode = program[instruction_ptr++];

        switch (opcode)
        {
        case Instructions::PUSH:
        {
            if (instruction_ptr >= program.size())
            {
                printf("Error: missing PUSH operand\n");
                return -1;
            }

            if (stack_ptr >= STACK_SIZE)
            {
                printf("Error: stack overflow\n");
                return -1;
            }

            stack[stack_ptr++] = static_cast<S4>(program[instruction_ptr++]);
            break;
        }

        case Instructions::POP:
        {
            if (stack_ptr == 0)
            {
                printf("Error: stack underflow\n");
                return -1;
            }

            --stack_ptr;
            break;
        }

        case Instructions::ADD:
        {
            if (stack_ptr < 2)
            {
                printf("Error: stack underflow\n");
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
                printf("Error: stack underflow\n");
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
                printf("Error: stack underflow\n");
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
                printf("Error: stack underflow\n");
                return -1;
            }

            printf("%d\n", stack[stack_ptr - 1]);
            break;
        }

        case Instructions::GOTO:
        {
            if(instruction_ptr == program.size())
            {
                printf("Error: reached the end of program\n");
                return -1;
            }
            S4 target_address = static_cast<S4>(program[instruction_ptr++]);
            if(static_cast<size_t>(target_address) >= program.size() || target_address < 0)
            {
                printf("Error: invalid GOTO target address %d\n", target_address);
                return -1;
            }
            instruction_ptr = static_cast<U8>(target_address);
            break;
        }

        case Instructions::NOP:
        {
            break;
        }

        case Instructions::IFEQ:
        {
            if (stack_ptr == 0)
            {
                printf("Error: stack underflow\n");
                return -1;
            }

            S4 stack_top = stack[stack_ptr - 1];
            S4 comparison_value = static_cast<S4>(program[instruction_ptr++]);
            S4 target_address = static_cast<S4>(program[instruction_ptr++]);

            if (stack_top == comparison_value)
            {
                if (static_cast<size_t>(target_address) >= program.size() || target_address < 0)
                {
                    printf("Error: invalid IFEQ target address %d\n", target_address);
                    return -1;
                }
                instruction_ptr = static_cast<U8>(target_address);
            }
            break;
        }

        case Instructions::IFNEQ:
        {
            if (stack_ptr == 0)
            {
                printf("Error: stack underflow\n");
                return -1;
            }

            S4 stack_top = stack[stack_ptr - 1];
            S4 comparison_value = static_cast<S4>(program[instruction_ptr++]);
            S4 target_address = static_cast<S4>(program[instruction_ptr++]);

            if (stack_top != comparison_value)
            {
                if (static_cast<size_t>(target_address) >= program.size() || target_address < 0)
                {
                    printf("Error: invalid IFNEQ target address %d\n", target_address);
                    return -1;
                }
                instruction_ptr = static_cast<U8>(target_address);
            }
            break;
        }

        case Instructions::IFGT:
        {
            if (stack_ptr == 0)
            {
                printf("Error: stack underflow\n");
                return -1;
            }

            S4 stack_top = stack[stack_ptr - 1];
            S4 comparison_value = static_cast<S4>(program[instruction_ptr++]);
            S4 target_address = static_cast<S4>(program[instruction_ptr++]);

            if (stack_top > comparison_value)
            {
                if (static_cast<size_t>(target_address) >= program.size() || target_address < 0)
                {
                    printf("Error: invalid IFGT target address %d\n", target_address);
                    return -1;
                }
                instruction_ptr = static_cast<U8>(target_address);
            }
            break;
        }

        case Instructions::RET:
        {
            if (stack_ptr == 0)
            {
                printf("Error: stack underflow\n");
                return -1;
            }
            if(debugMode)
            {
                printStack(stack, stack_ptr);
            }
            return stack[--stack_ptr];
        }

        default:
            printf("Error: invalid opcode %llu\n", opcode);
            return -1;
        }
    }
}