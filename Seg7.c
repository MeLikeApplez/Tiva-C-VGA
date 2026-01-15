#include "seg7.h"

uint8_t digit_encoding_table[11] = {
        0b00111111, // 0
        0b00000110, // 1
        0b01011011, // 2
        0b01001111, // 3
        0b01100110, // 4
        0b01101101, // 5
        0b01111101, // 6
        0b00000111, // 7
        0b01111111, // 8
        0b01100111, // 9
        0b00000000, // Clear digit
};

void DrawDigit(uint32_t x, uint32_t y, uint8_t digit) {
    digit = digit <= 10 ? digit : 11;

    uint8_t encodedDigit = digit_encoding_table[digit];

    FillRect(1 + x, 0 + y, 5, 1, (encodedDigit >> 0) & 0x1);
    FillRect(6 + x, 1 + y, 1, 5, (encodedDigit >> 1) & 0x1);
    FillRect(6 + x, 7 + y, 1, 5, (encodedDigit >> 2) & 0x1);
    FillRect(1 + x, 12 + y, 5, 1, (encodedDigit >> 3) & 0x1);
    FillRect(0 + x, 7 + y, 1, 5, (encodedDigit >> 4) & 0x1);
    FillRect(0 + x, 1 + y, 1, 5, (encodedDigit >> 5) & 0x1);
    FillRect(1 + x, 6 + y, 5, 1, (encodedDigit >> 6) & 0x1);
}

void DrawColon(uint32_t x, uint32_t y, uint8_t value) {
    value = value ? 0x1 : 0x0;

    FillRect(x + 1, y + 2, 2, 2, value);
    FillRect(x + 1, y + 8, 2, 2, value);
}

void DisplaySeg7(Seg7Display *seg7, uint32_t x, uint32_t y) {
    seg7->digit[0] = (seg7->hours / 10) % 6;
    seg7->digit[1] = seg7->hours % 10;

    seg7->digit[2] = (seg7->minutes / 10) % 6;
    seg7->digit[3] = seg7->minutes % 10;

    seg7->digit[4] = (seg7->seconds / 10) % 6;
    seg7->digit[5] = seg7->seconds % 10;

    // Hours
    DrawDigit(x, y, seg7->digit[0]);
    DrawDigit(x + 10, y, seg7->digit[1]);

    DrawColon(x + 21, y, seg7->colon_on ? 1 : 0);

    // Minutes
    DrawDigit(x + 30, y, seg7->digit[2]);
    DrawDigit(x + 40, y, seg7->digit[3]);

    DrawColon(x + 51, y, seg7->colon_on ? 1 : 0);

    // Seconds
    DrawDigit(x + 60, y, seg7->digit[4]);
    DrawDigit(x + 70, y, seg7->digit[5]);
}
