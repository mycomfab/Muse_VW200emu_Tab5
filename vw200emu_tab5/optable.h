// S1C88 opcode decode table — generated from web/optable.js (do not edit).
// v2: enum head/operand/condition codes; no format strings at runtime.
#pragma once
#include <cstdint>
#include <cstddef>
enum OpHead : uint8_t { H_NONE = 0, H_NOP, H_HALT, H_SLP, H_LD, H_ADD, H_ADC, H_SUB, H_SBC, H_AND, H_OR, H_XOR, H_CP, H_INC, H_DEC, H_SLA, H_SLL, H_SRA, H_SRL, H_RL, H_RLC, H_RR, H_RRC, H_CPL, H_NEG, H_BIT, H_EX, H_SWAP, H_MLT, H_DIV, H_PACK, H_UPCK, H_SEP, H_PUSH, H_POP, H_CALL, H_CARS, H_CARL, H_RET, H_RETS, H_RETE, H_INT, H_JP, H_JRS, H_JRL, H_DJR };
enum OpKind : uint8_t { K_NONE, K_A, K_B, K_H, K_L, K_BA, K_HL, K_IX, K_IY, K_SP, K_PC, K_BR, K_EP, K_XP, K_YP, K_NB, K_SC, K_IMM0, K_IMM1, K_IMM4, K_M_HL, K_M_IX, K_M_IY, K_M_IXL, K_M_IYL, K_M_IXD, K_M_IYD, K_M_BR0, K_M_DIR, K_M_SPD, K_M_VEC, K_ALL, K_ALE, K_IP };
enum OpCond : uint8_t { C_NONE, C_Z, C_NZ, C_C, C_NC, C_V, C_NV, C_P, C_M, C_LT, C_LE, C_GT, C_GE, C_F0, C_F1, C_F2, C_F3, C_NF0, C_NF1, C_NF2, C_NF3 };
struct OpPh { uint8_t id; uint8_t off; };
struct OpEntry {
  uint8_t head;  // OpHead, 0 = undefined opcode
  uint8_t dst;   // OpKind
  uint8_t src;   // OpKind
  uint8_t cond;  // OpCond (branches)
  uint8_t len;
  uint8_t phCount;
  OpPh ph[4];
};
static const OpEntry OPTABLE_MAIN[256] = {
  {H_ADD, K_A, K_A, C_NONE, 1, 0, {}}, // ADD A,A
  {H_ADD, K_A, K_B, C_NONE, 1, 0, {}}, // ADD A,B
  {H_ADD, K_A, K_IMM0, C_NONE, 2, 1, {{0,1}}}, // ADD A,#{0}h
  {H_ADD, K_A, K_M_HL, C_NONE, 1, 0, {}}, // ADD A,[HL]
  {H_ADD, K_A, K_M_BR0, C_NONE, 2, 1, {{0,1}}}, // ADD A,[BR:{0}h]
  {H_ADD, K_A, K_M_DIR, C_NONE, 3, 1, {{1,1}}}, // ADD A,[{1}h]
  {H_ADD, K_A, K_M_IX, C_NONE, 1, 0, {}}, // ADD A,[IX]
  {H_ADD, K_A, K_M_IY, C_NONE, 1, 0, {}}, // ADD A,[IY]
  {H_ADC, K_A, K_A, C_NONE, 1, 0, {}}, // ADC A,A
  {H_ADC, K_A, K_B, C_NONE, 1, 0, {}}, // ADC A,B
  {H_ADC, K_A, K_IMM0, C_NONE, 2, 1, {{0,1}}}, // ADC A,#{0}h
  {H_ADC, K_A, K_M_HL, C_NONE, 1, 0, {}}, // ADC A,[HL]
  {H_ADC, K_A, K_M_BR0, C_NONE, 2, 1, {{0,1}}}, // ADC A,[BR:{0}h]
  {H_ADC, K_A, K_M_DIR, C_NONE, 3, 1, {{1,1}}}, // ADC A,[{1}h]
  {H_ADC, K_A, K_M_IX, C_NONE, 1, 0, {}}, // ADC A,[IX]
  {H_ADC, K_A, K_M_IY, C_NONE, 1, 0, {}}, // ADC A,[IY]
  {H_SUB, K_A, K_A, C_NONE, 1, 0, {}}, // SUB A,A
  {H_SUB, K_A, K_B, C_NONE, 1, 0, {}}, // SUB A,B
  {H_SUB, K_A, K_IMM0, C_NONE, 2, 1, {{0,1}}}, // SUB A,#{0}h
  {H_SUB, K_A, K_M_HL, C_NONE, 1, 0, {}}, // SUB A,[HL]
  {H_SUB, K_A, K_M_BR0, C_NONE, 2, 1, {{0,1}}}, // SUB A,[BR:{0}h]
  {H_SUB, K_A, K_M_DIR, C_NONE, 3, 1, {{1,1}}}, // SUB A,[{1}h]
  {H_SUB, K_A, K_M_IX, C_NONE, 1, 0, {}}, // SUB A,[IX]
  {H_SUB, K_A, K_M_IY, C_NONE, 1, 0, {}}, // SUB A,[IY]
  {H_SBC, K_A, K_A, C_NONE, 1, 0, {}}, // SBC A,A
  {H_SBC, K_A, K_B, C_NONE, 1, 0, {}}, // SBC A,B
  {H_SBC, K_A, K_IMM0, C_NONE, 2, 1, {{0,1}}}, // SBC A,#{0}h
  {H_SBC, K_A, K_M_HL, C_NONE, 1, 0, {}}, // SBC A,[HL]
  {H_SBC, K_A, K_M_BR0, C_NONE, 2, 1, {{0,1}}}, // SBC A,[BR:{0}h]
  {H_SBC, K_A, K_M_DIR, C_NONE, 3, 1, {{1,1}}}, // SBC A,[{1}h]
  {H_SBC, K_A, K_M_IX, C_NONE, 1, 0, {}}, // SBC A,[IX]
  {H_SBC, K_A, K_M_IY, C_NONE, 1, 0, {}}, // SBC A,[IY]
  {H_AND, K_A, K_A, C_NONE, 1, 0, {}}, // AND A,A
  {H_AND, K_A, K_B, C_NONE, 1, 0, {}}, // AND A,B
  {H_AND, K_A, K_IMM0, C_NONE, 2, 1, {{0,1}}}, // AND A,#{0}h
  {H_AND, K_A, K_M_HL, C_NONE, 1, 0, {}}, // AND A,[HL]
  {H_AND, K_A, K_M_BR0, C_NONE, 2, 1, {{0,1}}}, // AND A,[BR:{0}h]
  {H_AND, K_A, K_M_DIR, C_NONE, 3, 1, {{1,1}}}, // AND A,[{1}h]
  {H_AND, K_A, K_M_IX, C_NONE, 1, 0, {}}, // AND A,[IX]
  {H_AND, K_A, K_M_IY, C_NONE, 1, 0, {}}, // AND A,[IY]
  {H_OR, K_A, K_A, C_NONE, 1, 0, {}}, // OR A,A
  {H_OR, K_A, K_B, C_NONE, 1, 0, {}}, // OR A,B
  {H_OR, K_A, K_IMM0, C_NONE, 2, 1, {{0,1}}}, // OR A,#{0}h
  {H_OR, K_A, K_M_HL, C_NONE, 1, 0, {}}, // OR A,[HL]
  {H_OR, K_A, K_M_BR0, C_NONE, 2, 1, {{0,1}}}, // OR A,[BR:{0}h]
  {H_OR, K_A, K_M_DIR, C_NONE, 3, 1, {{1,1}}}, // OR A,[{1}h]
  {H_OR, K_A, K_M_IX, C_NONE, 1, 0, {}}, // OR A,[IX]
  {H_OR, K_A, K_M_IY, C_NONE, 1, 0, {}}, // OR A,[IY]
  {H_CP, K_A, K_A, C_NONE, 1, 0, {}}, // CP A,A
  {H_CP, K_A, K_B, C_NONE, 1, 0, {}}, // CP A,B
  {H_CP, K_A, K_IMM0, C_NONE, 2, 1, {{0,1}}}, // CP A,#{0}h
  {H_CP, K_A, K_M_HL, C_NONE, 1, 0, {}}, // CP A,[HL]
  {H_CP, K_A, K_M_BR0, C_NONE, 2, 1, {{0,1}}}, // CP A,[BR:{0}h]
  {H_CP, K_A, K_M_DIR, C_NONE, 3, 1, {{1,1}}}, // CP A,[{1}h]
  {H_CP, K_A, K_M_IX, C_NONE, 1, 0, {}}, // CP A,[IX]
  {H_CP, K_A, K_M_IY, C_NONE, 1, 0, {}}, // CP A,[IY]
  {H_XOR, K_A, K_A, C_NONE, 1, 0, {}}, // XOR A,A
  {H_XOR, K_A, K_B, C_NONE, 1, 0, {}}, // XOR A,B
  {H_XOR, K_A, K_IMM0, C_NONE, 2, 1, {{0,1}}}, // XOR A,#{0}h
  {H_XOR, K_A, K_M_HL, C_NONE, 1, 0, {}}, // XOR A,[HL]
  {H_XOR, K_A, K_M_BR0, C_NONE, 2, 1, {{0,1}}}, // XOR A,[BR:{0}h]
  {H_XOR, K_A, K_M_DIR, C_NONE, 3, 1, {{1,1}}}, // XOR A,[{1}h]
  {H_XOR, K_A, K_M_IX, C_NONE, 1, 0, {}}, // XOR A,[IX]
  {H_XOR, K_A, K_M_IY, C_NONE, 1, 0, {}}, // XOR A,[IY]
  {H_LD, K_A, K_A, C_NONE, 1, 0, {}}, // LD A,A
  {H_LD, K_A, K_B, C_NONE, 1, 0, {}}, // LD A,B
  {H_LD, K_A, K_L, C_NONE, 1, 0, {}}, // LD A,L
  {H_LD, K_A, K_H, C_NONE, 1, 0, {}}, // LD A,H
  {H_LD, K_A, K_M_BR0, C_NONE, 2, 1, {{0,1}}}, // LD A,[BR:{0}h]
  {H_LD, K_A, K_M_HL, C_NONE, 1, 0, {}}, // LD A,[HL]
  {H_LD, K_A, K_M_IX, C_NONE, 1, 0, {}}, // LD A,[IX]
  {H_LD, K_A, K_M_IY, C_NONE, 1, 0, {}}, // LD A,[IY]
  {H_LD, K_B, K_A, C_NONE, 1, 0, {}}, // LD B,A
  {H_LD, K_B, K_B, C_NONE, 1, 0, {}}, // LD B,B
  {H_LD, K_B, K_L, C_NONE, 1, 0, {}}, // LD B,L
  {H_LD, K_B, K_H, C_NONE, 1, 0, {}}, // LD B,H
  {H_LD, K_B, K_M_BR0, C_NONE, 2, 1, {{0,1}}}, // LD B,[BR:{0}h]
  {H_LD, K_B, K_M_HL, C_NONE, 1, 0, {}}, // LD B,[HL]
  {H_LD, K_B, K_M_IX, C_NONE, 1, 0, {}}, // LD B,[IX]
  {H_LD, K_B, K_M_IY, C_NONE, 1, 0, {}}, // LD B,[IY]
  {H_LD, K_L, K_A, C_NONE, 1, 0, {}}, // LD L,A
  {H_LD, K_L, K_B, C_NONE, 1, 0, {}}, // LD L,B
  {H_LD, K_L, K_L, C_NONE, 1, 0, {}}, // LD L,L
  {H_LD, K_L, K_H, C_NONE, 1, 0, {}}, // LD L,H
  {H_LD, K_L, K_M_BR0, C_NONE, 2, 1, {{0,1}}}, // LD L,[BR:{0}h]
  {H_LD, K_L, K_M_HL, C_NONE, 1, 0, {}}, // LD L,[HL]
  {H_LD, K_L, K_M_IX, C_NONE, 1, 0, {}}, // LD L,[IX]
  {H_LD, K_L, K_M_IY, C_NONE, 1, 0, {}}, // LD L,[IY]
  {H_LD, K_H, K_A, C_NONE, 1, 0, {}}, // LD H,A
  {H_LD, K_H, K_B, C_NONE, 1, 0, {}}, // LD H,B
  {H_LD, K_H, K_L, C_NONE, 1, 0, {}}, // LD H,L
  {H_LD, K_H, K_H, C_NONE, 1, 0, {}}, // LD H,H
  {H_LD, K_H, K_M_BR0, C_NONE, 2, 1, {{0,1}}}, // LD H,[BR:{0}h]
  {H_LD, K_H, K_M_HL, C_NONE, 1, 0, {}}, // LD H,[HL]
  {H_LD, K_H, K_M_IX, C_NONE, 1, 0, {}}, // LD H,[IX]
  {H_LD, K_H, K_M_IY, C_NONE, 1, 0, {}}, // LD H,[IY]
  {H_LD, K_M_IX, K_A, C_NONE, 1, 0, {}}, // LD [IX],A
  {H_LD, K_M_IX, K_B, C_NONE, 1, 0, {}}, // LD [IX],B
  {H_LD, K_M_IX, K_L, C_NONE, 1, 0, {}}, // LD [IX],L
  {H_LD, K_M_IX, K_H, C_NONE, 1, 0, {}}, // LD [IX],H
  {H_LD, K_M_IX, K_M_BR0, C_NONE, 2, 1, {{0,1}}}, // LD [IX],[BR:{0}h]
  {H_LD, K_M_IX, K_M_HL, C_NONE, 1, 0, {}}, // LD [IX],[HL]
  {H_LD, K_M_IX, K_M_IX, C_NONE, 1, 0, {}}, // LD [IX],[IX]
  {H_LD, K_M_IX, K_M_IY, C_NONE, 1, 0, {}}, // LD [IX],[IY]
  {H_LD, K_M_HL, K_A, C_NONE, 1, 0, {}}, // LD [HL],A
  {H_LD, K_M_HL, K_B, C_NONE, 1, 0, {}}, // LD [HL],B
  {H_LD, K_M_HL, K_L, C_NONE, 1, 0, {}}, // LD [HL],L
  {H_LD, K_M_HL, K_H, C_NONE, 1, 0, {}}, // LD [HL],H
  {H_LD, K_M_HL, K_M_BR0, C_NONE, 2, 1, {{0,1}}}, // LD [HL],[BR:{0}h]
  {H_LD, K_M_HL, K_M_HL, C_NONE, 1, 0, {}}, // LD [HL],[HL]
  {H_LD, K_M_HL, K_M_IX, C_NONE, 1, 0, {}}, // LD [HL],[IX]
  {H_LD, K_M_HL, K_M_IY, C_NONE, 1, 0, {}}, // LD [HL],[IY]
  {H_LD, K_M_IY, K_A, C_NONE, 1, 0, {}}, // LD [IY],A
  {H_LD, K_M_IY, K_B, C_NONE, 1, 0, {}}, // LD [IY],B
  {H_LD, K_M_IY, K_L, C_NONE, 1, 0, {}}, // LD [IY],L
  {H_LD, K_M_IY, K_H, C_NONE, 1, 0, {}}, // LD [IY],H
  {H_LD, K_M_IY, K_M_BR0, C_NONE, 2, 1, {{0,1}}}, // LD [IY],[BR:{0}h]
  {H_LD, K_M_IY, K_M_HL, C_NONE, 1, 0, {}}, // LD [IY],[HL]
  {H_LD, K_M_IY, K_M_IX, C_NONE, 1, 0, {}}, // LD [IY],[IX]
  {H_LD, K_M_IY, K_M_IY, C_NONE, 1, 0, {}}, // LD [IY],[IY]
  {H_LD, K_M_BR0, K_A, C_NONE, 2, 1, {{0,1}}}, // LD [BR:{0}h],A
  {H_LD, K_M_BR0, K_B, C_NONE, 2, 1, {{0,1}}}, // LD [BR:{0}h],B
  {H_LD, K_M_BR0, K_L, C_NONE, 2, 1, {{0,1}}}, // LD [BR:{0}h],L
  {H_LD, K_M_BR0, K_H, C_NONE, 2, 1, {{0,1}}}, // LD [BR:{0}h],H
  {0, 0, 0, 0, 0, 0, {}},
  {H_LD, K_M_BR0, K_M_HL, C_NONE, 2, 1, {{0,1}}}, // LD [BR:{0}h],[HL]
  {H_LD, K_M_BR0, K_M_IX, C_NONE, 2, 1, {{0,1}}}, // LD [BR:{0}h],[IX]
  {H_LD, K_M_BR0, K_M_IY, C_NONE, 2, 1, {{0,1}}}, // LD [BR:{0}h],[IY]
  {H_INC, K_A, K_NONE, C_NONE, 1, 0, {}}, // INC A
  {H_INC, K_B, K_NONE, C_NONE, 1, 0, {}}, // INC B
  {H_INC, K_L, K_NONE, C_NONE, 1, 0, {}}, // INC L
  {H_INC, K_H, K_NONE, C_NONE, 1, 0, {}}, // INC H
  {H_INC, K_BR, K_NONE, C_NONE, 1, 0, {}}, // INC BR
  {H_INC, K_M_BR0, K_NONE, C_NONE, 2, 1, {{0,1}}}, // INC [BR:{0}h]
  {H_INC, K_M_HL, K_NONE, C_NONE, 1, 0, {}}, // INC [HL]
  {H_INC, K_SP, K_NONE, C_NONE, 1, 0, {}}, // INC SP
  {H_DEC, K_A, K_NONE, C_NONE, 1, 0, {}}, // DEC A
  {H_DEC, K_B, K_NONE, C_NONE, 1, 0, {}}, // DEC B
  {H_DEC, K_L, K_NONE, C_NONE, 1, 0, {}}, // DEC L
  {H_DEC, K_H, K_NONE, C_NONE, 1, 0, {}}, // DEC H
  {H_DEC, K_BR, K_NONE, C_NONE, 1, 0, {}}, // DEC BR
  {H_DEC, K_M_BR0, K_NONE, C_NONE, 2, 1, {{0,1}}}, // DEC [BR:{0}h]
  {H_DEC, K_M_HL, K_NONE, C_NONE, 1, 0, {}}, // DEC [HL]
  {H_DEC, K_SP, K_NONE, C_NONE, 1, 0, {}}, // DEC SP
  {H_INC, K_BA, K_NONE, C_NONE, 1, 0, {}}, // INC BA
  {H_INC, K_HL, K_NONE, C_NONE, 1, 0, {}}, // INC HL
  {H_INC, K_IX, K_NONE, C_NONE, 1, 0, {}}, // INC IX
  {H_INC, K_IY, K_NONE, C_NONE, 1, 0, {}}, // INC IY
  {H_BIT, K_A, K_B, C_NONE, 1, 0, {}}, // BIT A,B
  {H_BIT, K_M_HL, K_IMM0, C_NONE, 2, 1, {{0,1}}}, // BIT [HL],#{0}h
  {H_BIT, K_A, K_IMM0, C_NONE, 2, 1, {{0,1}}}, // BIT A,#{0}h
  {H_BIT, K_B, K_IMM0, C_NONE, 2, 1, {{0,1}}}, // BIT B,#{0}h
  {H_DEC, K_BA, K_NONE, C_NONE, 1, 0, {}}, // DEC BA
  {H_DEC, K_HL, K_NONE, C_NONE, 1, 0, {}}, // DEC HL
  {H_DEC, K_IX, K_NONE, C_NONE, 1, 0, {}}, // DEC IX
  {H_DEC, K_IY, K_NONE, C_NONE, 1, 0, {}}, // DEC IY
  {H_AND, K_SC, K_IMM0, C_NONE, 2, 1, {{0,1}}}, // AND SC,#{0}h
  {H_OR, K_SC, K_IMM0, C_NONE, 2, 1, {{0,1}}}, // OR SC,#{0}h
  {H_XOR, K_SC, K_IMM0, C_NONE, 2, 1, {{0,1}}}, // XOR SC,#{0}h
  {H_LD, K_SC, K_IMM0, C_NONE, 2, 1, {{0,1}}}, // LD SC,#{0}h
  {H_PUSH, K_BA, K_NONE, C_NONE, 1, 0, {}}, // PUSH BA
  {H_PUSH, K_HL, K_NONE, C_NONE, 1, 0, {}}, // PUSH HL
  {H_PUSH, K_IX, K_NONE, C_NONE, 1, 0, {}}, // PUSH IX
  {H_PUSH, K_IY, K_NONE, C_NONE, 1, 0, {}}, // PUSH IY
  {H_PUSH, K_BR, K_NONE, C_NONE, 1, 0, {}}, // PUSH BR
  {H_PUSH, K_EP, K_NONE, C_NONE, 1, 0, {}}, // PUSH EP
  {H_PUSH, K_IP, K_NONE, C_NONE, 1, 0, {}}, // PUSH IP
  {H_PUSH, K_SC, K_NONE, C_NONE, 1, 0, {}}, // PUSH SC
  {H_POP, K_BA, K_NONE, C_NONE, 1, 0, {}}, // POP BA
  {H_POP, K_HL, K_NONE, C_NONE, 1, 0, {}}, // POP HL
  {H_POP, K_IX, K_NONE, C_NONE, 1, 0, {}}, // POP IX
  {H_POP, K_IY, K_NONE, C_NONE, 1, 0, {}}, // POP IY
  {H_POP, K_BR, K_NONE, C_NONE, 1, 0, {}}, // POP BR
  {H_POP, K_EP, K_NONE, C_NONE, 1, 0, {}}, // POP EP
  {H_POP, K_IP, K_NONE, C_NONE, 1, 0, {}}, // POP IP
  {H_POP, K_SC, K_NONE, C_NONE, 1, 0, {}}, // POP SC
  {H_LD, K_A, K_IMM0, C_NONE, 2, 1, {{0,1}}}, // LD A,#{0}h
  {H_LD, K_B, K_IMM0, C_NONE, 2, 1, {{0,1}}}, // LD B,#{0}h
  {H_LD, K_L, K_IMM0, C_NONE, 2, 1, {{0,1}}}, // LD L,#{0}h
  {H_LD, K_H, K_IMM0, C_NONE, 2, 1, {{0,1}}}, // LD H,#{0}h
  {H_LD, K_BR, K_IMM0, C_NONE, 2, 1, {{0,1}}}, // LD BR,#{0}h
  {H_LD, K_M_HL, K_IMM0, C_NONE, 2, 1, {{0,1}}}, // LD [HL],#{0}h
  {H_LD, K_M_IX, K_IMM0, C_NONE, 2, 1, {{0,1}}}, // LD [IX],#{0}h
  {H_LD, K_M_IY, K_IMM0, C_NONE, 2, 1, {{0,1}}}, // LD [IY],#{0}h
  {H_LD, K_BA, K_M_DIR, C_NONE, 3, 1, {{1,1}}}, // LD BA,[{1}h]
  {H_LD, K_HL, K_M_DIR, C_NONE, 3, 1, {{1,1}}}, // LD HL,[{1}h]
  {H_LD, K_IX, K_M_DIR, C_NONE, 3, 1, {{1,1}}}, // LD IX,[{1}h]
  {H_LD, K_IY, K_M_DIR, C_NONE, 3, 1, {{1,1}}}, // LD IY,[{1}h]
  {H_LD, K_M_DIR, K_BA, C_NONE, 3, 1, {{1,1}}}, // LD [{1}h],BA
  {H_LD, K_M_DIR, K_HL, C_NONE, 3, 1, {{1,1}}}, // LD [{1}h],HL
  {H_LD, K_M_DIR, K_IX, C_NONE, 3, 1, {{1,1}}}, // LD [{1}h],IX
  {H_LD, K_M_DIR, K_IY, C_NONE, 3, 1, {{1,1}}}, // LD [{1}h],IY
  {H_ADD, K_BA, K_IMM1, C_NONE, 3, 1, {{1,1}}}, // ADD BA,#{1}h
  {H_ADD, K_HL, K_IMM1, C_NONE, 3, 1, {{1,1}}}, // ADD HL,#{1}h
  {H_ADD, K_IX, K_IMM1, C_NONE, 3, 1, {{1,1}}}, // ADD IX,#{1}h
  {H_ADD, K_IY, K_IMM1, C_NONE, 3, 1, {{1,1}}}, // ADD IY,#{1}h
  {H_LD, K_BA, K_IMM1, C_NONE, 3, 1, {{1,1}}}, // LD BA,#{1}h
  {H_LD, K_HL, K_IMM1, C_NONE, 3, 1, {{1,1}}}, // LD HL,#{1}h
  {H_LD, K_IX, K_IMM1, C_NONE, 3, 1, {{1,1}}}, // LD IX,#{1}h
  {H_LD, K_IY, K_IMM1, C_NONE, 3, 1, {{1,1}}}, // LD IY,#{1}h
  {H_EX, K_BA, K_HL, C_NONE, 1, 0, {}}, // EX BA,HL
  {H_EX, K_BA, K_IX, C_NONE, 1, 0, {}}, // EX BA,IX
  {H_EX, K_BA, K_IY, C_NONE, 1, 0, {}}, // EX BA,IY
  {H_EX, K_BA, K_SP, C_NONE, 1, 0, {}}, // EX BA,SP
  {H_EX, K_A, K_B, C_NONE, 1, 0, {}}, // EX A,B
  {H_EX, K_A, K_M_HL, C_NONE, 1, 0, {}}, // EX A,[HL]
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {H_SUB, K_BA, K_IMM1, C_NONE, 3, 1, {{1,1}}}, // SUB BA,#{1}h
  {H_SUB, K_HL, K_IMM1, C_NONE, 3, 1, {{1,1}}}, // SUB HL,#{1}h
  {H_SUB, K_IX, K_IMM1, C_NONE, 3, 1, {{1,1}}}, // SUB IX,#{1}h
  {H_SUB, K_IY, K_IMM1, C_NONE, 3, 1, {{1,1}}}, // SUB IY,#{1}h
  {H_CP, K_BA, K_IMM1, C_NONE, 3, 1, {{1,1}}}, // CP BA,#{1}h
  {H_CP, K_HL, K_IMM1, C_NONE, 3, 1, {{1,1}}}, // CP HL,#{1}h
  {H_CP, K_IX, K_IMM1, C_NONE, 3, 1, {{1,1}}}, // CP IX,#{1}h
  {H_CP, K_IY, K_IMM1, C_NONE, 3, 1, {{1,1}}}, // CP IY,#{1}h
  {H_AND, K_M_BR0, K_IMM4, C_NONE, 3, 2, {{0,1},{4,2}}}, // AND [BR:{0}h],#{4}h
  {H_OR, K_M_BR0, K_IMM4, C_NONE, 3, 2, {{0,1},{4,2}}}, // OR [BR:{0}h],#{4}h
  {H_XOR, K_M_BR0, K_IMM4, C_NONE, 3, 2, {{0,1},{4,2}}}, // XOR [BR:{0}h],#{4}h
  {H_CP, K_M_BR0, K_IMM4, C_NONE, 3, 2, {{0,1},{4,2}}}, // CP [BR:{0}h],#{4}h
  {H_BIT, K_M_BR0, K_IMM4, C_NONE, 3, 2, {{0,1},{4,2}}}, // BIT [BR:{0}h],#{4}h
  {H_LD, K_M_BR0, K_IMM4, C_NONE, 3, 2, {{0,1},{4,2}}}, // LD [BR:{0}h],#{4}h
  {H_PACK, K_NONE, K_NONE, C_NONE, 1, 0, {}}, // PACK
  {H_UPCK, K_NONE, K_NONE, C_NONE, 1, 0, {}}, // UPCK
  {H_CARS, K_NONE, K_NONE, C_C, 2, 1, {{2,1}}}, // CARS C,{2}
  {H_CARS, K_NONE, K_NONE, C_NC, 2, 1, {{2,1}}}, // CARS NC,{2}
  {H_CARS, K_NONE, K_NONE, C_Z, 2, 1, {{2,1}}}, // CARS Z,{2}
  {H_CARS, K_NONE, K_NONE, C_NZ, 2, 1, {{2,1}}}, // CARS NZ,{2}
  {H_JRS, K_NONE, K_NONE, C_C, 2, 1, {{2,1}}}, // JRS C,{2}
  {H_JRS, K_NONE, K_NONE, C_NC, 2, 1, {{2,1}}}, // JRS NC,{2}
  {H_JRS, K_NONE, K_NONE, C_Z, 2, 1, {{2,1}}}, // JRS Z,{2}
  {H_JRS, K_NONE, K_NONE, C_NZ, 2, 1, {{2,1}}}, // JRS NZ,{2}
  {H_CARL, K_NONE, K_NONE, C_C, 3, 1, {{3,1}}}, // CARL C,{3}h
  {H_CARL, K_NONE, K_NONE, C_NC, 3, 1, {{3,1}}}, // CARL NC,{3}h
  {H_CARL, K_NONE, K_NONE, C_Z, 3, 1, {{3,1}}}, // CARL Z,{3}h
  {H_CARL, K_NONE, K_NONE, C_NZ, 3, 1, {{3,1}}}, // CARL NZ,{3}h
  {H_JRL, K_NONE, K_NONE, C_C, 3, 1, {{3,1}}}, // JRL C,{3}h
  {H_JRL, K_NONE, K_NONE, C_NC, 3, 1, {{3,1}}}, // JRL NC,{3}h
  {H_JRL, K_NONE, K_NONE, C_Z, 3, 1, {{3,1}}}, // JRL Z,{3}h
  {H_JRL, K_NONE, K_NONE, C_NZ, 3, 1, {{3,1}}}, // JRL NZ,{3}h
  {H_CARS, K_NONE, K_NONE, C_NONE, 2, 1, {{2,1}}}, // CARS {2}
  {H_JRS, K_NONE, K_NONE, C_NONE, 2, 1, {{2,1}}}, // JRS {2}
  {H_CARL, K_NONE, K_NONE, C_NONE, 3, 1, {{3,1}}}, // CARL {3}
  {H_JRL, K_NONE, K_NONE, C_NONE, 3, 1, {{3,1}}}, // JRL {3}
  {H_JP, K_HL, K_NONE, C_NONE, 1, 0, {}}, // JP HL
  {H_DJR, K_NONE, K_NONE, C_NONE, 2, 1, {{2,1}}}, // DJR NZ,{2}
  {H_SWAP, K_A, K_NONE, C_NONE, 1, 0, {}}, // SWAP A
  {H_SWAP, K_M_HL, K_NONE, C_NONE, 1, 0, {}}, // SWAP [HL]
  {H_RET, K_NONE, K_NONE, C_NONE, 1, 0, {}}, // RET
  {H_RETE, K_NONE, K_NONE, C_NONE, 1, 0, {}}, // RETE
  {H_RETS, K_NONE, K_NONE, C_NONE, 1, 0, {}}, // RETS
  {H_CALL, K_M_DIR, K_NONE, C_NONE, 3, 1, {{1,1}}}, // CALL [{1}h]
  {H_INT, K_M_VEC, K_NONE, C_NONE, 2, 1, {{0,1}}}, // INT [{0}h]
  {H_JP, K_M_VEC, K_NONE, C_NONE, 2, 1, {{0,1}}}, // JP [{0}h]
  {0, 0, 0, 0, 0, 0, {}},
  {H_NOP, K_NONE, K_NONE, C_NONE, 1, 0, {}}, // NOP
};
static const OpEntry OPTABLE_CE[256] = {
  {H_ADD, K_A, K_M_IXD, C_NONE, 3, 1, {{2,2}}}, // ADD A,[IX+{2}h]
  {H_ADD, K_A, K_M_IYD, C_NONE, 3, 1, {{2,2}}}, // ADD A,[IY+{2}h]
  {H_ADD, K_A, K_M_IXL, C_NONE, 2, 0, {}}, // ADD A,[IX+L]
  {H_ADD, K_A, K_M_IYL, C_NONE, 2, 0, {}}, // ADD A,[IY+L]
  {H_ADD, K_M_HL, K_A, C_NONE, 2, 0, {}}, // ADD [HL],A
  {H_ADD, K_M_HL, K_IMM0, C_NONE, 3, 1, {{0,2}}}, // ADD [HL],#{0}h
  {H_ADD, K_M_HL, K_M_IX, C_NONE, 2, 0, {}}, // ADD [HL],[IX]
  {H_ADD, K_M_HL, K_M_IY, C_NONE, 2, 0, {}}, // ADD [HL],[IY]
  {H_ADC, K_A, K_M_IXD, C_NONE, 3, 1, {{2,2}}}, // ADC A,[IX+{2}h]
  {H_ADC, K_A, K_M_IYD, C_NONE, 3, 1, {{2,2}}}, // ADC A,[IY+{2}h]
  {H_ADC, K_A, K_M_IXL, C_NONE, 2, 0, {}}, // ADC A,[IX+L]
  {H_ADC, K_A, K_M_IYL, C_NONE, 2, 0, {}}, // ADC A,[IY+L]
  {H_ADC, K_M_HL, K_A, C_NONE, 2, 0, {}}, // ADC [HL],A
  {H_ADC, K_M_HL, K_IMM0, C_NONE, 3, 1, {{0,2}}}, // ADC [HL],#{0}h
  {H_ADC, K_M_HL, K_M_IX, C_NONE, 2, 0, {}}, // ADC [HL],[IX]
  {H_ADC, K_M_HL, K_M_IY, C_NONE, 2, 0, {}}, // ADC [HL],[IY]
  {H_SUB, K_A, K_M_IXD, C_NONE, 3, 1, {{2,2}}}, // SUB A,[IX+{2}h]
  {H_SUB, K_A, K_M_IYD, C_NONE, 3, 1, {{2,2}}}, // SUB A,[IY+{2}h]
  {H_SUB, K_A, K_M_IXL, C_NONE, 2, 0, {}}, // SUB A,[IX+L]
  {H_SUB, K_A, K_M_IYL, C_NONE, 2, 0, {}}, // SUB A,[IY+L]
  {H_SUB, K_M_HL, K_A, C_NONE, 2, 0, {}}, // SUB [HL],A
  {H_SUB, K_M_HL, K_IMM0, C_NONE, 3, 1, {{0,2}}}, // SUB [HL],#{0}h
  {H_SUB, K_M_HL, K_M_IX, C_NONE, 2, 0, {}}, // SUB [HL],[IX]
  {H_SUB, K_M_HL, K_M_IY, C_NONE, 2, 0, {}}, // SUB [HL],[IY]
  {H_SBC, K_A, K_M_IXD, C_NONE, 3, 1, {{2,2}}}, // SBC A,[IX+{2}h]
  {H_SBC, K_A, K_M_IYD, C_NONE, 3, 1, {{2,2}}}, // SBC A,[IY+{2}h]
  {H_SBC, K_A, K_M_IXL, C_NONE, 2, 0, {}}, // SBC A,[IX+L]
  {H_SBC, K_A, K_M_IYL, C_NONE, 2, 0, {}}, // SBC A,[IY+L]
  {H_SBC, K_M_HL, K_A, C_NONE, 2, 0, {}}, // SBC [HL],A
  {H_SBC, K_M_HL, K_IMM0, C_NONE, 3, 1, {{0,2}}}, // SBC [HL],#{0}h
  {H_SBC, K_M_HL, K_M_IX, C_NONE, 2, 0, {}}, // SBC [HL],[IX]
  {H_SBC, K_M_HL, K_M_IY, C_NONE, 2, 0, {}}, // SBC [HL],[IY]
  {H_AND, K_A, K_M_IXD, C_NONE, 3, 1, {{2,2}}}, // AND A,[IX+{2}h]
  {H_AND, K_A, K_M_IYD, C_NONE, 3, 1, {{2,2}}}, // AND A,[IY+{2}h]
  {H_AND, K_A, K_M_IXL, C_NONE, 2, 0, {}}, // AND A,[IX+L]
  {H_AND, K_A, K_M_IYL, C_NONE, 2, 0, {}}, // AND A,[IY+L]
  {H_AND, K_M_HL, K_A, C_NONE, 2, 0, {}}, // AND [HL],A
  {H_AND, K_M_HL, K_IMM0, C_NONE, 3, 1, {{0,2}}}, // AND [HL],#{0}h
  {H_AND, K_M_HL, K_M_IX, C_NONE, 2, 0, {}}, // AND [HL],[IX]
  {H_AND, K_M_HL, K_M_IY, C_NONE, 2, 0, {}}, // AND [HL],[IY]
  {H_OR, K_A, K_M_IXD, C_NONE, 3, 1, {{2,2}}}, // OR A,[IX+{2}h]
  {H_OR, K_A, K_M_IYD, C_NONE, 3, 1, {{2,2}}}, // OR A,[IY+{2}h]
  {H_OR, K_A, K_M_IXL, C_NONE, 2, 0, {}}, // OR A,[IX+L]
  {H_OR, K_A, K_M_IYL, C_NONE, 2, 0, {}}, // OR A,[IY+L]
  {H_OR, K_M_HL, K_A, C_NONE, 2, 0, {}}, // OR [HL],A
  {H_OR, K_M_HL, K_IMM0, C_NONE, 3, 1, {{0,2}}}, // OR [HL],#{0}h
  {H_OR, K_M_HL, K_M_IX, C_NONE, 2, 0, {}}, // OR [HL],[IX]
  {H_OR, K_M_HL, K_M_IY, C_NONE, 2, 0, {}}, // OR [HL],[IY]
  {H_CP, K_A, K_M_IXD, C_NONE, 3, 1, {{2,2}}}, // CP A,[IX+{2}h]
  {H_CP, K_A, K_M_IYD, C_NONE, 3, 1, {{2,2}}}, // CP A,[IY+{2}h]
  {H_CP, K_A, K_M_IXL, C_NONE, 2, 0, {}}, // CP A,[IX+L]
  {H_CP, K_A, K_M_IYL, C_NONE, 2, 0, {}}, // CP A,[IY+L]
  {H_CP, K_M_HL, K_A, C_NONE, 2, 0, {}}, // CP [HL],A
  {H_CP, K_M_HL, K_IMM0, C_NONE, 3, 1, {{0,2}}}, // CP [HL],#{0}h
  {H_CP, K_M_HL, K_M_IX, C_NONE, 2, 0, {}}, // CP [HL],[IX]
  {H_CP, K_M_HL, K_M_IY, C_NONE, 2, 0, {}}, // CP [HL],[IY]
  {H_XOR, K_A, K_M_IXD, C_NONE, 3, 1, {{2,2}}}, // XOR A,[IX+{2}h]
  {H_XOR, K_A, K_M_IYD, C_NONE, 3, 1, {{2,2}}}, // XOR A,[IY+{2}h]
  {H_XOR, K_A, K_M_IXL, C_NONE, 2, 0, {}}, // XOR A,[IX+L]
  {H_XOR, K_A, K_M_IYL, C_NONE, 2, 0, {}}, // XOR A,[IY+L]
  {H_XOR, K_M_HL, K_A, C_NONE, 2, 0, {}}, // XOR [HL],A
  {H_XOR, K_M_HL, K_IMM0, C_NONE, 3, 1, {{0,2}}}, // XOR [HL],#{0}h
  {H_XOR, K_M_HL, K_M_IX, C_NONE, 2, 0, {}}, // XOR [HL],[IX]
  {H_XOR, K_M_HL, K_M_IY, C_NONE, 2, 0, {}}, // XOR [HL],[IY]
  {H_LD, K_A, K_M_IXD, C_NONE, 3, 1, {{2,2}}}, // LD A,[IX+{2}h]
  {H_LD, K_A, K_M_IYD, C_NONE, 3, 1, {{2,2}}}, // LD A,[IY+{2}h]
  {H_LD, K_A, K_M_IXL, C_NONE, 2, 0, {}}, // LD A,[IX+L]
  {H_LD, K_A, K_M_IYL, C_NONE, 2, 0, {}}, // LD A,[IY+L]
  {H_LD, K_M_IXD, K_A, C_NONE, 3, 1, {{2,2}}}, // LD [IX+{2}h],A
  {H_LD, K_M_IYD, K_A, C_NONE, 3, 1, {{2,2}}}, // LD [IY+{2}h],A
  {H_LD, K_M_IXL, K_A, C_NONE, 2, 0, {}}, // LD [IX+L],A
  {H_LD, K_M_IYL, K_A, C_NONE, 2, 0, {}}, // LD [IY+L],A
  {H_LD, K_B, K_M_IXD, C_NONE, 3, 1, {{2,2}}}, // LD B,[IX+{2}h]
  {H_LD, K_B, K_M_IYD, C_NONE, 3, 1, {{2,2}}}, // LD B,[IY+{2}h]
  {H_LD, K_B, K_M_IXL, C_NONE, 2, 0, {}}, // LD B,[IX+L]
  {H_LD, K_B, K_M_IYL, C_NONE, 2, 0, {}}, // LD B,[IY+L]
  {H_LD, K_M_IXD, K_B, C_NONE, 3, 1, {{2,2}}}, // LD [IX+{2}h],B
  {H_LD, K_M_IYD, K_B, C_NONE, 3, 1, {{2,2}}}, // LD [IY+{2}h],B
  {H_LD, K_M_IXL, K_B, C_NONE, 2, 0, {}}, // LD [IX+L],B
  {H_LD, K_M_IYL, K_B, C_NONE, 2, 0, {}}, // LD [IY+L],B
  {H_LD, K_L, K_M_IXD, C_NONE, 3, 1, {{2,2}}}, // LD L,[IX+{2}h]
  {H_LD, K_L, K_M_IYD, C_NONE, 3, 1, {{2,2}}}, // LD L,[IY+{2}h]
  {H_LD, K_L, K_M_IXL, C_NONE, 2, 0, {}}, // LD L,[IX+L]
  {H_LD, K_L, K_M_IYL, C_NONE, 2, 0, {}}, // LD L,[IY+L]
  {H_LD, K_M_IXD, K_L, C_NONE, 3, 1, {{2,2}}}, // LD [IX+{2}h],L
  {H_LD, K_M_IYD, K_L, C_NONE, 3, 1, {{2,2}}}, // LD [IY+{2}h],L
  {H_LD, K_M_IXL, K_L, C_NONE, 2, 0, {}}, // LD [IX+L],L
  {H_LD, K_M_IYL, K_L, C_NONE, 2, 0, {}}, // LD [IY+L],L
  {H_LD, K_H, K_M_IXD, C_NONE, 3, 1, {{2,2}}}, // LD H,[IX+{2}h]
  {H_LD, K_H, K_M_IYD, C_NONE, 3, 1, {{2,2}}}, // LD H,[IY+{2}h]
  {H_LD, K_H, K_M_IXL, C_NONE, 2, 0, {}}, // LD H,[IX+L]
  {H_LD, K_H, K_M_IYL, C_NONE, 2, 0, {}}, // LD H,[IY+L]
  {H_LD, K_M_IXD, K_H, C_NONE, 3, 1, {{2,2}}}, // LD [IX+{2}h],H
  {H_LD, K_M_IYD, K_H, C_NONE, 3, 1, {{2,2}}}, // LD [IY+{2}h],H
  {H_LD, K_M_IXL, K_H, C_NONE, 2, 0, {}}, // LD [IX+L],H
  {H_LD, K_M_IYL, K_H, C_NONE, 2, 0, {}}, // LD [IY+L],H
  {H_LD, K_M_HL, K_M_IXD, C_NONE, 3, 1, {{2,2}}}, // LD [HL],[IX+{2}h]
  {H_LD, K_M_HL, K_M_IYD, C_NONE, 3, 1, {{2,2}}}, // LD [HL],[IY+{2}h]
  {H_LD, K_M_HL, K_M_IXL, C_NONE, 2, 0, {}}, // LD [HL],[IX+L]
  {H_LD, K_M_HL, K_M_IYL, C_NONE, 2, 0, {}}, // LD [HL],[IY+L]
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {H_LD, K_M_IX, K_M_IXD, C_NONE, 3, 1, {{2,2}}}, // LD [IX],[IX+{2}h]
  {H_LD, K_M_IX, K_M_IYD, C_NONE, 3, 1, {{2,2}}}, // LD [IX],[IY+{2}h]
  {H_LD, K_M_IX, K_M_IXL, C_NONE, 2, 0, {}}, // LD [IX],[IX+L]
  {H_LD, K_M_IX, K_M_IYL, C_NONE, 2, 0, {}}, // LD [IX],[IY+L]
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {H_LD, K_M_IY, K_M_IXD, C_NONE, 3, 1, {{2,2}}}, // LD [IY],[IX+{2}h]
  {H_LD, K_M_IY, K_M_IYD, C_NONE, 3, 1, {{2,2}}}, // LD [IY],[IY+{2}h]
  {H_LD, K_M_IY, K_M_IXL, C_NONE, 2, 0, {}}, // LD [IY],[IX+L]
  {H_LD, K_M_IY, K_M_IYL, C_NONE, 2, 0, {}}, // LD [IY],[IY+L]
  {H_LD, K_M_DIR, K_SP, C_NONE, 4, 1, {{1,2}}}, // LD [{1}h],SP
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {H_SLA, K_A, K_NONE, C_NONE, 2, 0, {}}, // SLA A
  {H_SLA, K_B, K_NONE, C_NONE, 2, 0, {}}, // SLA B
  {H_SLA, K_M_BR0, K_NONE, C_NONE, 3, 1, {{0,2}}}, // SLA [BR:{0}h]
  {H_SLA, K_M_HL, K_NONE, C_NONE, 2, 0, {}}, // SLA [HL]
  {H_SLL, K_A, K_NONE, C_NONE, 2, 0, {}}, // SLL A
  {H_SLL, K_B, K_NONE, C_NONE, 2, 0, {}}, // SLL B
  {H_SLL, K_M_BR0, K_NONE, C_NONE, 3, 1, {{0,2}}}, // SLL [BR:{0}h]
  {H_SLL, K_M_HL, K_NONE, C_NONE, 2, 0, {}}, // SLL [HL]
  {H_SRA, K_A, K_NONE, C_NONE, 2, 0, {}}, // SRA A
  {H_SRA, K_B, K_NONE, C_NONE, 2, 0, {}}, // SRA B
  {H_SRA, K_M_BR0, K_NONE, C_NONE, 3, 1, {{0,2}}}, // SRA [BR:{0}h]
  {H_SRA, K_M_HL, K_NONE, C_NONE, 2, 0, {}}, // SRA [HL]
  {H_SRL, K_A, K_NONE, C_NONE, 2, 0, {}}, // SRL A
  {H_SRL, K_B, K_NONE, C_NONE, 2, 0, {}}, // SRL B
  {H_SRL, K_M_BR0, K_NONE, C_NONE, 3, 1, {{0,2}}}, // SRL [BR:{0}h]
  {H_SRL, K_M_HL, K_NONE, C_NONE, 2, 0, {}}, // SRL [HL]
  {H_RL, K_A, K_NONE, C_NONE, 2, 0, {}}, // RL A
  {H_RL, K_B, K_NONE, C_NONE, 2, 0, {}}, // RL B
  {H_RL, K_M_BR0, K_NONE, C_NONE, 3, 1, {{0,2}}}, // RL [BR:{0}h]
  {H_RL, K_M_HL, K_NONE, C_NONE, 2, 0, {}}, // RL [HL]
  {H_RLC, K_A, K_NONE, C_NONE, 2, 0, {}}, // RLC A
  {H_RLC, K_B, K_NONE, C_NONE, 2, 0, {}}, // RLC B
  {H_RLC, K_M_BR0, K_NONE, C_NONE, 3, 1, {{0,2}}}, // RLC [BR:{0}h]
  {H_RLC, K_M_HL, K_NONE, C_NONE, 2, 0, {}}, // RLC [HL]
  {H_RR, K_A, K_NONE, C_NONE, 2, 0, {}}, // RR A
  {H_RR, K_B, K_NONE, C_NONE, 2, 0, {}}, // RR B
  {H_RR, K_M_BR0, K_NONE, C_NONE, 3, 1, {{0,2}}}, // RR [BR:{0}h]
  {H_RR, K_M_HL, K_NONE, C_NONE, 2, 0, {}}, // RR [HL]
  {H_RRC, K_A, K_NONE, C_NONE, 2, 0, {}}, // RRC A
  {H_RRC, K_B, K_NONE, C_NONE, 2, 0, {}}, // RRC B
  {H_RRC, K_M_BR0, K_NONE, C_NONE, 3, 1, {{0,2}}}, // RRC [BR:{0}h]
  {H_RRC, K_M_HL, K_NONE, C_NONE, 2, 0, {}}, // RRC [HL]
  {H_CPL, K_A, K_NONE, C_NONE, 2, 0, {}}, // CPL A
  {H_CPL, K_B, K_NONE, C_NONE, 2, 0, {}}, // CPL B
  {H_CPL, K_M_BR0, K_NONE, C_NONE, 3, 1, {{0,2}}}, // CPL [BR:{0}h]
  {H_CPL, K_M_HL, K_NONE, C_NONE, 2, 0, {}}, // CPL [HL]
  {H_NEG, K_A, K_NONE, C_NONE, 2, 0, {}}, // NEG A
  {H_NEG, K_B, K_NONE, C_NONE, 2, 0, {}}, // NEG B
  {H_NEG, K_M_BR0, K_NONE, C_NONE, 3, 1, {{0,2}}}, // NEG [BR:{0}h]
  {H_NEG, K_M_HL, K_NONE, C_NONE, 2, 0, {}}, // NEG [HL]
  {H_SEP, K_NONE, K_NONE, C_NONE, 2, 0, {}}, // SEP
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {H_HALT, K_NONE, K_NONE, C_NONE, 2, 0, {}}, // HALT
  {H_SLP, K_NONE, K_NONE, C_NONE, 2, 0, {}}, // SLP
  {H_AND, K_B, K_IMM0, C_NONE, 3, 1, {{0,2}}}, // AND B,#{0}h
  {H_AND, K_L, K_IMM0, C_NONE, 3, 1, {{0,2}}}, // AND L,#{0}h
  {H_AND, K_H, K_IMM0, C_NONE, 3, 1, {{0,2}}}, // AND H,#{0}h
  {0, 0, 0, 0, 0, 0, {}},
  {H_OR, K_B, K_IMM0, C_NONE, 3, 1, {{0,2}}}, // OR B,#{0}h
  {H_OR, K_L, K_IMM0, C_NONE, 3, 1, {{0,2}}}, // OR L,#{0}h
  {H_OR, K_H, K_IMM0, C_NONE, 3, 1, {{0,2}}}, // OR H,#{0}h
  {0, 0, 0, 0, 0, 0, {}},
  {H_XOR, K_B, K_IMM0, C_NONE, 3, 1, {{0,2}}}, // XOR B,#{0}h
  {H_XOR, K_L, K_IMM0, C_NONE, 3, 1, {{0,2}}}, // XOR L,#{0}h
  {H_XOR, K_H, K_IMM0, C_NONE, 3, 1, {{0,2}}}, // XOR H,#{0}h
  {0, 0, 0, 0, 0, 0, {}},
  {H_CP, K_B, K_IMM0, C_NONE, 3, 1, {{0,2}}}, // CP B,#{0}h
  {H_CP, K_L, K_IMM0, C_NONE, 3, 1, {{0,2}}}, // CP L,#{0}h
  {H_CP, K_H, K_IMM0, C_NONE, 3, 1, {{0,2}}}, // CP H,#{0}h
  {H_CP, K_BR, K_IMM0, C_NONE, 3, 1, {{0,2}}}, // CP BR,#{0}h
  {H_LD, K_A, K_BR, C_NONE, 2, 0, {}}, // LD A,BR
  {H_LD, K_A, K_SC, C_NONE, 2, 0, {}}, // LD A,SC
  {H_LD, K_BR, K_A, C_NONE, 2, 0, {}}, // LD BR,A
  {H_LD, K_SC, K_A, C_NONE, 2, 0, {}}, // LD SC,A
  {H_LD, K_NB, K_IMM0, C_NONE, 3, 1, {{0,2}}}, // LD NB,#{0}h
  {H_LD, K_EP, K_IMM0, C_NONE, 3, 1, {{0,2}}}, // LD EP,#{0}h
  {H_LD, K_XP, K_IMM0, C_NONE, 3, 1, {{0,2}}}, // LD XP,#{0}h
  {H_LD, K_YP, K_IMM0, C_NONE, 3, 1, {{0,2}}}, // LD YP,#{0}h
  {H_LD, K_A, K_NB, C_NONE, 2, 0, {}}, // LD A,NB
  {H_LD, K_A, K_EP, C_NONE, 2, 0, {}}, // LD A,EP
  {H_LD, K_A, K_XP, C_NONE, 2, 0, {}}, // LD A,XP
  {H_LD, K_A, K_YP, C_NONE, 2, 0, {}}, // LD A,YP
  {H_LD, K_NB, K_A, C_NONE, 2, 0, {}}, // LD NB,A
  {H_LD, K_EP, K_A, C_NONE, 2, 0, {}}, // LD EP,A
  {H_LD, K_XP, K_A, C_NONE, 2, 0, {}}, // LD XP,A
  {H_LD, K_YP, K_A, C_NONE, 2, 0, {}}, // LD YP,A
  {H_LD, K_A, K_M_DIR, C_NONE, 4, 1, {{1,2}}}, // LD A,[{1}h]
  {H_LD, K_B, K_M_DIR, C_NONE, 4, 1, {{1,2}}}, // LD B,[{1}h]
  {H_LD, K_L, K_M_DIR, C_NONE, 4, 1, {{1,2}}}, // LD L,[{1}h]
  {H_LD, K_H, K_M_DIR, C_NONE, 4, 1, {{1,2}}}, // LD H,[{1}h]
  {H_LD, K_M_DIR, K_A, C_NONE, 4, 1, {{1,2}}}, // LD [{1}h],A
  {H_LD, K_M_DIR, K_B, C_NONE, 4, 1, {{1,2}}}, // LD [{1}h],B
  {H_LD, K_M_DIR, K_L, C_NONE, 4, 1, {{1,2}}}, // LD [{1}h],L
  {H_LD, K_M_DIR, K_H, C_NONE, 4, 1, {{1,2}}}, // LD [{1}h],H
  {H_MLT, K_NONE, K_NONE, C_NONE, 2, 0, {}}, // MLT
  {H_DIV, K_NONE, K_NONE, C_NONE, 2, 0, {}}, // DIV
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {H_JRS, K_NONE, K_NONE, C_LT, 3, 1, {{2,2}}}, // JRS LT,{2}
  {H_JRS, K_NONE, K_NONE, C_LE, 3, 1, {{2,2}}}, // JRS LE,{2}
  {H_JRS, K_NONE, K_NONE, C_GT, 3, 1, {{2,2}}}, // JRS GT,{2}
  {H_JRS, K_NONE, K_NONE, C_GE, 3, 1, {{2,2}}}, // JRS GE,{2}
  {H_JRS, K_NONE, K_NONE, C_V, 3, 1, {{2,2}}}, // JRS V,{2}
  {H_JRS, K_NONE, K_NONE, C_NV, 3, 1, {{2,2}}}, // JRS NV,{2}
  {H_JRS, K_NONE, K_NONE, C_P, 3, 1, {{2,2}}}, // JRS P,{2}
  {H_JRS, K_NONE, K_NONE, C_M, 3, 1, {{2,2}}}, // JRS M,{2}
  {H_JRS, K_NONE, K_NONE, C_F0, 3, 1, {{2,2}}}, // JRS F0,{2}
  {H_JRS, K_NONE, K_NONE, C_F1, 3, 1, {{2,2}}}, // JRS F1,{2}
  {H_JRS, K_NONE, K_NONE, C_F2, 3, 1, {{2,2}}}, // JRS F2,{2}
  {H_JRS, K_NONE, K_NONE, C_F3, 3, 1, {{2,2}}}, // JRS F3,{2}
  {H_JRS, K_NONE, K_NONE, C_NF0, 3, 1, {{2,2}}}, // JRS NF0,{2}
  {H_JRS, K_NONE, K_NONE, C_NF1, 3, 1, {{2,2}}}, // JRS NF1,{2}
  {H_JRS, K_NONE, K_NONE, C_NF2, 3, 1, {{2,2}}}, // JRS NF2,{2}
  {H_JRS, K_NONE, K_NONE, C_NF3, 3, 1, {{2,2}}}, // JRS NF3,{2}
  {H_CARS, K_NONE, K_NONE, C_LT, 3, 1, {{2,2}}}, // CARS LT,{2}
  {H_CARS, K_NONE, K_NONE, C_LE, 3, 1, {{2,2}}}, // CARS LE,{2}
  {H_CARS, K_NONE, K_NONE, C_GT, 3, 1, {{2,2}}}, // CARS GT,{2}
  {H_CARS, K_NONE, K_NONE, C_GE, 3, 1, {{2,2}}}, // CARS GE,{2}
  {H_CARS, K_NONE, K_NONE, C_V, 3, 1, {{2,2}}}, // CARS V,{2}
  {H_CARS, K_NONE, K_NONE, C_NV, 3, 1, {{2,2}}}, // CARS NV,{2}
  {H_CARS, K_NONE, K_NONE, C_P, 3, 1, {{2,2}}}, // CARS P,{2}
  {H_CARS, K_NONE, K_NONE, C_M, 3, 1, {{2,2}}}, // CARS M,{2}
  {H_CARS, K_NONE, K_NONE, C_F0, 3, 1, {{2,2}}}, // CARS F0,{2}
  {H_CARS, K_NONE, K_NONE, C_F1, 3, 1, {{2,2}}}, // CARS F1,{2}
  {H_CARS, K_NONE, K_NONE, C_F2, 3, 1, {{2,2}}}, // CARS F2,{2}
  {H_CARS, K_NONE, K_NONE, C_F3, 3, 1, {{2,2}}}, // CARS F3,{2}
  {H_CARS, K_NONE, K_NONE, C_NF0, 3, 1, {{2,2}}}, // CARS NF0,{2}
  {H_CARS, K_NONE, K_NONE, C_NF1, 3, 1, {{2,2}}}, // CARS NF1,{2}
  {H_CARS, K_NONE, K_NONE, C_NF2, 3, 1, {{2,2}}}, // CARS NF2,{2}
  {H_CARS, K_NONE, K_NONE, C_NF3, 3, 1, {{2,2}}}, // CARS NF3,{2}
};
static const OpEntry OPTABLE_CF[256] = {
  {H_ADD, K_BA, K_BA, C_NONE, 2, 0, {}}, // ADD BA,BA
  {H_ADD, K_BA, K_HL, C_NONE, 2, 0, {}}, // ADD BA,HL
  {H_ADD, K_BA, K_IX, C_NONE, 2, 0, {}}, // ADD BA,IX
  {H_ADD, K_BA, K_IY, C_NONE, 2, 0, {}}, // ADD BA,IY
  {H_ADC, K_BA, K_BA, C_NONE, 2, 0, {}}, // ADC BA,BA
  {H_ADC, K_BA, K_HL, C_NONE, 2, 0, {}}, // ADC BA,HL
  {H_ADC, K_BA, K_IX, C_NONE, 2, 0, {}}, // ADC BA,IX
  {H_ADC, K_BA, K_IY, C_NONE, 2, 0, {}}, // ADC BA,IY
  {H_SUB, K_BA, K_BA, C_NONE, 2, 0, {}}, // SUB BA,BA
  {H_SUB, K_BA, K_HL, C_NONE, 2, 0, {}}, // SUB BA,HL
  {H_SUB, K_BA, K_IX, C_NONE, 2, 0, {}}, // SUB BA,IX
  {H_SUB, K_BA, K_IY, C_NONE, 2, 0, {}}, // SUB BA,IY
  {H_SBC, K_BA, K_BA, C_NONE, 2, 0, {}}, // SBC BA,BA
  {H_SBC, K_BA, K_HL, C_NONE, 2, 0, {}}, // SBC BA,HL
  {H_SBC, K_BA, K_IX, C_NONE, 2, 0, {}}, // SBC BA,IX
  {H_SBC, K_BA, K_IY, C_NONE, 2, 0, {}}, // SBC BA,IY
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {H_CP, K_BA, K_BA, C_NONE, 2, 0, {}}, // CP BA,BA
  {H_CP, K_BA, K_HL, C_NONE, 2, 0, {}}, // CP BA,HL
  {H_CP, K_BA, K_IX, C_NONE, 2, 0, {}}, // CP BA,IX
  {H_CP, K_BA, K_IY, C_NONE, 2, 0, {}}, // CP BA,IY
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {H_ADD, K_HL, K_BA, C_NONE, 2, 0, {}}, // ADD HL,BA
  {H_ADD, K_HL, K_HL, C_NONE, 2, 0, {}}, // ADD HL,HL
  {H_ADD, K_HL, K_IX, C_NONE, 2, 0, {}}, // ADD HL,IX
  {H_ADD, K_HL, K_IY, C_NONE, 2, 0, {}}, // ADD HL,IY
  {H_ADC, K_HL, K_BA, C_NONE, 2, 0, {}}, // ADC HL,BA
  {H_ADC, K_HL, K_HL, C_NONE, 2, 0, {}}, // ADC HL,HL
  {H_ADC, K_HL, K_IX, C_NONE, 2, 0, {}}, // ADC HL,IX
  {H_ADC, K_HL, K_IY, C_NONE, 2, 0, {}}, // ADC HL,IY
  {H_SUB, K_HL, K_BA, C_NONE, 2, 0, {}}, // SUB HL,BA
  {H_SUB, K_HL, K_HL, C_NONE, 2, 0, {}}, // SUB HL,HL
  {H_SUB, K_HL, K_IX, C_NONE, 2, 0, {}}, // SUB HL,IX
  {H_SUB, K_HL, K_IY, C_NONE, 2, 0, {}}, // SUB HL,IY
  {H_SBC, K_HL, K_BA, C_NONE, 2, 0, {}}, // SBC HL,BA
  {H_SBC, K_HL, K_HL, C_NONE, 2, 0, {}}, // SBC HL,HL
  {H_SBC, K_HL, K_IX, C_NONE, 2, 0, {}}, // SBC HL,IX
  {H_SBC, K_HL, K_IY, C_NONE, 2, 0, {}}, // SBC HL,IY
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {H_CP, K_HL, K_BA, C_NONE, 2, 0, {}}, // CP HL,BA
  {H_CP, K_HL, K_HL, C_NONE, 2, 0, {}}, // CP HL,HL
  {H_CP, K_HL, K_IX, C_NONE, 2, 0, {}}, // CP HL,IX
  {H_CP, K_HL, K_IY, C_NONE, 2, 0, {}}, // CP HL,IY
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {H_ADD, K_IX, K_BA, C_NONE, 2, 0, {}}, // ADD IX,BA
  {H_ADD, K_IX, K_HL, C_NONE, 2, 0, {}}, // ADD IX,HL
  {H_ADD, K_IY, K_BA, C_NONE, 2, 0, {}}, // ADD IY,BA
  {H_ADD, K_IY, K_HL, C_NONE, 2, 0, {}}, // ADD IY,HL
  {H_ADD, K_SP, K_BA, C_NONE, 2, 0, {}}, // ADD SP,BA
  {H_ADD, K_SP, K_HL, C_NONE, 2, 0, {}}, // ADD SP,HL
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {H_SUB, K_IX, K_BA, C_NONE, 2, 0, {}}, // SUB IX,BA
  {H_SUB, K_IX, K_HL, C_NONE, 2, 0, {}}, // SUB IX,HL
  {H_SUB, K_IY, K_BA, C_NONE, 2, 0, {}}, // SUB IY,BA
  {H_SUB, K_IY, K_HL, C_NONE, 2, 0, {}}, // SUB IY,HL
  {H_SUB, K_SP, K_BA, C_NONE, 2, 0, {}}, // SUB SP,BA
  {H_SUB, K_SP, K_HL, C_NONE, 2, 0, {}}, // SUB SP,HL
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {H_CP, K_SP, K_BA, C_NONE, 2, 0, {}}, // CP SP,BA
  {H_CP, K_SP, K_HL, C_NONE, 2, 0, {}}, // CP SP,HL
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {H_ADC, K_BA, K_IMM1, C_NONE, 4, 1, {{1,2}}}, // ADC BA,#{1}h
  {H_ADC, K_HL, K_IMM1, C_NONE, 4, 1, {{1,2}}}, // ADC HL,#{1}h
  {H_SBC, K_BA, K_IMM1, C_NONE, 4, 1, {{1,2}}}, // SBC BA,#{1}h
  {H_SBC, K_HL, K_IMM1, C_NONE, 4, 1, {{1,2}}}, // SBC HL,#{1}h
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {H_ADD, K_SP, K_IMM1, C_NONE, 4, 1, {{1,2}}}, // ADD SP,#{1}h
  {0, 0, 0, 0, 0, 0, {}},
  {H_SUB, K_SP, K_IMM1, C_NONE, 4, 1, {{1,2}}}, // SUB SP,#{1}h
  {0, 0, 0, 0, 0, 0, {}},
  {H_CP, K_SP, K_IMM1, C_NONE, 4, 1, {{1,2}}}, // CP SP,#{1}h
  {0, 0, 0, 0, 0, 0, {}},
  {H_LD, K_SP, K_IMM1, C_NONE, 4, 1, {{1,2}}}, // LD SP,#{1}h
  {0, 0, 0, 0, 0, 0, {}},
  {H_LD, K_BA, K_M_SPD, C_NONE, 3, 1, {{0,2}}}, // LD BA,[SP+{0}h]
  {H_LD, K_HL, K_M_SPD, C_NONE, 3, 1, {{0,2}}}, // LD HL,[SP+{0}h]
  {H_LD, K_IX, K_M_SPD, C_NONE, 3, 1, {{0,2}}}, // LD IX,[SP+{0}h]
  {H_LD, K_IY, K_M_SPD, C_NONE, 3, 1, {{0,2}}}, // LD IY,[SP+{0}h]
  {H_LD, K_M_SPD, K_BA, C_NONE, 3, 1, {{0,2}}}, // LD [SP+{0}h],BA
  {H_LD, K_M_SPD, K_HL, C_NONE, 3, 1, {{0,2}}}, // LD [SP+{0}h],HL
  {H_LD, K_M_SPD, K_IX, C_NONE, 3, 1, {{0,2}}}, // LD [SP+{0}h],IX
  {H_LD, K_M_SPD, K_IY, C_NONE, 3, 1, {{0,2}}}, // LD [SP+{0}h],IY
  {H_LD, K_SP, K_M_DIR, C_NONE, 4, 1, {{1,2}}}, // LD SP,[{1}h]
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {H_PUSH, K_A, K_NONE, C_NONE, 2, 0, {}}, // PUSH A
  {H_PUSH, K_B, K_NONE, C_NONE, 2, 0, {}}, // PUSH B
  {H_PUSH, K_L, K_NONE, C_NONE, 2, 0, {}}, // PUSH L
  {H_PUSH, K_H, K_NONE, C_NONE, 2, 0, {}}, // PUSH H
  {H_POP, K_A, K_NONE, C_NONE, 2, 0, {}}, // POP A
  {H_POP, K_B, K_NONE, C_NONE, 2, 0, {}}, // POP B
  {H_POP, K_L, K_NONE, C_NONE, 2, 0, {}}, // POP L
  {H_POP, K_H, K_NONE, C_NONE, 2, 0, {}}, // POP H
  {H_PUSH, K_ALL, K_NONE, C_NONE, 2, 0, {}}, // PUSH ALL
  {H_PUSH, K_ALE, K_NONE, C_NONE, 2, 0, {}}, // PUSH ALE
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {H_POP, K_ALL, K_NONE, C_NONE, 2, 0, {}}, // POP ALL
  {H_POP, K_ALE, K_NONE, C_NONE, 2, 0, {}}, // POP ALE
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {H_LD, K_BA, K_M_HL, C_NONE, 2, 0, {}}, // LD BA,[HL]
  {H_LD, K_HL, K_M_HL, C_NONE, 2, 0, {}}, // LD HL,[HL]
  {H_LD, K_IX, K_M_HL, C_NONE, 2, 0, {}}, // LD IX,[HL]
  {H_LD, K_IY, K_M_HL, C_NONE, 2, 0, {}}, // LD IY,[HL]
  {H_LD, K_M_HL, K_BA, C_NONE, 2, 0, {}}, // LD [HL],BA
  {H_LD, K_M_HL, K_HL, C_NONE, 2, 0, {}}, // LD [HL],HL
  {H_LD, K_M_HL, K_IX, C_NONE, 2, 0, {}}, // LD [HL],IX
  {H_LD, K_M_HL, K_IY, C_NONE, 2, 0, {}}, // LD [HL],IY
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {H_LD, K_BA, K_M_IX, C_NONE, 2, 0, {}}, // LD BA,[IX]
  {H_LD, K_HL, K_M_IX, C_NONE, 2, 0, {}}, // LD HL,[IX]
  {H_LD, K_IX, K_M_IX, C_NONE, 2, 0, {}}, // LD IX,[IX]
  {H_LD, K_IY, K_M_IX, C_NONE, 2, 0, {}}, // LD IY,[IX]
  {H_LD, K_M_IX, K_BA, C_NONE, 2, 0, {}}, // LD [IX],BA
  {H_LD, K_M_IX, K_HL, C_NONE, 2, 0, {}}, // LD [IX],HL
  {H_LD, K_M_IX, K_IX, C_NONE, 2, 0, {}}, // LD [IX],IX
  {H_LD, K_M_IX, K_IY, C_NONE, 2, 0, {}}, // LD [IX],IY
  {H_LD, K_BA, K_M_IY, C_NONE, 2, 0, {}}, // LD BA,[IY]
  {H_LD, K_HL, K_M_IY, C_NONE, 2, 0, {}}, // LD HL,[IY]
  {H_LD, K_IX, K_M_IY, C_NONE, 2, 0, {}}, // LD IX,[IY]
  {H_LD, K_IY, K_M_IY, C_NONE, 2, 0, {}}, // LD IY,[IY]
  {H_LD, K_M_IY, K_BA, C_NONE, 2, 0, {}}, // LD [IY],BA
  {H_LD, K_M_IY, K_HL, C_NONE, 2, 0, {}}, // LD [IY],HL
  {H_LD, K_M_IY, K_IX, C_NONE, 2, 0, {}}, // LD [IY],IX
  {H_LD, K_M_IY, K_IY, C_NONE, 2, 0, {}}, // LD [IY],IY
  {H_LD, K_BA, K_BA, C_NONE, 2, 0, {}}, // LD BA,BA
  {H_LD, K_BA, K_HL, C_NONE, 2, 0, {}}, // LD BA,HL
  {H_LD, K_BA, K_IX, C_NONE, 2, 0, {}}, // LD BA,IX
  {H_LD, K_BA, K_IY, C_NONE, 2, 0, {}}, // LD BA,IY
  {H_LD, K_HL, K_BA, C_NONE, 2, 0, {}}, // LD HL,BA
  {H_LD, K_HL, K_HL, C_NONE, 2, 0, {}}, // LD HL,HL
  {H_LD, K_HL, K_IX, C_NONE, 2, 0, {}}, // LD HL,IX
  {H_LD, K_HL, K_IY, C_NONE, 2, 0, {}}, // LD HL,IY
  {H_LD, K_IX, K_BA, C_NONE, 2, 0, {}}, // LD IX,BA
  {H_LD, K_IX, K_HL, C_NONE, 2, 0, {}}, // LD IX,HL
  {H_LD, K_IX, K_IX, C_NONE, 2, 0, {}}, // LD IX,IX
  {H_LD, K_IX, K_IY, C_NONE, 2, 0, {}}, // LD IX,IY
  {H_LD, K_IY, K_BA, C_NONE, 2, 0, {}}, // LD IY,BA
  {H_LD, K_IY, K_HL, C_NONE, 2, 0, {}}, // LD IY,HL
  {H_LD, K_IY, K_IX, C_NONE, 2, 0, {}}, // LD IY,IX
  {H_LD, K_IY, K_IY, C_NONE, 2, 0, {}}, // LD IY,IY
  {H_LD, K_SP, K_BA, C_NONE, 2, 0, {}}, // LD SP,BA
  {H_LD, K_SP, K_HL, C_NONE, 2, 0, {}}, // LD SP,HL
  {H_LD, K_SP, K_IX, C_NONE, 2, 0, {}}, // LD SP,IX
  {H_LD, K_SP, K_IY, C_NONE, 2, 0, {}}, // LD SP,IY
  {H_LD, K_HL, K_SP, C_NONE, 2, 0, {}}, // LD HL,SP
  {H_LD, K_HL, K_PC, C_NONE, 2, 0, {}}, // LD HL,PC
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {H_LD, K_BA, K_SP, C_NONE, 2, 0, {}}, // LD BA,SP
  {H_LD, K_BA, K_PC, C_NONE, 2, 0, {}}, // LD BA,PC
  {H_LD, K_IX, K_SP, C_NONE, 2, 0, {}}, // LD IX,SP
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {0, 0, 0, 0, 0, 0, {}},
  {H_LD, K_IY, K_SP, C_NONE, 2, 0, {}}, // LD IY,SP
  {0, 0, 0, 0, 0, 0, {}},
};
