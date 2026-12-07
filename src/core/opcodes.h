#pragma once

enum Opcode {
    STP = 0,

    MV,
    LI,
    LF,
    LK,

    JMP,
    JZ,
    JNZ,

    ADD,
    SUB,
    MUL,
    DIV,
    MOD,
    NEG,

    FADD,
    FSUB,
    FMUL,
    FDIV,
    FNEG,

    I2F,
    F2I,

    EQ,
    NE,
    LT,
    LE,

    FEQ,
    FNE,
    FLT,
    FLE,

    IN,
    FIN,

    PR,
    FPR,
    CPR,

    NOT,
    BAND,
    BOR,
    BXOR,
    SHL,
    SHR,

    CALL,
    RET,

    ALLOC,
    FREE,

    LOAD8,
    STORE8,
    LOAD64,
    STORE64,

    OPCODE_COUNT,
};
