// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Kyosuke Ishikawa
// Part of the VW-200 emulator for M5Stack Tab5. See LICENSE and NOTICE.
// S1C88 CPU core — faithful port of web/cpu.js, enum decode (see s1c88.h).
#include "s1c88.h"

bool S1C88::cond(uint8_t code) const {
  const bool z = (sc & FZ) != 0, cy = (sc & FC) != 0, v = (sc & FV) != 0, n = (sc & FN) != 0;
  switch (code) {
    case C_Z: return z;
    case C_NZ: return !z;
    case C_C: return cy;
    case C_NC: return !cy;
    case C_V: return v;
    case C_NV: return !v;
    case C_P: return !n;
    case C_M: return n;
    case C_LT: return n != v;
    case C_LE: return z || (n != v);
    case C_GT: return !z && (n == v);
    case C_GE: return n == v;
    case C_F0: return false; // F0 stub, same as the JS core
    default: return true;     // F1-F3 / NF0-NF3: JS default
  }
}

uint32_t S1C88::addrOf(uint8_t kind, const int32_t* vals) const {
  switch (kind) {
    case K_M_HL: return ((uint32_t)ep << 16) | hl();
    case K_M_IX: return ((uint32_t)xp << 16) | ix;
    case K_M_IY: return ((uint32_t)yp << 16) | iy;
    case K_M_IXL: return ((uint32_t)xp << 16) | ((ix + l) & 0xFFFF);
    case K_M_IYL: return ((uint32_t)yp << 16) | ((iy + l) & 0xFFFF);
    case K_M_IXD: return ((uint32_t)xp << 16) | ((ix + vals[2]) & 0xFFFF);
    case K_M_IYD: return ((uint32_t)yp << 16) | ((iy + vals[2]) & 0xFFFF);
    case K_M_BR0: return ((uint32_t)ep << 16) | ((br << 8) | (vals[0] & 0xFF));
    case K_M_DIR: return ((uint32_t)ep << 16) | (vals[1] & 0xFFFF);
    case K_M_SPD: return (sp + vals[0]) & 0xFFFF;
    default: return 0; // unreachable for valid tables
  }
}

uint8_t S1C88::get8(uint8_t kind, const int32_t* vals) {
  switch (kind) {
    case K_A: return a;
    case K_B: return b;
    case K_H: return h;
    case K_L: return l;
    case K_BR: return br;
    case K_EP: return ep;
    case K_XP: return xp;
    case K_YP: return yp;
    case K_NB: return nb;
    case K_SC: return sc;
    case K_IMM0: return (uint8_t)vals[0];
    case K_IMM4: return (uint8_t)vals[4];
    default: return rd(addrOf(kind, vals)); // memory kinds
  }
}

void S1C88::set8(uint8_t kind, const int32_t* vals, uint8_t v) {
  switch (kind) {
    case K_A: a = v; return;
    case K_B: b = v; return;
    case K_H: h = v; return;
    case K_L: l = v; return;
    case K_BR: br = v; return;
    case K_EP: ep = v; return;
    case K_XP: xp = v; return;
    case K_YP: yp = v; return;
    case K_NB: nb = v; return;
    case K_SC: sc = v; return;
    default: wr(addrOf(kind, vals), v); return; // memory kinds
  }
}

uint16_t S1C88::get16(uint8_t kind, const int32_t* vals) {
  switch (kind) {
    case K_BA: return ba();
    case K_HL: return hl();
    case K_IX: return ix;
    case K_IY: return iy;
    case K_SP: return sp;
    case K_PC: return pc;
    case K_IMM1: return (uint16_t)vals[1];
    default: return rd16(addrOf(kind, vals)); // memory kinds
  }
}

void S1C88::set16(uint8_t kind, const int32_t* vals, uint16_t v) {
  switch (kind) {
    case K_BA: ba(v); return;
    case K_HL: hl(v); return;
    case K_IX: ix = v; return;
    case K_IY: iy = v; return;
    case K_SP: sp = v; return;
    case K_PC: pc = v; return;
    default: wr16(addrOf(kind, vals), v); return; // memory kinds
  }
}

