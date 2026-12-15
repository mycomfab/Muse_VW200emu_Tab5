// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Kyosuke Ishikawa
// Part of the VW-200 emulator for M5Stack Tab5. See LICENSE and NOTICE.
// VW-200 emulator for M5Stack Tab5.
//
// Runs IBM ChipCard VW-200 user programs (.psa, Motorola S-record text)
// loaded from the TF card. Put .psa files in the card root or in
// /VW200EMU/, pick one on the selector screen, and it runs on a
// from-scratch S1C88 CPU core + VW-200 machine emulation (HLE BIOS).
// No IBM ROM/BIOS/font data is included: the font ROM image is a
// substitute rendered from Noto Sans CJK (see NOTICE).
//
// SRAM (128KB) is kept per program on the TF card as
// /VW200EMU/<name>.srm and restored on the next run, so games that
// save into SRAM keep their data. It is written back at most once a
// minute while running, and once more when you leave the program
// (EXIT key, or the program exits by itself).
//
// Arduino IDE setup (see README_VW200EMU.md for details):
//   - Board: "M5Tab5" (M5Stack package >= 3.2.0 or esp32 core 3.x)
//   - Libraries: M5Unified >= 0.2.23 and M5GFX >= 0.2.30
//     (older M5GFX black-screens / kills touch on the newer ST7121 panel)
//
// Rendering note: only the changed region of the LCD is expanded into a
// scratch buffer and sent with Display.pushImage(). Some programs
// toggle a tiny prompt mark every ~1ms of machine time, so full-screen
// pushes every frame made the main loop (and touch sampling) crawl.
#include <M5Unified.h>
#include <math.h>
#include <SPI.h>
#include <SD.h>
#include <esp_random.h>
#include "vw200.h"
#include "fontrom.h"
#include "psa_loader.h"

#define VW200EMU_VERSION "0.1.6"

// ---------------- layout (computed from the real display size) ----------------
static int DISP_W = 720, DISP_H = 1280;
static int LCD_SCALE = 3, LCD_X = 60, LCD_Y = 8;
static int LCD_W = 600, LCD_H = 960;
static uint16_t COL_ON = 0, COL_OFF = 0; // set via color565() in setup()

// Keypad modelled on the VW-200's defining controls: a 10-key block
// (digits + operators) on the left and a 4-direction cross with OK in
// the centre on the right, plus a system strip (ON/OFF, Fn, TIME,
// memory keys) and host keys (SOUND / EXIT / ROTATE). Buttons sit on
// an 8-column grid (row 0 = strip, rows 1-4 = main); empty cells are
// simply absent. Mode:
//   0 = pressKey (queue + hold scan), 1 = hold scan only (no InKey code),
//   2 = queue only (no scan code),    3 = host action (id in kcd)
struct Btn {
  int x, y, w, h;
  int col, row;
  const char* label;
  uint8_t kcd, ksc, mode;
  bool down;
};
enum { HOST_SOUND = 1, HOST_EXIT = 2, HOST_ROTATE = 3 };
static Btn BTNS[] = {
  // row 0: system strip
  { 0,0,0,0, 0,0, "ON/OFF", 0,           KSC::ONOFF,   1, false },
  { 0,0,0,0, 1,0, "Fn",     0,           KSC::FN,      1, false },
  { 0,0,0,0, 2,0, "TIME",   KCD::TIME,   KSC::NONE,    2, false },
  { 0,0,0,0, 3,0, "M-",     KCD::MMINUS, KSC::NONE,    2, false },
  { 0,0,0,0, 4,0, "M+",     KCD::MPLUS,  KSC::NONE,    2, false },
  { 0,0,0,0, 5,0, "SOUND",  HOST_SOUND,  KSC::NONE,    3, false },
  { 0,0,0,0, 6,0, "EXIT",   HOST_EXIT,   KSC::NONE,    3, false },
  { 0,0,0,0, 7,0, "ROTATE", HOST_ROTATE, KSC::NONE,    3, false },
  // row 1: 10-key top + UP of the cross
  { 0,0,0,0, 0,1, "7", '7', KSC::K7, 0, false },
  { 0,0,0,0, 1,1, "8", '8', KSC::K8, 0, false },
  { 0,0,0,0, 2,1, "9", '9', KSC::K9, 0, false },
  { 0,0,0,0, 3,1, "/", '/', KSC::DIV, 0, false },
  { 0,0,0,0, 5,1, "UP", KCD::UP, KSC::UP, 0, false },
  { 0,0,0,0, 7,1, "C/CE", KCD::CCE, KSC::CCE, 0, false },
  // row 2: LEFT / OK / RIGHT of the cross
  { 0,0,0,0, 0,2, "4", '4', KSC::K4, 0, false },
  { 0,0,0,0, 1,2, "5", '5', KSC::K5, 0, false },
  { 0,0,0,0, 2,2, "6", '6', KSC::K6, 0, false },
  { 0,0,0,0, 3,2, "*", '*', KSC::MUL, 0, false },
  { 0,0,0,0, 4,2, "LEFT", KCD::LEFT, KSC::LEFT, 0, false },
  { 0,0,0,0, 5,2, "OK", KCD::OK, KSC::EQUAL, 0, false },
  { 0,0,0,0, 6,2, "RIGHT", KCD::RIGHT, KSC::RIGHT, 0, false },
  { 0,0,0,0, 7,2, "%", '%', KSC::PERCENT, 0, false },
  // row 3: DOWN of the cross
  { 0,0,0,0, 0,3, "1", '1', KSC::K1, 0, false },
  { 0,0,0,0, 1,3, "2", '2', KSC::K2, 0, false },
  { 0,0,0,0, 2,3, "3", '3', KSC::K3, 0, false },
  { 0,0,0,0, 3,3, "-", '-', KSC::MINUS, 0, false },
  { 0,0,0,0, 5,3, "DOWN", KCD::DOWN, KSC::DOWN, 0, false },
  { 0,0,0,0, 7,3, ".", '.', KSC::DOT, 0, false },
  // row 4
  { 0,0,0,0, 0,4, "0", '0', KSC::K0, 0, false },
  { 0,0,0,0, 1,4, "=", '=', KSC::EQUAL, 0, false },
  { 0,0,0,0, 2,4, "+", '+', KSC::PLUS, 0, false },
  { 0,0,0,0, 3,4, "INS", KCD::INSERT, KSC::NONE, 2, false },
  { 0,0,0,0, 4,4, "DEL", KCD::DELETE, KSC::NONE, 2, false },
  { 0,0,0,0, 5,4, "CM", KCD::CM, KSC::NONE, 2, false },
  { 0,0,0,0, 6,4, "RM", KCD::RM, KSC::NONE, 2, false },
};
static const int BTN_N = sizeof(BTNS) / sizeof(BTNS[0]);
static const int BTN_COLS = 8;
static bool landscape = false; // false = portrait (LCD top, keys below)
static void toggleOrientation(); // defined below

