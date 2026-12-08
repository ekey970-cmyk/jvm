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
    NEG,
    IDIV,
    IMOD,
    UDIV,
    UMOD,

    FADD,
    FSUB,
    FMUL,
    FDIV,
    FNEG,

    I2F,
    F2I,
    U2F,
    F2U,

    EQ,
    NE,
    ILT,
    ILE,
    ULT,
    ULE,

    FEQ,
    FNE,
    FLT,
    FLE,

    IIN,
    UIN,
    FIN,
    CIN,

    IPR,
    UPR,
    FPR,
    CPR,

    NOT,
    BAND,
    BOR,
    BXOR,
    SHL,
    ISHR,
    USHR,

    IEXT,
    UEXT,
    F32,

    CALL,
    RET,

    ALLOC,
    FREE,

    LOAD8,
    STORE8,
    LOAD16,
    STORE16,
    LOAD32,
    STORE32,
    LOAD64,
    STORE64,

    OPCODE_COUNT,
};
