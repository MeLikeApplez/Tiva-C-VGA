#include "Screen.h"

void ClearScreen() {
    uint32_t i;
    uint32_t size = sizeof(frame_buffer) / sizeof(frame_buffer[0]);
    for(i = 0; i < size; i++) {
        frame_buffer[i] = 0;
    }
}

void SetPixel(uint32_t x, uint32_t y, uint32_t value) {
    // account for weird display pixel shifting
    uint32_t bitIndex = (x % 16) + 5;
    uint32_t bitMask = 0x8000 >> bitIndex;
    uint32_t frameBufferIndex = (x / 16) + (y * FRAME_BUFFER_WIDTH_BIT);

    // Overflow check
    if(bitIndex >= 16) {
        if(value) {
            bitMask = 0x8000 >> (bitIndex - 16);

            frame_buffer[frameBufferIndex + 1] |= bitMask;
        } else {
            frame_buffer[frameBufferIndex + 1] &= ~bitMask;
        }
    } else {
        if(value) {
            frame_buffer[frameBufferIndex] |= bitMask;
        } else {
            frame_buffer[frameBufferIndex] &= ~bitMask;
        }
    }
}

void FillRect(uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t value) {
    if(VGA_USE_LOW_RESOLUTION_SCALING) {
        if(x > SCREEN_WIDTH_LRS || y > SCREEN_HEIGHT_LRS) {
            // bounds checking (do nothing if it's out of bounds)
            return;
        }

        height *= 10;
        y *= 10;
    } else {
        if(x > SCREEN_WIDTH || y > SCREEN_HEIGHT) {
            // bounds checking (do nothing if it's out of bounds)
            return;
        }
    }

    int u, v;
    for(u = x; u < x + width; u++) {
        for(v = y; v < y + height; v++) {
            SetPixel(u, v, value);
        }
    }
}

void SetPixelChunk(uint32_t x, uint32_t y, uint32_t value) {
    // There is a shift when painting a pixel (idk why)
    // To overcome this, this will shift over the bits to the next available buffer
    // The pixel actually shows at where the 1 is indicated here (0000 0100 0000 0000)
    // Thats where it really starts, everything else to the 1's right will be displayed
    // Same logic is applied for the SetPixel() function above
    uint32_t overflowByte = value & 0xF;
    uint32_t overflowIndex = overflowByte ? 0x1 : 0x0;

    value = value >> 0x4;
    uint32_t index = x + (y * FRAME_BUFFER_WIDTH_BIT);

    frame_buffer[index] = value;
    if(overflowIndex) {
        frame_buffer[index + overflowIndex] |= overflowByte << 12;
    }
}