uint8_t S1C88::alu8(uint8_t head, uint8_t x, uint8_t y) {
  int r;
  const int cin = (sc & FC) ? 1 : 0;
  switch (head) {
    case H_ADD: r = x + y; setFlag(FC, r > 0xFF); setFlag(FV, ((x ^ r) & (y ^ r) & 0x80) != 0); break;
    case H_ADC: r = x + y + cin; setFlag(FC, r > 0xFF); setFlag(FV, ((x ^ r) & (y ^ r) & 0x80) != 0); break;
    case H_SUB: case H_CP: r = x - y; setFlag(FC, r < 0); setFlag(FV, ((x ^ y) & (x ^ r) & 0x80) != 0); break;
    case H_SBC: r = x - y - cin; setFlag(FC, r < 0); setFlag(FV, ((x ^ y) & (x ^ r) & 0x80) != 0); break;
    case H_AND: r = x & y; setFlag(FC, false); setFlag(FV, false); break;
    case H_OR: r = x | y; setFlag(FC, false); setFlag(FV, false); break;
    default: /* H_XOR */ r = x ^ y; setFlag(FC, false); setFlag(FV, false); break;
  }
  r &= 0xFF;
  setZN8((uint8_t)r);
  return (uint8_t)r;
}

uint16_t S1C88::alu16(uint8_t head, uint16_t x, uint16_t y) {
  int r;
  const int cin = (sc & FC) ? 1 : 0;
  switch (head) {
    case H_ADD: r = x + y; setFlag(FC, r > 0xFFFF); setFlag(FV, ((x ^ r) & (y ^ r) & 0x8000) != 0); break;
    case H_ADC: r = x + y + cin; setFlag(FC, r > 0xFFFF); setFlag(FV, ((x ^ r) & (y ^ r) & 0x8000) != 0); break;
    case H_SUB: case H_CP: r = x - y; setFlag(FC, r < 0); setFlag(FV, ((x ^ y) & (x ^ r) & 0x8000) != 0); break;
    default: /* H_SBC */ r = x - y - cin; setFlag(FC, r < 0); setFlag(FV, ((x ^ y) & (x ^ r) & 0x8000) != 0); break;
  }
  r &= 0xFFFF;
  setZN16((uint16_t)r);
  return (uint16_t)r;
}

int S1C88::step() {
  if (halted) return 1;
  const uint16_t pc0 = pc;
  const uint8_t b0 = fetchByte();
  const OpEntry* table = OPTABLE_MAIN;
  uint8_t op = b0;
  if (b0 == 0xCE) { table = OPTABLE_CE; op = fetchByte(); }
  else if (b0 == 0xCF) { table = OPTABLE_CF; op = fetchByte(); }
  const OpEntry& entry = table[op];
  if (!entry.head) { halted = true; return 4; } // undefined opcode (JS throws; treat as halt)
  const uint8_t len = entry.len;
  uint8_t bytes[8];
  bytes[0] = b0;
  uint8_t nb = 1;
  if (b0 == 0xCE || b0 == 0xCF) bytes[nb++] = op;
  while (nb < len) bytes[nb++] = fetchByte();
  int32_t vals[5] = {0, 0, 0, 0, 0};
  bool has[5] = {false, false, false, false, false};
  for (int i = 0; i < entry.phCount; i++) {
    const uint8_t ph = entry.ph[i].id, off = entry.ph[i].off;
    has[ph] = true;
    if (ph == 0 || ph == 4) vals[ph] = bytes[off];
    else if (ph == 1) vals[ph] = bytes[off] | (bytes[off + 1] << 8);
    else if (ph == 2) { int v = bytes[off]; if (v >= 0x80) v -= 0x100; vals[ph] = v; }
    else if (ph == 3) { int v = bytes[off] | (bytes[off + 1] << 8); if (v >= 0x8000) v -= 0x10000; vals[ph] = v; }
  }
  exec(entry, vals, has, pc0);
  // Approximate average instruction cost. The real S1C88 takes
  // roughly 5-15 cycles per instruction; using 4 made CPU-paced
  // programs (EAT MAN's main loop has no Wait call, ChipRouge's menu
  // auto-repeat is a software delay loop) run about 2.5x too fast:
  // menu cursor raced while held and EAT MAN's weak-monster timer
  // expired before contact could register.
  cycles += 10;
  return 10;
}

