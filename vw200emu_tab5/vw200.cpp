// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Kyosuke Ishikawa
// Part of the VW-200 emulator for M5Stack Tab5. See LICENSE and NOTICE.
// VW-200 machine — faithful port of web/machine.js (see vw200.h).
#include "vw200.h"
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <cstdio>

static const uint16_t API_TRAP_BASE = 0x0200; // logical addr of API stub N = base + N*2
static const uint16_t EXIT_TRAP = 0x01FE;     // exit-to-system trap

VW200::VW200(uint8_t* memBuf) : cpu(this) {
  if (memBuf) { mem = memBuf; ownMem = false; }
  else { mem = (uint8_t*)malloc(kMemSize); ownMem = true; }
  memset(mem, 0, kMemSize);
  cpu.setMem(mem, &sramDirty); // CPU fast path for plain memory
  memset(lcdRam, 0, sizeof(lcdRam));
  pageU = pageL = lcdDir = 0;
  lcdDirty = true;
  screenMode = 0; curX = 0; curY = 0;
  keyMode = 0; keyMap = 0; waitState = 0;
  powerSaveDepth = 0;
  waitTimerDeadline = 0; nowMs = 0; waitUntilMs = 0;
  exited = false; blockedOnKey = false;
  sndFreq = 0; sndOn = false;
}

VW200::~VW200() { if (ownMem) free(mem); }

void VW200::loadFontRom(const uint8_t* data, size_t n) {
  if (n > 0x80000) n = 0x80000;
  memcpy(mem + 0x180000, data, n);
}

void VW200::loadImage(uint32_t base, const uint8_t* data, size_t n) {
  memcpy(mem + base, data, n);
}

void VW200::setupSystem(uint16_t days, uint8_t hour, uint8_t minute, uint8_t second, uint8_t randSeed) {
  // API vector table at 0xC0800: entry N (1..54) -> trap stub address
  for (int n = 1; n <= 54; n++) {
    uint16_t v = API_TRAP_BASE + n * 2;
    mem[0xC0800 + n * 2] = v & 0xFF;
    mem[0xC0800 + n * 2 + 1] = (v >> 8) & 0xFF;
  }
  // software-interrupt vectors (page 0, 0x26..0xFF): default to exit trap
  for (int a = 0x26; a <= 0xFF; a += 2) {
    mem[a] = EXIT_TRAP & 0xFF;
    mem[a + 1] = (EXIT_TRAP >> 8) & 0xFF;
  }
  // sysvars: date/time
  mem[0xF000] = days & 0xFF; mem[0xF001] = (days >> 8) & 0xFF;
  mem[0xF002] = hour; mem[0xF003] = minute; mem[0xF004] = second;
  mem[0xF017] = randSeed; // RandSeed
}

void VW200::startProgram() {
  const uint8_t bank = mem[0x100210];
  const uint16_t addr = mem[0x100211] | (mem[0x100212] << 8);
  cpu.reset();
  cpu.cb = bank; cpu.nb = bank; cpu.pc = addr;
  cpu.sp = 0xF100;
  // The BIOS enters user programs with EP=0x10 (ambient data page = user SRAM).
  // ChipRouge relies on this: its tile-draw routine stores through [HL]
  // without setting EP, expecting the virtual screen at 0x10B5CC.
  cpu.ep = 0x10; cpu.xp = 0; cpu.yp = 0; cpu.br = 0; cpu.sc = 0;
  exited = false;
}

uint8_t VW200::read(uint32_t pa) {
  if (pa >= 0x80000 && pa < 0x80200) {
    const int chip = (pa >> 8) & 1, col = pa & 0xFF;
    if (col >= 200) return 0;
    const uint8_t page = chip == 0 ? pageU : pageL;
    return lcdRam[(chip * 20 + page) * 200 + col];
  }
  if (pa == 0xA0000) return pageU;
  if (pa == 0xA0001) return pageL;
  if (pa == 0xA0002) return lcdDir;
  return mem[pa];
}