// Lay the keypad grid out inside the given area. Row 0 is a short
// strip; the four main rows share the rest.
static void layoutButtons(int areaX, int areaY, int areaW, int areaH) {
  const int gap = 5;
  const int bw = (areaW - gap * (BTN_COLS - 1)) / BTN_COLS;
  const int stripH = areaH / 7;
  const int bh = (areaH - stripH - gap * 4) / 4;
  for (int i = 0; i < BTN_N; i++) {
    Btn& b = BTNS[i];
    b.x = areaX + b.col * (bw + gap);
    b.w = bw;
    if (b.row == 0) {
      b.y = areaY;
      b.h = stripH;
    } else {
      b.y = areaY + stripH + gap + (b.row - 1) * (bh + gap);
      b.h = bh;
    }
  }
  // Reposition the direction cross as square keys around OK, so the
  // circular disc behind it can match the cross's outer extent
  // exactly instead of spilling over the neighbouring keys.
  Btn* ok = nullptr;
  for (int i = 0; i < BTN_N; i++)
    if (strcmp(BTNS[i].label, "OK") == 0) ok = &BTNS[i];
  if (!ok) return;
  const int s = bw < bh ? bw : bh;          // square key size
  const int cx = ok->x + ok->w / 2;
  const int cy = ok->y + ok->h / 2;
  for (int i = 0; i < BTN_N; i++) {
    Btn& b = BTNS[i];
    int dx = 0, dy = 0;
    if (strcmp(b.label, "UP") == 0) dy = -1;
    else if (strcmp(b.label, "DOWN") == 0) dy = 1;
    else if (strcmp(b.label, "LEFT") == 0) dx = -1;
    else if (strcmp(b.label, "RIGHT") == 0) dx = 1;
    else if (strcmp(b.label, "OK") != 0) continue;
    b.w = s; b.h = s;
    b.x = cx + dx * (s + gap) - s / 2;
    b.y = cy + dy * (s + gap) - s / 2;
  }
}

static VW200* emu = nullptr;
static uint8_t lcdPix[200 * 320];
static uint8_t pushedPix[200 * 320]; // LCD contents as last pushed
static bool pushedValid = false;
static uint16_t* fbScratch = nullptr; // LCD_W*LCD_H, contiguous push buffer
static int runStatus = VW200::RUN_OK;
static uint32_t lastMs = 0;
static uint32_t lastSaveMs = 0;
static uint32_t lastRenderMs = 0;
static bool renderPending = false;
static bool soundOn = true;
static bool running = false;      // false = file selector screen
static bool sdOk = false;
static String curPsaPath;         // e.g. /VWROUGE.PSA
static String curSrmPath;         // e.g. /VW200EMU/VWROUGE.srm