void S1C88::exec(const OpEntry& e, const int32_t* vals, const bool* has, uint16_t pc0) {
  const uint8_t head = e.head, d = e.dst, s = e.src;
  const uint16_t nextPc = (pc0 + e.len) & 0xFFFF;
  switch (head) {
    case H_NOP: return;
    case H_HALT: case H_SLP: halted = true; return;
    case H_LD:
      if (isReg16(d) || isReg16(s)) set16(d, vals, get16(s, vals));
      else set8(d, vals, get8(s, vals));
      return;
    case H_ADD: case H_ADC: case H_SUB: case H_SBC:
    case H_AND: case H_OR: case H_XOR: case H_CP:
      if (isReg16(d)) {
        uint16_t r = alu16(head, get16(d, vals), get16(s, vals));
        if (head != H_CP) set16(d, vals, r);
      } else {
        uint8_t r = alu8(head, get8(d, vals), get8(s, vals));
        if (head != H_CP) set8(d, vals, r);
      }
      return;
    case H_INC: case H_DEC: {
      const int delta = head == H_INC ? 1 : -1;
      if (isReg16(d)) {
        uint16_t r = (uint16_t)((get16(d, vals) + delta) & 0xFFFF);
        set16(d, vals, r);
        setFlag(FZ, r == 0);
      } else {
        uint8_t x = get8(d, vals);
        uint8_t r = (uint8_t)((x + delta) & 0xFF);
        set8(d, vals, r);
        setZN8(r);
        setFlag(FV, delta > 0 ? x == 0x7F : x == 0x80);
      }
      return;
    }
    case H_SLA: case H_SLL: case H_SRA: case H_SRL:
    case H_RL: case H_RLC: case H_RR: case H_RRC: {
      uint8_t v = get8(d, vals);
      const int oldC = (sc & FC) ? 1 : 0;
      int newC;
      if (head == H_SLA || head == H_SLL) { newC = (v >> 7) & 1; v = (v << 1) & 0xFF; }
      else if (head == H_SRA) { newC = v & 1; v = (v >> 1) | (v & 0x80); }
      else if (head == H_SRL) { newC = v & 1; v = v >> 1; }
      else if (head == H_RL) { newC = (v >> 7) & 1; v = ((v << 1) | oldC) & 0xFF; }
      else if (head == H_RLC) { newC = (v >> 7) & 1; v = ((v << 1) | newC) & 0xFF; }
      else if (head == H_RR) { newC = v & 1; v = (v >> 1) | (oldC << 7); }
      else /* H_RRC */ { newC = v & 1; v = (v >> 1) | (newC << 7); }
      set8(d, vals, v);
      setFlag(FC, newC != 0);
      setZN8(v);
      if (head == H_SLA) setFlag(FV, (((sc & FN) != 0) != (newC != 0)));
      else setFlag(FV, false);
      return;
    }
    case H_CPL:
      set8(d, vals, get8(d, vals) ^ 0xFF);
      setFlag(FN, true);
      return;
    case H_NEG: {
      uint8_t x = get8(d, vals);
      uint8_t r = (uint8_t)((-x) & 0xFF);
      set8(d, vals, r);
      setZN8(r);
      setFlag(FC, x != 0);
      setFlag(FV, x == 0x80);
      return;
    }
    case H_BIT: {
      uint8_t r = get8(d, vals) & get8(s, vals);
      setFlag(FZ, r == 0);
      setFlag(FN, (r & 0x80) != 0);
      return;
    }
    case H_EX:
      if (isReg16(d) || isReg16(s)) {
        uint16_t x = get16(d, vals), y = get16(s, vals);
        set16(d, vals, y); set16(s, vals, x);
      } else {
        uint8_t x = get8(d, vals), y = get8(s, vals);
        set8(d, vals, y); set8(s, vals, x);
      }
      return;
    case H_SWAP: {
      uint8_t v = get8(d, vals);
      set8(d, vals, (uint8_t)(((v << 4) | (v >> 4)) & 0xFF));
      return;
    }
    case H_MLT: {
      uint16_t r = (uint16_t)(l * a);
      hl(r);
      setFlag(FZ, r == 0); setFlag(FN, (r & 0x8000) != 0);
      setFlag(FV, false); setFlag(FC, false);
      return;
    }
    case H_DIV: {
      if (a == 0) { setFlag(FV, true); return; }
      uint16_t q = hl() / a, rem = hl() % a;
      if (q > 0xFF) { setFlag(FV, true); setZN8(l); return; }
      l = (uint8_t)q; h = (uint8_t)rem;
      setFlag(FV, false); setFlag(FC, false);
      setZN8((uint8_t)q);
      return;
    }
    case H_PACK: a = ((b & 0x0F) << 4) | (a & 0x0F); return;
    case H_UPCK: { uint8_t x = a; b = (x >> 4) & 0x0F; a = x & 0x0F; return; }
    case H_SEP: b = (a & 0x80) ? 0xFF : 0x00; return;
    case H_PUSH:
      switch (d) {
        case K_BA: push16(ba()); break;
        case K_HL: push16(hl()); break;
        case K_IX: push16(ix); break;
        case K_IY: push16(iy); break;
        case K_BR: push8(br); break;
        case K_EP: push8(ep); break;
        case K_SC: push8(sc); break;
        case K_IP: push8(xp); push8(yp); break;
        case K_A: push8(a); break;
        case K_B: push8(b); break;
        case K_L: push8(l); break;
        case K_H: push8(h); break;
        case K_ALL: push16(ba()); push16(hl()); push16(ix); push16(iy); push8(br); break;
        case K_ALE:
          push16(ba()); push16(hl()); push16(ix); push16(iy);
          push8(br); push8(ep); push8(xp); push8(yp);
          break;
        default: break;
      }
      return;
    case H_POP:
      switch (d) {
        case K_BA: ba(pop16()); break;
        case K_HL: hl(pop16()); break;
        case K_IX: ix = pop16(); break;
        case K_IY: iy = pop16(); break;
        case K_BR: br = pop8(); break;
        case K_EP: ep = pop8(); break;
        case K_SC: sc = pop8(); break;
        case K_IP: yp = pop8(); xp = pop8(); break;
        case K_A: a = pop8(); break;
        case K_B: b = pop8(); break;
        case K_L: l = pop8(); break;
        case K_H: h = pop8(); break;
        case K_ALL: br = pop8(); iy = pop16(); ix = pop16(); hl(pop16()); ba(pop16()); break;
        case K_ALE:
          yp = pop8(); xp = pop8(); ep = pop8(); br = pop8();
          iy = pop16(); ix = pop16(); hl(pop16()); ba(pop16());
          break;
        default: break;
      }
      return;
    case H_CALL: { // CALL [{1}h]
      uint16_t target = rd16(addrOf(K_M_DIR, vals));
      push8(cb); push16(nextPc);
      pc = target;
      branchTaken();
      return;
    }
    case H_CARS: case H_CARL: {
      bool condOk = e.cond == C_NONE || cond(e.cond);
      int32_t rel = has[2] ? vals[2] : vals[3];
      if (condOk) {
        push8(cb); push16(nextPc);
        pc = (nextPc - 1 + rel) & 0xFFFF;
        branchTaken();
      } else branchNotTaken();
      return;
    }
    case H_RET:
      pc = pop16();
      cb = pop8(); nb = cb;
      return;
    case H_RETS:
      pc = (pop16() + 2) & 0xFFFF;
      cb = pop8(); nb = cb;
      return;
    case H_RETE:
      sc = pop8();
      pc = pop16();
      cb = pop8(); nb = cb;
      return;
    case H_INT: { // INT [{0}h], vector at page 0
      uint16_t target = rd16((uint32_t)vals[0]);
      push8(cb); push16(nextPc); push8(sc);
      pc = target;
      branchTaken();
      return;
    }
    case H_JP:
      if (d == K_HL) { pc = hl(); branchTaken(); return; }
      pc = rd16((uint32_t)vals[0]); // JP [{0}h]
      branchTaken();
      return;
    case H_JRS: case H_JRL: {
      bool condOk = e.cond == C_NONE || cond(e.cond);
      int32_t rel = has[2] ? vals[2] : vals[3];
      if (condOk) { pc = (nextPc - 1 + rel) & 0xFFFF; branchTaken(); }
      else branchNotTaken();
      return;
    }
    case H_DJR:
      b = (b - 1) & 0xFF;
      if (b != 0) { pc = (nextPc - 1 + vals[2]) & 0xFFFF; branchTaken(); }
      else branchNotTaken();
      return;
    default:
      halted = true; // unimplemented mnemonic (JS throws)
      return;
  }
}
