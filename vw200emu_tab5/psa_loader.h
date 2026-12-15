// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Kyosuke Ishikawa
// Part of the VW-200 emulator for M5Stack Tab5. See LICENSE and NOTICE.
// PSA file loader: VW-200 user programs are distributed as Motorola
// S-record text (.psa). Each data record carries a physical address in
// the 2MB machine space (program image normally starts at 0x100210).
// Pure C++ so it can be host-tested.
#pragma once
#include <cstdint>
#include <cstddef>
#include <cstring>

static inline int psa_hexval(char c) {
  if (c >= '0' && c <= '9') return c - '0';
  if (c >= 'a' && c <= 'f') return c - 'a' + 10;
  if (c >= 'A' && c <= 'F') return c - 'A' + 10;
  return -1;
}

// Parse one S-record line into mem[]. Returns:
//   1 = data record loaded, 0 = non-data record (header/termination/
//       blank), -1 = malformed line or address out of range.
static inline int psa_parse_line(const char* line, uint8_t* mem, size_t memSize,
                                 uint32_t* bytesWritten) {
  while (*line == ' ' || *line == '\t' || *line == '\r' || *line == '\n') line++;
  if (*line == '\0') return 0;
  if (line[0] != 'S' && line[0] != 's') return -1;
  char type = line[1];
  if (type == '0' || type == '5' || type == '6' || type == '7' ||
      type == '8' || type == '9')
    return 0; // header / count / termination
  int addrBytes;
  if (type == '1') addrBytes = 2;
  else if (type == '2') addrBytes = 3;
  else if (type == '3') addrBytes = 4;
  else return -1;

  auto byteAt = [&](size_t hexPos) -> int {
    int hi = psa_hexval(line[hexPos]);
    int lo = psa_hexval(line[hexPos + 1]);
    if (hi < 0 || lo < 0) return -1;
    return (hi << 4) | lo;
  };
  int count = byteAt(2); // bytes following: address + data + checksum
  if (count < addrBytes + 1) return -1;
  if (std::strlen(line) < (size_t)(4 + count * 2)) return -1;

  uint32_t addr = 0;
  int sum = count;
  for (int i = 0; i < addrBytes; i++) {
    int b = byteAt(4 + i * 2);
    if (b < 0) return -1;
    addr = (addr << 8) | (uint32_t)b;
    sum += b;
  }
  int dataLen = count - addrBytes - 1;
  if (addr + (uint32_t)dataLen > memSize) return -1;
  for (int i = 0; i < dataLen; i++) {
    int b = byteAt(4 + (addrBytes + i) * 2);
    if (b < 0) return -1;
    mem[addr + i] = (uint8_t)b;
    sum += b;
  }
  int chk = byteAt(4 + (count - 1) * 2);
  if (chk < 0 || ((sum + chk) & 0xFF) != 0xFF) return -1;
  if (bytesWritten) *bytesWritten += (uint32_t)dataLen;
  return 1;
}