void VW200::write(uint32_t pa, uint8_t v) {
  if (pa >= 0x80000 && pa < 0x80200) {
    const int chip = (pa >> 8) & 1, col = pa & 0xFF;
    if (col < 200) {
      const uint8_t page = chip == 0 ? pageU : pageL;
      lcdRam[(chip * 20 + page) * 200 + col] = v;
      lcdDirty = true;
    }
    return;
  }
  if (pa == 0xA0000) { pageU = v % 20; return; }
  if (pa == 0xA0001) { pageL = v % 20; return; }
  if (pa == 0xA0002) { lcdDir = v; return; }
  mem[pa] = v;
  if (pa >= 0x100000 && pa < 0x120000) sramDirty = true;
  if (pa == 0xFF33) { // sound pitch (timer reload low)
    sndFreq = v ? (int)lround(48000.0 / v) : 0;
    if (onSound) onSound(sndFreq, sndOn);
  }
  if (pa == 0xFF23) { // sound/timer control: bit7 = sound enable (per game driver)
    const bool on = (v & 0x80) != 0;
    if (on != sndOn) { sndOn = on; if (onSound) onSound(sndFreq, on); }
  }
}

void VW200::renderLCD(uint8_t* out) const {
  memset(out, 0, 200 * 320);
  const bool flip = (lcdDir & 0x80) != 0;
  for (int chip = 0; chip < 2; chip++) {
    for (int page = 0; page < 20; page++) {
      for (int col = 0; col < 200; col++) {
        const uint8_t b = lcdRam[(chip * 20 + page) * 200 + col];
        if (!b) continue;
        const int x = flip ? 199 - col : col;
        const int y0 = chip * 160 + page * 8;
        for (int bit = 0; bit < 8; bit++) {
          if (b & (0x80 >> bit)) out[(y0 + bit) * 200 + x] = 1; // D7 = top
        }
      }
    }
  }
}

// ---- text screen (for API PutChar/PutStr HLE; not used by ChipRouge) ----
void VW200::plotPx(int x, int y) {
  if (x < 0 || x >= 200 || y < 0 || y >= 320) return;
  const int chip = y < 160 ? 0 : 1;
  const int yy = y - chip * 160;
  const int page = yy >> 3;
  const uint8_t bit = 0x80 >> (yy & 7);
  lcdRam[(chip * 20 + page) * 200 + x] |= bit;
}

const uint8_t* VW200::fontGlyphKanji(uint16_t ba) {
  // mirror of the game's addressing (see gen_font.py)
  uint16_t adj = (ba - 0xFA40) & 0xFFFF;
  uint32_t base;
  if (ba >= 0xFA40) base = 0x1C40;
  else {
    const uint16_t adj2 = (adj - 0xE600) & 0xFFFF;
    if (adj >= 0xE600) { base = 0x1460; adj = adj2; }
    else {
      const uint16_t adj3 = (adj2 - 0xA800) & 0xFFFF;
      if (adj2 >= 0xA800) { base = 0x0260; adj = adj3; }
      else { base = 0x0000; adj = (adj3 - 0xF900) & 0xFFFF; }
    }
  }
  const uint32_t idx = base + ((adj >> 8) & 0xFF) * 0xC0 + (adj & 0xFF);
  return mem + 0x180000 + idx * 32;
}

const uint8_t* VW200::fontGlyphAscii(uint8_t code) {
  return mem + 0x180000 + 0x3C000 + code * 16;
}

int VW200::drawChar(uint16_t code, int cx, int cy) {
  // character geometry per screen mode (V16 default)
  int cw = 16, ch = 16;
  if (screenMode == 3 || screenMode == 4) ch = 18;
  const int px = cx * (cw / 2), py = cy * ch;
  const uint8_t* glyph;
  int w;
  if (code >= 0x100) { glyph = fontGlyphKanji(code); w = 16; }
  else { glyph = fontGlyphAscii((uint8_t)code); w = 8; }
  for (int y = 0; y < 16; y++) {
    for (int x = 0; x < w; x++) {
      const uint8_t byte = glyph[y * (w / 8) + (x >> 3)];
      if (byte & (0x80 >> (x & 7))) plotPx(px + x, py + y);
    }
  }
  lcdDirty = true;
  return w / 8;
}

// ---- input ----
void VW200::arrAdd(uint8_t* arr, int& n, uint8_t v) {
  for (int i = 0; i < n; i++) if (arr[i] == v) return;
  if (n < 16) arr[n++] = v;
}
void VW200::arrRemove(uint8_t* arr, int& n, uint8_t v) {
  for (int i = 0; i < n; i++) {
    if (arr[i] == v) {
      for (int j = i + 1; j < n; j++) arr[j - 1] = arr[j];
      n--;
      return;
    }
  }
}

void VW200::queueKey(uint8_t kcd) {
  const int next = (qTail + 1) & 127;
  if (next != qHead) { keyQueue[qTail] = kcd; qTail = next; }
  mem[0xF010] = 0; mem[0xF011] = 0; // KeyTimer reset
  blockedOnKey = false;
}