// ---------------- SRAM persistence on the TF card ----------------
static const uint32_t SRAM_SIZE = 0x20000; // 128KB
static uint8_t* saveSnap = nullptr;        // snapshot buffer (PSRAM)
static const uint32_t SAVE_INTERVAL_MS = 60000;

static void saveSramNow() {
  if (!emu || !sdOk || !saveSnap || curSrmPath.isEmpty()) return;
  memcpy(saveSnap, emu->mem + 0x100000, SRAM_SIZE);
  emu->sramDirty = false;
  lastSaveMs = millis();
  if (!SD.exists("/VW200EMU")) SD.mkdir("/VW200EMU");
  File f = SD.open(curSrmPath, FILE_WRITE);
  if (!f) { Serial.println("[save] cannot open srm"); return; }
  f.write(saveSnap, SRAM_SIZE);
  f.close();
  Serial.printf("[save] wrote %s\n", curSrmPath.c_str());
}

static void stepSave() {
  if (!running || !emu || !emu->sramDirty) return;
  if (millis() - lastSaveMs < SAVE_INTERVAL_MS) return;
  saveSramNow();
}

// ---------------- sound glue ----------------
// The emulator reports desired (freq, on) state; loop() reconciles it with
// the speaker so tone() is only re-issued when the pitch actually changes.
static int sndWantFreq = 0;
static bool sndWantOn = false;
static int sndCurFreq = 0;
static bool sndCurOn = false;
static void emuSound(int freq, bool on) {
  sndWantFreq = freq;
  sndWantOn = on;
}
static void applySound() {
  if (!soundOn || !running) sndWantOn = false;
  if (sndWantOn && sndWantFreq > 0) {
    if (!sndCurOn || sndCurFreq != sndWantFreq) {
      M5.Speaker.tone((float)sndWantFreq, UINT32_MAX, 0, true); // indefinite tone
      sndCurOn = true; sndCurFreq = sndWantFreq;
    }
  } else if (sndCurOn) {
    M5.Speaker.stop(0);
    sndCurOn = false; sndCurFreq = 0;
  }
}
static void emuBeep(int kind) {
  if (!soundOn) return;
  M5.Speaker.tone(kind == 1 ? 3000.0f : 2000.0f, kind == 1 ? 30 : 80, 1, true);
}

// ---------------- display ----------------
// ---- chrome design ----
// An original design that evokes a late-90s black clamshell PDA
// (near-black chic body, grey round two-tone 10-keys, a circular
// direction pad with triangle marks) without copying any specific
// product's trade dress, logos, or artwork. The body stays near
// black and the keys are greys; mid-tone greys may tint slightly
// blue/violet on some Tab5 panel revisions.
static uint16_t colBody()  { return M5.Display.color565(26, 26, 30); }
static uint16_t colBezel() { return M5.Display.color565(10, 10, 12); }
static uint16_t colDisc()  { return M5.Display.color565(64, 64, 70); }
static uint16_t colKeyDark()  { return M5.Display.color565(104, 104, 110); }
static uint16_t colKeyLight() { return M5.Display.color565(168, 168, 174); }
static uint16_t colAccent()   { return M5.Display.color565(36, 84, 168); }

static const Btn* findBtn(const char* label) {
  for (int i = 0; i < BTN_N; i++)
    if (strcmp(BTNS[i].label, label) == 0) return &BTNS[i];
  return nullptr;
}

// Body, LCD bezel and the direction-pad disc. Drawn once per screen;
// drawButtons() paints the keys on top.
static void drawChrome() {
  M5.Display.fillScreen(colBody());
  M5.Display.fillRoundRect(LCD_X - 16, LCD_Y - 6, LCD_W + 32, LCD_H + 12, 18, colBezel());
  const Btn* ok = findBtn("OK");
  const Btn* up = findBtn("UP");
  const Btn* down = findBtn("DOWN");
  if (ok && up && down) {
    int cx = ok->x + ok->w / 2;
    int cy = ok->y + ok->h / 2;
    // disc edge aligns with the outer extent of the cross keys
    int r = (down->y + down->h - up->y) / 2 + 4;
    M5.Display.fillCircle(cx, cy, r, colDisc());
    M5.Display.drawCircle(cx, cy, r, colKeyDark());
  }
}

