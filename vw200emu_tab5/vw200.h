// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Kyosuke Ishikawa
// Part of the VW-200 emulator for M5Stack Tab5. See LICENSE and NOTICE.
// VW-200 machine — faithful C++ port of the verified JavaScript machine (web/machine.js).
// Memory map: internal ROM 0x000000-0x002FFF, internal RAM 0x00F000-0x00F0FF,
// LCD controller 0x080000-0x0BFFFF, EEPROM 0x0C0000-0x0DFFFF,
// SRAM 0x100000-0x11FFFF (user area from 0x100800), font ROM 0x180000-0x1FFFFF.
// System APIs are HLE'd through trap stubs at logical 0x0200+N*2 (see run()).
#pragma once
#include <cstdint>
#include <cstddef>
#include <functional>
#include "s1c88.h"

// InKey key codes
struct KCD {
  static const uint8_t NONE = 0x00, DELETE = 0x05, INSERT = 0x06, CCE = 0x08, RM = 0x09,
    MMINUS = 0x0A, CM = 0x0B, MPLUS = 0x0C, OK = 0x0D, TIME = 0x10,
    UP = 0x1C, DOWN = 0x1D, RIGHT = 0x1E, LEFT = 0x1F;
};
// ReadKey scan codes
struct KSC {
  static const uint8_t NONE = 0xFF, ONOFF = 0, K5 = 1, K6 = 2, K7 = 3, K8 = 4, K9 = 5,
    LEFT = 6, UP = 7, FN = 8, K0 = 9, K1 = 10, K2 = 11, K3 = 12, K4 = 13,
    DOWN = 14, RIGHT = 15, DIV = 16, MUL = 17, PLUS = 18, MINUS = 19,
    PERCENT = 20, DOT = 21, CCE = 22, EQUAL = 23, OK = 23;
};

class VW200 : public Bus {
public:
  static const uint32_t kMemSize = 0x200000;
  uint8_t* mem;                 // 2MB physical space (caller-provided or malloc'd)
  S1C88 cpu;
  // LCD controller state
  uint8_t lcdRam[2 * 20 * 200]; // [chip][page][col]
  uint8_t pageU, pageL, lcdDir;
  bool lcdDirty;
  // API / system state
  uint8_t screenMode, curX, curY, keyMode, keyMap, waitState;
  int powerSaveDepth;
  double waitTimerDeadline;     // virtual ms
  double nowMs;                 // virtual clock (ms)
  double waitUntilMs;           // Wait API: CPU paused until this virtual time
  bool exited, blockedOnKey;
  // sound
  int sndFreq;
  bool sndOn;
  std::function<void(int freq, bool on)> onSound;
  std::function<void(int kind)> onBeep; // 0 = beep, 1 = click
  // host clock (for GetTime/GetDate/DayOfWeek + sysvars)
  int clkYear = 2026, clkMon = 1, clkDay = 1, clkHour = 0, clkMin = 0, clkSec = 0, clkWday = 0;

  explicit VW200(uint8_t* memBuf = nullptr);
  ~VW200();

  void loadFontRom(const uint8_t* data, size_t n);
  void loadImage(uint32_t base, const uint8_t* data, size_t n); // PSA memory image
  void setupSystem(uint16_t daysSince1995, uint8_t hour, uint8_t minute, uint8_t second, uint8_t randSeed);
  void startProgram();

  // Bus
  uint8_t read(uint32_t pa) override;
  void write(uint32_t pa, uint8_t v) override;

  void renderLCD(uint8_t* out) const; // out: 200*320 bytes, 1 = dark pixel

  // input
  void queueKey(uint8_t kcd);
  void pressKey(uint8_t kcd, uint8_t ksc);   // hold (ReadKey/SenseKey) + queue (InKey)
  void releaseKey(uint8_t kcd, uint8_t ksc);
  void holdScan(uint8_t ksc) { arrAdd(heldKscArr, heldKscN, ksc); }     // hold without queueing
  void releaseScan(uint8_t ksc) { arrRemove(heldKscArr, heldKscN, ksc); }
  bool sramDirty = false; // set on writes to 0x100000-0x11FFFF (autosave hint)

  // run slice; returns 0=ok, 1=blocked-key, 2=waiting, 3=exited, 4=halted
  int run(int cycleBudget);
  static const int RUN_OK = 0, RUN_BLOCKED = 1, RUN_WAITING = 2, RUN_EXITED = 3, RUN_HALTED = 4;

private:
  uint8_t keyQueue[128];
  int qHead = 0, qTail = 0;
  uint8_t heldKscArr[16]; int heldKscN = 0;
  uint8_t heldKcdArr[16]; int heldKcdN = 0;
  int c32acc = 0;
  bool ownMem = false;

  uint8_t pollInKey();
  uint8_t peekInKey();
  int apiCall(int n); // 0 = ok, 1 = block
  void plotPx(int x, int y);
  int drawChar(uint16_t code, int cx, int cy);
  const uint8_t* fontGlyphKanji(uint16_t ba);
  const uint8_t* fontGlyphAscii(uint8_t code);
  static void arrAdd(uint8_t* arr, int& n, uint8_t v);
  static void arrRemove(uint8_t* arr, int& n, uint8_t v);
};