void VW200::pressKey(uint8_t kcd, uint8_t ksc) {
  arrAdd(heldKscArr, heldKscN, ksc);
  arrAdd(heldKcdArr, heldKcdN, kcd);
  queueKey(kcd);
}

void VW200::releaseKey(uint8_t kcd, uint8_t ksc) {
  arrRemove(heldKscArr, heldKscN, ksc);
  arrRemove(heldKcdArr, heldKcdN, kcd);
}

uint8_t VW200::pollInKey() {
  if (qHead != qTail) { uint8_t v = keyQueue[qHead]; qHead = (qHead + 1) & 127; return v; }
  return KCD::NONE;
}

uint8_t VW200::peekInKey() {
  if (qHead != qTail) return keyQueue[qHead];
  if (heldKcdN > 0) return heldKcdArr[0];
  return KCD::NONE;
}

// ---- CPU run slice ----
int VW200::run(int cycleBudget) {
  int used = 0;
  while (used < cycleBudget) {
    if (exited) return RUN_EXITED;
    if (cpu.halted) return RUN_HALTED;
    if (waitUntilMs > nowMs) return RUN_WAITING;
    // API trap?
    if (cpu.pc >= API_TRAP_BASE && cpu.pc < API_TRAP_BASE + 55 * 2 && ((cpu.pc - API_TRAP_BASE) % 2 == 0)) {
      const int n = (cpu.pc - API_TRAP_BASE) / 2;
      const int r = apiCall(n);
      if (r == 1) { blockedOnKey = true; return RUN_BLOCKED; }
      // Value-returning APIs leave flags reflecting A on the real BIOS
      // (the game tests Z right after InKeyWait to decide floor generation).
      switch (n) {
        case 4: case 6: case 14: case 15: case 16: case 17:
        case 47: case 49: case 50: case 51: case 54:
          cpu.sc = (cpu.sc & 0xF0) | (cpu.a == 0 ? 0x01 : 0) | (cpu.a & 0x80 ? 0x08 : 0);
          break;
        default: break;
      }
      // emulate RET (maximum mode): pop PC, pop CB
      cpu.pc = cpu.pop16(); cpu.cb = cpu.pop8(); cpu.nb = cpu.cb;
      used += 8;
      continue;
    }
    if (cpu.pc == EXIT_TRAP) {
      // tail-jump to system (used by sound driver as return): emulate RET
      cpu.pc = cpu.pop16(); cpu.cb = cpu.pop8(); cpu.nb = cpu.cb;
      used += 8;
      if (cpu.pc == EXIT_TRAP) { exited = true; return RUN_EXITED; }
      continue;
    }
    const int c = cpu.step();
    used += c;
    // Effective clock calibration: at the originally assumed
    // 4.2 MHz with ~10 cycles/instruction, CPU-paced programs ran
    // far too fast on hardware (ChipRouge menu auto-repeat ~15
    // moves/s measured on host; EAT MAN's weak-monster timer, 4260
    // main-loop iterations, expired in ~2s). 840k cycles/s puts
    // menu repeat at ~3/s and the weak timer at ~10s, matching the
    // games' design constants. Wait-API timing stays real-time
    // because nowMs advances by elapsed cycles at this rate.
    nowMs += c / 1000.0; // 1 MHz effective -> ms
    // 32Hz counter (Count32 at 0xF00F)
    c32acc += c;
    if (c32acc >= 31250) { c32acc -= 31250; mem[0xF00F] = (mem[0xF00F] + 1) & 0xFF; }
  }
  return RUN_OK;
}