// onlyIdx >= 0 redraws just that key (press/release feedback must be
// cheap: repainting all 31 keys plus the disc blocked the loop long
// enough to swallow taps). -1 redraws everything.
static void drawButtons(int onlyIdx = -1) {
  if (onlyIdx < 0) {
    // repaint the direction-pad disc first: key redraws clear their
    // cell corners and would otherwise eat into the disc edge
    const Btn* okBtn = findBtn("OK");
    const Btn* upBtn = findBtn("UP");
    const Btn* downBtn = findBtn("DOWN");
    if (okBtn && upBtn && downBtn) {
      int cx = okBtn->x + okBtn->w / 2;
      int cy = okBtn->y + okBtn->h / 2;
      int r = (downBtn->y + downBtn->h - upBtn->y) / 2 + 4;
      M5.Display.fillCircle(cx, cy, r, colDisc());
      M5.Display.drawCircle(cx, cy, r, colKeyDark());
    }
  }
  for (int i = 0; i < BTN_N; i++) {
    if (onlyIdx >= 0 && i != onlyIdx) continue;
    Btn& b = BTNS[i];
    bool lit = b.down || (b.mode == 3 && b.kcd == HOST_SOUND && soundOn);
    int cx = b.x + b.w / 2, cy = b.y + b.h / 2;
    bool isDigit = b.label[0] >= '0' && b.label[0] <= '9' && b.label[1] == '\0';
    bool isArrow = strcmp(b.label, "UP") == 0 || strcmp(b.label, "DOWN") == 0 ||
                   strcmp(b.label, "LEFT") == 0 || strcmp(b.label, "RIGHT") == 0;
    bool isOk = strcmp(b.label, "OK") == 0;
    uint16_t bg = lit ? M5.Display.color565(255, 255, 255)
                      : isOk ? colAccent()
                      : (isDigit || isArrow) ? colKeyDark() : colKeyLight();
    uint16_t fg = isOk && !lit ? M5.Display.color565(255, 255, 255)
                               : M5.Display.color565(16, 16, 20);
    if (b.row == 0) {
      // system strip: pill keys
      M5.Display.fillRoundRect(b.x, b.y, b.w, b.h, b.h / 2, bg);
    } else {
      int r = (b.w < b.h ? b.w : b.h) / 2 - 2;
      // clear the cell corners back to body/disc colour first
      M5.Display.fillRect(b.x, b.y, b.w, b.h, (b.col >= 4 && b.col <= 6 && b.row >= 1 && b.row <= 3)
                                               ? colDisc() : colBody());
      M5.Display.fillCircle(cx, cy, r, bg);
      M5.Display.drawCircle(cx, cy, r, colBezel());
    }
    if (isArrow) {
      int t = (b.w < b.h ? b.w : b.h) / 5;
      if (strcmp(b.label, "UP") == 0)
        M5.Display.fillTriangle(cx, cy - t, cx - t, cy + t, cx + t, cy + t, fg);
      else if (strcmp(b.label, "DOWN") == 0)
        M5.Display.fillTriangle(cx, cy + t, cx - t, cy - t, cx + t, cy - t, fg);
      else if (strcmp(b.label, "LEFT") == 0)
        M5.Display.fillTriangle(cx - t, cy, cx + t, cy - t, cx + t, cy + t, fg);
      else
        M5.Display.fillTriangle(cx + t, cy, cx - t, cy - t, cx - t, cy + t, fg);
    } else {
      M5.Display.setTextColor(fg, bg);
      M5.Display.setFont(&fonts::Font4);
      M5.Display.setTextSize(landscape && b.row > 0 ? 2 : 1);
      M5.Display.setTextDatum(middle_center);
      M5.Display.drawString(b.label, cx, cy);
    }
  }
}

static uint32_t lastLcdHash = 0;
static uint32_t lcdRamHash() {
  uint32_t h = 0x811c9dc5;
  const uint8_t* p = emu->lcdRam;
  for (size_t i = 0; i < sizeof(emu->lcdRam); i++) { h ^= p[i]; h *= 0x01000193u; }
  return h;
}

static void renderScreen() {
  emu->renderLCD(lcdPix);
  if (!fbScratch) return;
  // bounding box of pixels that differ from what the panel already shows
  int x0 = 200, y0 = 320, x1 = -1, y1 = -1;
  for (int y = 0; y < 320; y++)
    for (int x = 0; x < 200; x++) {
      if (!pushedValid || lcdPix[y * 200 + x] != pushedPix[y * 200 + x]) {
        if (x < x0) x0 = x;
        if (x > x1) x1 = x;
        if (y < y0) y0 = y;
        if (y > y1) y1 = y;
      }
    }
  if (x1 < 0) return; // nothing changed
  const int dw = (x1 - x0 + 1) * LCD_SCALE, dh = (y1 - y0 + 1) * LCD_SCALE;
  for (int y = y0; y <= y1; y++)
    for (int x = x0; x <= x1; x++) {
      uint16_t c = lcdPix[y * 200 + x] ? COL_ON : COL_OFF;
      uint16_t* dst = fbScratch + (y - y0) * LCD_SCALE * dw + (x - x0) * LCD_SCALE;
      for (int dy = 0; dy < LCD_SCALE; dy++)
        for (int dx = 0; dx < LCD_SCALE; dx++)
          dst[dy * dw + dx] = c;
    }
  M5.Display.pushImage(LCD_X + x0 * LCD_SCALE, LCD_Y + y0 * LCD_SCALE, dw, dh, fbScratch);
  memcpy(pushedPix, lcdPix, sizeof(lcdPix));
  pushedValid = true;
}

