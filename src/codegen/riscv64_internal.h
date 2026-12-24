#ifndef RISCV64_INTERNAL_H
#define RISCV64_INTERNAL_H

#include "lib.h"

// clang-format off
#define REG_LIST_INT \
    REG_ZERO, REG_RA, REG_SP, REG_GP, REG_TP,                                         \
    REG_T0, REG_T1, REG_T2,                                                           \
    REG_S0, REG_S1,                                                                   \
    REG_A0, REG_A1, REG_A2, REG_A3, REG_A4, REG_A5, REG_A6, REG_A7,                   \
    REG_S2, REG_S3, REG_S4, REG_S5, REG_S6, REG_S7, REG_S8, REG_S9, REG_S10, REG_S11, \
    REG_T3, REG_T4, REG_T5, REG_T6

#define REG_LIST_FLOAT \
    REG_FT0, REG_FT1, REG_FT2, REG_FT3, REG_FT4, REG_FT5, REG_FT6, REG_FT7,                     \
    REG_FS0, REG_FS1,                                                                           \
    REG_FA0, REG_FA1, REG_FA2, REG_FA3, REG_FA4, REG_FA5, REG_FA6, REG_FA7,                     \
    REG_FS2, REG_FS3, REG_FS4, REG_FS5, REG_FS6, REG_FS7, REG_FS8, REG_FS9, REG_FS10, REG_FS11, \
    REG_FT8, REG_FT9, REG_FT10, REG_FT11

#define REG_LIST REG_LIST_INT, REG_LIST_FLOAT

#define INST_LIST_RV64I \
    INST_LUI, INST_AUIPC,                                                                               \
    INST_JAL, INST_JALR,                                                                                \
    INST_BEQ, INST_BNE, INST_BLT, INST_BGE, INST_BLTU, INST_BGEU,                                       \
    INST_LB, INST_LH, INST_LW, INST_LD, INST_LBU, INST_LHU, INST_LWU,                                   \
    INST_SB, INST_SH, INST_SW, INST_SD,                                                                 \
    INST_ADDI, INST_SLTI, INST_SLTIU, INST_XORI, INST_ORI, INST_ANDI, INST_SLLI, INST_SRLI, INST_SRAI,  \
    INST_ADD, INST_SUB, INST_SLL, INST_SLT, INST_SLTU, INST_XOR, INST_SRL, INST_SRA, INST_OR, INST_AND, \
    INST_ADDIW, INST_SLLIW, INST_SRLIW, INST_SRAIW,                                                     \
    INST_ADDW, INST_SUBW, INST_SLLW, INST_SRLW, INST_SRAW,                                              \
    INST_FENCE, INST_ECALL, INST_EBREAK

#define INST_LIST_M INST_MUL, INST_MULH, INST_MULHSU, INST_MULHU, INST_DIV, INST_DIVU, INST_REM, INST_REMU, INST_MULW, INST_DIVW, INST_DIVUW, INST_REMW, INST_REMUW

#define INST_LIST_F \
    INST_FLW, INST_FSW,                                               \
    INST_FMADD_S, INST_FMSUB_S, INST_FNMSUB_S, INST_FNMADD_S,         \
    INST_FADD_S, INST_FSUB_S, INST_FMUL_S, INST_FDIV_S, INST_FSQRT_S, \
    INST_FSGNJ_S, INST_FSGNJN_S, INST_FSGNJX_S,                       \
    INST_FMIN_S, INST_FMAX_S,                                         \
    INST_FEQ_S, INST_FLT_S, INST_FLE_S,                               \
    INST_FCLASS_S,                                                    \
    INST_FCVT_W_S, INST_FCVT_WU_S, INST_FCVT_L_S, INST_FCVT_LU_S,     \
    INST_FCVT_S_W, INST_FCVT_S_WU, INST_FCVT_S_L, INST_FCVT_S_LU,     \
    INST_FMV_X_W, INST_FMV_W_X

#define INST_LIST_D \
    INST_FLD, INST_FSD,                                               \
    INST_FMADD_D, INST_FMSUB_D, INST_FNMSUB_D, INST_FNMADD_D,         \
    INST_FADD_D, INST_FSUB_D, INST_FMUL_D, INST_FDIV_D, INST_FSQRT_D, \
    INST_FSGNJ_D, INST_FSGNJN_D, INST_FSGNJX_D,                       \
    INST_FMIN_D, INST_FMAX_D,                                         \
    INST_FEQ_D, INST_FLT_D, INST_FLE_D,                               \
    INST_FCLASS_D,                                                    \
    INST_FCVT_W_D, INST_FCVT_WU_D, INST_FCVT_L_D, INST_FCVT_LU_D,     \
    INST_FCVT_D_W, INST_FCVT_D_WU, INST_FCVT_D_L, INST_FCVT_D_LU,     \
    INST_FCVT_S_D, INST_FCVT_D_S,                                     \
    INST_FMV_X_D, INST_FMV_D_X

// expanded by the assembler, INST_LABEL is a label definition `name:`
#define INST_LIST_PSEUDO INST_LABEL, INST_LI, INST_LA, INST_MV, INST_CALL, INST_RET, INST_J, INST_BEQZ, INST_BNEZ

#define INST_LIST INST_LIST_RV64I, INST_LIST_M, INST_LIST_F, INST_LIST_D, INST_LIST_PSEUDO
// clang-format on

typedef enum InstructionKind { INST_LIST } InstructionKind;
typedef enum Register { REG_LIST } Register;

typedef enum RoundingMode {
    ROUND_RNE = 0,  // To nearest, ties to even
    ROUND_RTZ = 1,  // Toward zero, used by C float-to-int casts
    ROUND_RDN = 2,  // Down
    ROUND_RUP = 3,  // Up
    ROUND_RMM = 4,  // To nearest, ties away from zero
    ROUND_DYN = 7   // Use mode in fcsr
} RoundingMode;

typedef enum OperandKind {
    OPERAND_REG,
    OPERAND_IMM,
    OPERAND_LABEL,
    OPERAND_ROUND,
} OperandKind;

typedef struct Operand {
    OperandKind kind;
    union {
        Register reg;
        int64_t imm;
        string label;
        RoundingMode round;
    };
} Operand;

typedef struct Instruction {
    InstructionKind kind;
    size_t operand_count;
    Operand operands[5];
} Instruction;

#endif  // RISCV64_INTERNAL_H