// ---- system API HLE ----
// returns 0 = ok, 1 = block (InKeyWait with empty queue)
int VW200::apiCall(int n) {
  switch (n) {
    case 1: exited = true; return 0; // PowerOff
    case 2: powerSaveDepth++; return 0;
    case 3: powerSaveDepth = powerSaveDepth > 0 ? powerSaveDepth - 1 : 0; return 0;
    case 4: { uint8_t old = waitState; waitState = cpu.a; cpu.a = old; return 0; } // WaitState
    case 5: return 0; // Refresh
    case 6: { uint8_t old = screenMode; screenMode = cpu.a; cpu.a = old; lcdDirty = true; return 0; } // Screen
    case 7: drawChar(cpu.ba(), cpu.l, cpu.h); return 0; // PutChar
    case 8: { int adv = drawChar(cpu.ba(), curX, curY); curX += adv; return 0; } // PutChar2
    case 9: case 10: { // PutStr / PutStr2
      uint32_t pa = ((uint32_t)cpu.xp << 16) | cpu.ix;
      int cx = curX, cy = curY;
      for (int i = 0; i < 512; i++) {
        uint8_t b1 = mem[pa++];
        if (b1 == 0x00 || b1 == 0xFF) break;
        if (b1 >= 0x81 && b1 <= 0xFC) {
          uint8_t b2 = mem[pa++];
          cx += drawChar((b1 << 8) | b2, cx, cy);
        } else {
          cx += drawChar(b1, cx, cy);
        }
      }
      if (n == 10) curX = cx;
      return 0;
    }
    case 11: case 12: { // PutNum / PutNum2: IX = value
      char buf[8];
      snprintf(buf, sizeof(buf), "%u", cpu.ix);
      int cx = curX, cy = curY;
      for (const char* p = buf; *p; p++) cx += drawChar((uint8_t)*p, cx, cy);
      if (n == 12) curX = cx;
      return 0;
    }
    case 13: return 0; // Indicator
    case 14: cpu.a = pollInKey(); return 0; // InKey
    case 15: { // InKeyWait
      if (qHead == qTail) return 1;
      cpu.a = keyQueue[qHead]; qHead = (qHead + 1) & 127;
      return 0;
    }
    case 16: cpu.a = peekInKey(); return 0; // SenseKey
    case 17: { // ReadKey
      cpu.a = heldKscN > 0 ? heldKscArr[0] : KSC::NONE;
      uint8_t lo = 0, mid = 0, hi = 0;
      for (int i = 0; i < heldKscN; i++) {
        uint8_t k = heldKscArr[i];
        if (k == KSC::NONE) continue;
        uint8_t bit = 1 << (k % 8);
        if (k < 8) lo |= bit; else if (k < 16) mid |= bit; else hi |= bit;
      }
      cpu.l = lo; cpu.b = mid; cpu.h = hi;
      return 0;
    }
    case 18: case 19: cpu.a = KCD::OK; return 0; // Input: not used by the game
    case 20: case 21: cpu.a = 0x20; return 0;    // GetChar: blank
    case 22: memset(lcdRam, 0, sizeof(lcdRam)); lcdDirty = true; return 0; // ClearScreen
    case 23: case 24: return 0; // CursorOn/Off
    case 25: curX = cpu.l; curY = cpu.h; return 0; // Locate
    case 26: cpu.l = curX; cpu.h = curY; return 0; // GetPos
    case 31: keyMode = cpu.a; return 0;
    case 32: keyMap = cpu.b; return 0;
    case 33: if (onBeep) onBeep(0); return 0; // Beep
    case 34: if (onBeep) onBeep(1); return 0; // Click
    case 35: { // Sound: A=note, B: 0xFF=stop
      if (cpu.a == 0xFF || cpu.b == 0xFF) { sndOn = false; if (onSound) onSound(0, false); }
      else if (cpu.a > 0) {
        int note = cpu.a - 1;
        int f = (int)lround(261.63 * pow(2.0, (note % 48) / 12.0));
        sndOn = true; if (onSound) onSound(f, true);
      }
      return 0;
    }
    case 37: case 38: return 0; // DialTone/Dial
    case 44: plotPx(cpu.ix, cpu.iy); lcdDirty = true; return 0; // GPset (approximate)
    case 45: cpu.a = 0; return 0; // GPoint
    case 46: return 0; // SetTime
    case 47: cpu.b = clkHour; cpu.a = clkMin; cpu.l = clkSec; return 0; // GetTime
    case 48: return 0; // SetDate
    case 49: cpu.ix = clkYear; cpu.b = clkMon; cpu.a = clkDay; return 0; // GetDate
    case 50: cpu.a = clkWday; return 0; // DayOfWeek
    case 51: { // Random: LCG on RandSeed
      uint8_t s = mem[0xF017];
      s = (s * 109 + 57) & 0xFF;
      mem[0xF017] = s;
      cpu.a = s;
      return 0;
    }
    case 52: waitUntilMs = nowMs + cpu.a * 10; return 0; // Wait (10ms units)
    case 53: waitTimerDeadline = nowMs + cpu.a * 10; return 0; // SetWaitTimer
    case 54: { // GetWaitTimer
      int rem = (int)ceil((waitTimerDeadline - nowMs) / 10.0);
      if (rem < 0) rem = 0;
      cpu.a = rem > 255 ? 255 : (uint8_t)rem;
      return 0;
    }
    default: return 0;
  }
}