// ---------------- file selector ----------------
static const int MAX_FILES = 64;
static String fileList[MAX_FILES];
static int fileCount = 0;
static int listTop = 0;               // first visible row
static const int LIST_ROW_H = 72;
static const int LIST_TOP_Y = 150;
static int listVisibleRows() { return (DISP_H - LIST_TOP_Y - 90) / LIST_ROW_H; }

static bool hasPsaExt(const String& name) {
  int n = name.length();
  if (n < 4) return false;
  String ext = name.substring(n - 4);
  ext.toLowerCase();
  return ext == ".psa";
}

static void scanDir(const char* dir) {
  File d = SD.open(dir);
  if (!d || !d.isDirectory()) return;
  File f;
  while ((f = d.openNextFile())) {
    if (!f.isDirectory() && fileCount < MAX_FILES) {
      String name = f.name();
      int slash = name.lastIndexOf('/');
      String base = (slash >= 0) ? name.substring(slash + 1) : name;
      if (hasPsaExt(base)) {
        String path = String(dir);
        if (!path.endsWith("/")) path += "/";
        path += base;
        bool dup = false;
        for (int i = 0; i < fileCount; i++) if (fileList[i] == path) dup = true;
        if (!dup) fileList[fileCount++] = path;
      }
    }
    f.close();
  }
  d.close();
}

static void drawSelector() {
  const uint16_t black = M5.Display.color565(16, 16, 20);
  const uint16_t white = M5.Display.color565(255, 255, 255);
  M5.Display.fillScreen(colBody());
  M5.Display.setTextColor(white, colBody());
  M5.Display.setFont(&fonts::Font4);
  M5.Display.setTextSize(2);
  M5.Display.setTextDatum(top_left);
  M5.Display.drawString("VW-200 Emulator " VW200EMU_VERSION, 24, 24);
  M5.Display.fillRoundRect(DISP_W - 184, 16, 160, 56, 28, colKeyLight());
  M5.Display.setTextColor(black, colKeyLight());
  M5.Display.setTextSize(1);
  M5.Display.setTextDatum(middle_center);
  M5.Display.drawString("ROTATE", DISP_W - 104, 44);
  M5.Display.setTextDatum(top_left);
  M5.Display.setTextSize(1);
  M5.Display.setTextColor(white, colBody());
  if (!sdOk) {
    M5.Display.drawString("TF card not found.", 24, LIST_TOP_Y);
    M5.Display.drawString("Insert a card with .psa files and reset.", 24, LIST_TOP_Y + 40);
    return;
  }
  M5.Display.drawString("Tap a .psa file to run it:", 24, 96);
  if (fileCount == 0) {
    M5.Display.drawString("No .psa files in / or /VW200EMU/.", 24, LIST_TOP_Y);
    return;
  }
  int rows = listVisibleRows();
  for (int i = 0; i < rows && listTop + i < fileCount; i++) {
    int y = LIST_TOP_Y + i * LIST_ROW_H;
    M5.Display.fillRoundRect(16, y, DISP_W - 32, LIST_ROW_H - 10, 10, colKeyLight());
    M5.Display.setTextColor(black, colKeyLight());
    M5.Display.setTextDatum(middle_left);
    M5.Display.drawString(fileList[listTop + i], 36, y + (LIST_ROW_H - 10) / 2);
  }
  if (fileCount > rows) {
    int y = DISP_H - 80;
    M5.Display.setTextDatum(middle_center);
    M5.Display.fillRoundRect(16, y, (DISP_W - 48) / 2, 64, 10, colKeyLight());
    M5.Display.setTextColor(black, colKeyLight());
    M5.Display.drawString("UP", 16 + (DISP_W - 48) / 4, y + 32);
    M5.Display.fillRoundRect(32 + (DISP_W - 48) / 2, y, (DISP_W - 48) / 2, 64, 10, colKeyLight());
    M5.Display.drawString("DOWN", 32 + (DISP_W - 48) * 3 / 4, y + 32);
  }
}

// ---------------- program loading ----------------
static void resetMachineMemory() {
  memset(emu->mem, 0, VW200::kMemSize);
  memset(emu->lcdRam, 0, sizeof(emu->lcdRam));
  emu->pageU = emu->pageL = emu->lcdDir = 0;
  emu->lcdDirty = true;
  emu->screenMode = 0; emu->curX = 0; emu->curY = 0;
  emu->keyMode = 0; emu->keyMap = 0; emu->waitState = 0;
  emu->powerSaveDepth = 0;
  emu->waitTimerDeadline = 0; emu->nowMs = 0; emu->waitUntilMs = 0;
  emu->exited = false; emu->blockedOnKey = false;
  emu->sndFreq = 0; emu->sndOn = false;
  emu->sramDirty = false;
  emu->loadFontRom(FONTROM_IMAGE, FONTROM_SIZE);
}

