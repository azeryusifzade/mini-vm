#pragma once 
#include "types.hpp"

enum Instructions : U4
{
    /* 0 */   PUSH,       /* 1 */   POP,
    /* 2 */   ADD,        /* 3 */   SUB,
    /* 4 */   MULT,       /* 5 */   PRINT,
    /* 6 */   GOTO,       /* 7 */   NOP,
    /* 8 */   IFEQ,       /* 9 */   IFNEQ,
    /* 10 */  IFGT,       /* 11 */  RET
};