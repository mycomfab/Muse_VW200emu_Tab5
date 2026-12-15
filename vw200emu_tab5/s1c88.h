// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Kyosuke Ishikawa
// Part of the VW-200 emulator for M5Stack Tab5. See LICENSE and NOTICE.
// S1C88 (E0C88) CPU core — Model 3, maximum mode (banked program memory).
// Faithful C++ port of the verified JavaScript core (web/cpu.js).
// Memory model:
//   fetch: logical<0x8000 -> physical=logical (common, page 0); else physical = CB*0x8000 + (logical-0x8000)
//   data : physical = (page<<16) | logical16   (page = EP/XP/YP per addressing mode)
//   stack: physical = SP (page 0)
// Branch rules (maximum mode): taken branch -> CB=NB; conditional not taken -> NB=CB.
// CALL pushes CB,PC(H),PC(L) (in that order from high addresses); RET pops PC then CB, NB=CB.
//
// Performance: decode uses the enum table in optable.h (no string parsing),
// and plain-memory accesses go straight to the memory array; only device
// ranges (LCD controller, LCD page regs, sound I/O) take the bus slow path.
#pragma once
#include <cstdint>
#include <cstddef>
#include "optable.h"

struct Bus {
  virtual uint8_t read(uint32_t pa) = 0;
  virtual void write(uint32_t pa, uint8_t v) = 0;
  virtual ~Bus() {}
};

class S1C88 {
public:
  uint8_t a, b, h, l;
  uint16_t ix, iy, sp, pc;
  uint8_t br, ep, xp, yp, cb, nb, sc;
  bool halted;
  uint32_t cycles;
  Bus* bus;
  uint8_t* memFast = nullptr;    // direct pointer to the machine's memory array
  bool* sramDirtyFlag = nullptr; // set on writes to 0x100000-0x11FFFF

  explicit S1C88(Bus* b) : bus(b) { reset(); }
  void setMem(uint8_t* m, bool* dirty) { memFast = m; sramDirtyFlag = dirty; }
  void reset() {
    a = b = h = l = 0;
    ix = iy = sp = pc = 0;
    br = ep = xp = yp = 0;
    cb = 1; nb = 1; sc = 0;
    halted = false;
    cycles = 0;
  }
  uint16_t ba() const { return (uint16_t)((b << 8) | a); }
  void ba(uint16_t v) { b = (v >> 8) & 0xFF; a = v & 0xFF; }
  uint16_t hl() const { return (uint16_t)((h << 8) | l); }
  void hl(uint16_t v) { h = (v >> 8) & 0xFF; l = v & 0xFF; }

  // memory helpers (fast path for plain memory, bus for device ranges)
  static bool isDeviceRead(uint32_t pa) {
    return (pa >= 0x80000 && pa < 0x80200) || (pa >= 0xA0000 && pa <= 0xA0002);
  }
  static bool isDeviceWrite(uint32_t pa) {
    return isDeviceRead(pa) || pa == 0xFF23 || pa == 0xFF33;
  }
  uint8_t rd(uint32_t pa) {
    if (memFast && !isDeviceRead(pa)) return memFast[pa];
    return bus->read(pa);
  }
  void wr(uint32_t pa, uint8_t v) {
    if (memFast && !isDeviceWrite(pa)) {
      memFast[pa] = v;
      if (pa >= 0x100000 && pa < 0x120000 && sramDirtyFlag) *sramDirtyFlag = true;
      return;
    }
    bus->write(pa, v);
  }
  uint32_t fetchPhys(uint16_t logical) const {
    return logical < 0x8000 ? logical : ((uint32_t)cb << 15) + (logical - 0x8000);
  }
  uint16_t rd16(uint32_t pa) { return (uint16_t)(rd(pa) | (rd(pa + 1) << 8)); }
  void wr16(uint32_t pa, uint16_t v) { wr(pa, v & 0xFF); wr(pa + 1, (v >> 8) & 0xFF); }
  uint8_t fetchByte() { uint8_t v = rd(fetchPhys(pc)); pc = (pc + 1) & 0xFFFF; return v; }

  void push8(uint8_t v) { sp = (sp - 1) & 0xFFFF; wr(sp, v); }
  void push16(uint16_t v) { push8((v >> 8) & 0xFF); push8(v & 0xFF); }
  uint8_t pop8() { uint8_t v = rd(sp); sp = (sp + 1) & 0xFFFF; return v; }
  uint16_t pop16() { uint8_t lo = pop8(); uint8_t hi = pop8(); return (uint16_t)((hi << 8) | lo); }

  // flags (SC bits)
  static const uint8_t FZ = 0x01, FC = 0x02, FV = 0x04, FN = 0x08;
  void setFlag(uint8_t f, bool on) { if (on) sc |= f; else sc &= (uint8_t)~f; }
  void setZN8(uint8_t v) { setFlag(FZ, v == 0); setFlag(FN, (v & 0x80) != 0); }
  void setZN16(uint16_t v) { setFlag(FZ, v == 0); setFlag(FN, (v & 0x8000) != 0); }
  bool cond(uint8_t code) const;

  // operand access (OpKind from optable.h)
  uint32_t addrOf(uint8_t kind, const int32_t* vals) const;
  static bool isMemKind(uint8_t k) { return k >= K_M_HL && k <= K_M_VEC; }
  static bool isReg16(uint8_t k) { return k >= K_BA && k <= K_PC; }
  uint8_t get8(uint8_t kind, const int32_t* vals);
  void set8(uint8_t kind, const int32_t* vals, uint8_t v);
  uint16_t get16(uint8_t kind, const int32_t* vals);
  void set16(uint8_t kind, const int32_t* vals, uint16_t v);

  // ALU (head = OpHead)
  uint8_t alu8(uint8_t head, uint8_t x, uint8_t y);
  uint16_t alu16(uint8_t head, uint16_t x, uint16_t y);

  int step();
  void exec(const OpEntry& e, const int32_t* vals, const bool* has, uint16_t pc0);
  void branchTaken() { cb = nb; }
  void branchNotTaken() { nb = cb; }
};