static bool startProgramFromFile(const String& path) {
  resetMachineMemory();

  // Restore this program's SRAM first, then load the .psa image over
  // it: program code/data always comes fresh from the .psa, while save
  // data outside the image records survives between runs.
  String base = path.substring(path.lastIndexOf('/') + 1);
  int dot = base.lastIndexOf('.');
  if (dot > 0) base = base.substring(0, dot);
  curSrmPath = "/VW200EMU/" + base + ".srm";
  if (SD.exists(curSrmPath)) {
    File sf = SD.open(curSrmPath, FILE_READ);
    if (sf && sf.size() == SRAM_SIZE) {
      sf.read(emu->mem + 0x100000, SRAM_SIZE);
      Serial.printf("[load] restored %s\n", curSrmPath.c_str());
    }
    if (sf) sf.close();
  }

  File f = SD.open(path, FILE_READ);
  if (!f) { Serial.printf("[load] cannot open %s\n", path.c_str()); return false; }
  uint32_t written = 0;
  int bad = 0;
  String line;
  line.reserve(256);
  while (f.available()) {
    int c = f.read();
    if (c == '\n' || c < 0) {
      if (psa_parse_line(line.c_str(), emu->mem, VW200::kMemSize, &written) < 0) bad++;
      line = "";
    } else if (c != '\r') {
      line += (char)c;
    }
  }
  if (line.length() &&
      psa_parse_line(line.c_str(), emu->mem, VW200::kMemSize, &written) < 0) bad++;
  f.close();
  Serial.printf("[load] %s: %u bytes, %d bad records\n", path.c_str(), written, bad);
  if (written == 0) return false;

  // clock for the emulated sysvars (Tab5 has an RTC)
  uint16_t days = 0; uint8_t hh = 0, mm = 0, ss = 0;
  auto dt = M5.Rtc.getDateTime();
  {
    int y = dt.date.year, mo = dt.date.month, d = dt.date.date;
    static const int mdays[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
    long total = 0;
    for (int yy = 1995; yy < y; yy++) total += ((yy % 4 == 0 && yy % 100 != 0) || yy % 400 == 0) ? 366 : 365;
    for (int i = 1; i < mo; i++) { total += mdays[i - 1]; if (i == 2 && ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0)) total += 1; }
    total += d - 1;
    days = (uint16_t)total;
    hh = dt.time.hours; mm = dt.time.minutes; ss = dt.time.seconds;
    emu->clkYear = y; emu->clkMon = mo; emu->clkDay = d;
    emu->clkHour = hh; emu->clkMin = mm; emu->clkSec = ss;
    emu->clkWday = dt.date.weekDay;
  }
  emu->setupSystem(days, hh, mm, ss, (uint8_t)(esp_random() & 0xFF));
  emu->startProgram();
  emu->sramDirty = false;
  curPsaPath = path;
  runStatus = VW200::RUN_OK;
  lastSaveMs = millis();
  pushedValid = false;
  renderPending = true;
  return true;
}

static void enterRunning() {
  running = true;
  drawChrome();
  for (int i = 0; i < BTN_N; i++) BTNS[i].down = false;
  drawButtons();
  renderScreen();
}

static void leaveRunning() {
  if (emu->sramDirty) saveSramNow();
  running = false;
  sndWantOn = false;
  applySound();
  fileCount = 0;
  if (sdOk) { scanDir("/"); scanDir("/VW200EMU"); }
  if (listTop >= fileCount) listTop = 0;
  drawSelector();
}

// ---------------- touch ----------------
// Presses are taken from the latched wasPressed() edge, so a short tap is
// never dropped even if it begins and ends between two loop iterations.
// A press is held for at least ~80ms of emulator time so a program's own
// edge detection always sees it; releases follow the physical touch.
static uint32_t btnDownAt[BTN_N] = { 0 };
static uint32_t btnAbsentSince[BTN_N] = { 0 };
static uint32_t btnReleasedAt[BTN_N] = { 0 };
static void pollTouchRunning() {
  bool inside[BTN_N] = { false };
  int count = M5.Touch.getCount();
  uint32_t now = millis();
  for (int i = 0; i < count; i++) {
    auto t = M5.Touch.getDetail(i);
    for (int j = 0; j < BTN_N; j++) {
      Btn& b = BTNS[j];
      if (t.x < b.x || t.x >= b.x + b.w || t.y < b.y || t.y >= b.y + b.h) continue;
      if (t.isPressed()) inside[j] = true;
      // ignore a re-press within 150ms of release: contact flicker
      // must not queue the key again, but the hold itself is NOT
      // extended (extending it made menu taps move two items)
      if (t.wasPressed() && !b.down && now - btnReleasedAt[j] >= 150) {
        b.down = true; btnDownAt[j] = now;
        if (b.mode == 0) emu->pressKey(b.kcd, b.ksc);
        else if (b.mode == 1) emu->holdScan(b.ksc);
        else if (b.mode == 2) emu->queueKey(b.kcd);
        else if (b.kcd == HOST_SOUND) { soundOn = !soundOn; }
        else if (b.kcd == HOST_EXIT) { leaveRunning(); return; }
        else if (b.kcd == HOST_ROTATE) { toggleOrientation(); return; }
        drawButtons(j);
      }
    }
  }
  for (int j = 0; j < BTN_N; j++) {
    Btn& b = BTNS[j];
    if (inside[j]) btnAbsentSince[j] = 0;
    else if (b.down && btnAbsentSince[j] == 0) btnAbsentSince[j] = now;
    if (b.down && !inside[j] && now - btnDownAt[j] >= 40) {
      b.down = false;
      btnAbsentSince[j] = 0;
      btnReleasedAt[j] = now;
      if (b.mode == 0) emu->releaseKey(b.kcd, b.ksc);
      else if (b.mode == 1) emu->releaseScan(b.ksc);
      drawButtons(j);
    }
  }
}

