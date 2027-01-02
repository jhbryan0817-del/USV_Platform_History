#pragma once
#include <stdint.h>

// Recognise checksum-valid NMEA sentences or UBX frames without logging coordinates.
class Frames {
  enum State { idle, nmea, high, low, sync2, cls, id, lenLo, lenHi, payload, ckA, ckB };
  State state = idle;
  uint16_t remaining = 0;
  uint8_t a = 0, b = 0;
  static int hexDigit(uint8_t c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
  }
  void sum(uint8_t c) { a += c; b += a; }
public:
  bool feed(uint8_t c) {
    switch (state) {
      case idle:
        if (c == '$') { a = 0; remaining = 0; state = nmea; }
        else if (c == 0xb5) state = sync2;
        break;
      case nmea:
        if (c == '*' && remaining >= 5) state = high;
        else if (c == '$') { a = 0; remaining = 0; }
        else if (c < 32 || c > 126 || ++remaining > 160) state = idle;
        else a ^= c;
        break;
      case high: state = hexDigit(c) == (a >> 4) ? low : idle; break;
      case low: state = idle; return hexDigit(c) == (a & 15);
      case sync2: a = b = 0; state = c == 0x62 ? cls : idle; break;
      case cls: sum(c); state = id; break;
      case id: sum(c); state = lenLo; break;
      case lenLo: sum(c); remaining = c; state = lenHi; break;
      case lenHi:
        sum(c); remaining |= uint16_t(c) << 8;
        state = remaining > 2048 ? idle : (remaining ? payload : ckA);
        break;
      case payload: sum(c); if (--remaining == 0) state = ckA; break;
      case ckA: state = c == a ? ckB : idle; break;
      case ckB: state = idle; return c == b;
    }
    return false;
  }
};