// Immediate feedback on file tap: invert the tapped row and show a
// radial spinner + "Loading..." while the .psa is read from TF card,
// so it is clear the tap registered and loading is in progress.
static void drawLoadingFeedback(int idx) {
  int row = idx - listTop;
  int y = LIST_TOP_Y + row * LIST_ROW_H;
  const uint16_t white = M5.Display.color565(255, 255, 255);
  M5.Display.fillRoundRect(16, y, DISP_W - 32, LIST_ROW_H - 10, 10, colAccent());
  M5.Display.setTextColor(white, colAccent());
  M5.Display.setFont(&fonts::Font4);
  M5.Display.setTextSize(1);
  M5.Display.setTextDatum(middle_left);
  M5.Display.drawString(fileList[idx], 36, y + (LIST_ROW_H - 10) / 2);
  // radial spinner (12 spokes, fading) at screen centre
  int cx = DISP_W / 2, cy = DISP_H / 2;
  M5.Display.fillRoundRect(cx - 150, cy - 90, 300, 180, 16, colBezel());
  M5.Display.drawRoundRect(cx - 150, cy - 90, 300, 180, 16, colKeyLight());
  for (int i = 0; i < 12; i++) {
    float a = i * 0.5236f;
    int g = 60 + i * 16;
    uint16_t c = M5.Display.color565(g, g, g + 8);
    int x1 = cx + (int)(26 * cosf(a)), y1 = cy - 24 + (int)(26 * sinf(a));
    int x2 = cx + (int)(42 * cosf(a)), y2 = cy - 24 + (int)(42 * sinf(a));
    M5.Display.drawLine(x1, y1, x2, y2, c);
    M5.Display.drawLine(x1 + 1, y1, x2 + 1, y2, c);
  }
  M5.Display.setTextColor(white, colBezel());
  M5.Display.setTextDatum(middle_center);
  M5.Display.drawString("Loading...", cx, cy + 48);
}

static void pollTouchSelector() {
  int count = M5.Touch.getCount();
  for (int i = 0; i < count; i++) {
    auto t = M5.Touch.getDetail(i);
    if (!t.wasPressed()) continue;
    if (t.x >= DISP_W - 184 && t.y < 80) { toggleOrientation(); return; }
    int rows = listVisibleRows();
    if (fileCount > rows && t.y >= DISP_H - 80 && t.y < DISP_H - 16) {
      if (t.x < DISP_W / 2) { if (listTop > 0) listTop--; }
      else if (listTop + rows < fileCount) listTop++;
      drawSelector();
      return;
    }
    if (t.y >= LIST_TOP_Y) {
      int idx = listTop + (t.y - LIST_TOP_Y) / LIST_ROW_H;
      if (idx < fileCount && (t.y - LIST_TOP_Y) % LIST_ROW_H < LIST_ROW_H - 10) {
        Serial.printf("[select] %s\n", fileList[idx].c_str());
        drawLoadingFeedback(idx);
        if (startProgramFromFile(fileList[idx])) { enterRunning(); return; }
        drawSelector(); // load failed: stay on selector
        return;
      }
    }
  }
}

// ---------------- orientation ----------------
// Portrait: LCD on top (scale 3 = 600x960), keypad below — like the
// open VW-200. Landscape: LCD on the left (scale 2 = 400x640), keypad
// on the right with much taller keys. ROTATE switches at any time,
// on both the selector and the running screen.
static void applyOrientation() {
  M5.Display.setRotation(landscape ? 1 : 0);
  DISP_W = M5.Display.width();
  DISP_H = M5.Display.height();
  if (!landscape) {
    LCD_SCALE = 3;
    LCD_W = 200 * LCD_SCALE; LCD_H = 320 * LCD_SCALE;
    LCD_X = (DISP_W - LCD_W) / 2; LCD_Y = 8;
    layoutButtons(12, LCD_Y + LCD_H + 8, DISP_W - 24, DISP_H - (LCD_Y + LCD_H + 8) - 12);
  } else {
    LCD_SCALE = 2;
    LCD_W = 200 * LCD_SCALE; LCD_H = 320 * LCD_SCALE;
    LCD_X = 24; LCD_Y = (DISP_H - LCD_H) / 2;
    int areaX = LCD_X + LCD_W + 24;
    layoutButtons(areaX, 16, DISP_W - areaX - 16, DISP_H - 32);
  }
  pushedValid = false;
  renderPending = true;
}

static void toggleOrientation() {
  landscape = !landscape;
  applyOrientation();
  if (running) { drawChrome(); drawButtons(); renderScreen(); }
  else drawSelector();
}

// ---------------- Arduino entry points ----------------
void setup() {
  Serial.begin(115200);
  auto cfg = M5.config();
  M5.begin(cfg);
  Serial.printf("touch enabled: %d\n", (int)M5.Touch.isEnabled());
  M5.Display.fillScreen(colBody());
  M5.Display.setBrightness(200);   // soften the pure-white LCD background
  M5.Speaker.begin();
  M5.Speaker.setVolume(96);

  applyOrientation(); // portrait by default

  // Palette: pure white background, pure black pixels ("paper" look).
  // Mid-tone grays tint blue/violet on some panels, so no mid-tones.
  COL_ON = M5.Display.color565(0, 0, 0);
  COL_OFF = M5.Display.color565(255, 255, 255);

  // scratch sized for the largest LCD (portrait scale 3)
  fbScratch = (uint16_t*)ps_malloc((size_t)600 * 960 * 2);
  if (!fbScratch) fbScratch = (uint16_t*)malloc((size_t)600 * 960 * 2);
  if (!fbScratch) Serial.println("frame buffer allocation failed");

  saveSnap = (uint8_t*)ps_malloc(SRAM_SIZE);
  if (!saveSnap) saveSnap = (uint8_t*)malloc(SRAM_SIZE);

  uint8_t* mem = (uint8_t*)ps_malloc(VW200::kMemSize);
  if (!mem) mem = (uint8_t*)malloc(VW200::kMemSize);
  emu = new VW200(mem);
  emu->onSound = emuSound;
  emu->onBeep = emuBeep;
  resetMachineMemory();

  // Tab5 microSD sits on GPIO 39-44, not on the default SPI pins
  // (M5-Bus G5/G18/G19), so a plain SD.begin() never sees the card.
  // Pin assignment follows M5Stack's official Tab5 microSD example:
  // CS=42, SCK=43, MOSI=44, MISO=39.
  SPI.begin(43, 39, 44, 42);
  sdOk = SD.begin(42, SPI, 25000000);
  Serial.printf("TF card: %s\n", sdOk ? "ok" : "not found");
  if (sdOk) { scanDir("/"); scanDir("/VW200EMU"); }
  drawSelector();
  lastMs = millis();
}

void loop() {
  M5.update();
  uint32_t now = millis();
  uint32_t elapsed = now - lastMs;
  lastMs = now;

  if (!running) {
    pollTouchSelector();
    delay(10);
    return;
  }

  // Credit at most 50ms per loop and run the emulator in <=8ms slices,
  // polling touch and pushing the LCD between slices. The previous
  // design credited up to 240ms and ran it in one burst: a slow render
  // push made the game jump ahead several frames with no redraw and
  // no touch sampling (taps swallowed, keys seen held for ~3 repeats).
  // Dropping excess credit makes the emulation slow down slightly
  // under load instead of jumping.
  if (elapsed > 50) elapsed = 50;
  uint32_t remain = elapsed;
  while (true) {
    pollTouchRunning(); // sample input before spending time in the emulator/render
    if (!running) return; // EXIT was pressed
    if (remain == 0) break;
    uint32_t slice = remain > 8 ? 8 : remain;
    remain -= slice;
    if (runStatus == VW200::RUN_WAITING || runStatus == VW200::RUN_BLOCKED) {
      emu->nowMs += slice; // virtual clock follows real time while the CPU idles
    }
    if (runStatus != VW200::RUN_EXITED && runStatus != VW200::RUN_HALTED) {
      runStatus = emu->run((int)(slice * 1000)); // 840 kHz effective (see vw200.cpp)
    }
    if (runStatus == VW200::RUN_EXITED) { // program returned to the system
      Serial.println("[exit] program exited");
      leaveRunning();
      return;
    }
    if (emu->lcdDirty) {
      emu->lcdDirty = false;
      if (lcdRamHash() != lastLcdHash) renderPending = true; // content changed
    }
    uint32_t now2 = millis();
    if (renderPending && now2 - lastRenderMs >= 16) {
      renderPending = false;
      lastLcdHash = lcdRamHash();
      lastRenderMs = now2;
      renderScreen();
    }
    M5.update(); // keep the touch latch fresh between slices
  }
  applySound();
  stepSave();
  delay(1);
}
