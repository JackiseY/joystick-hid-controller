#ifndef PIXELART_PAINT_H
#define PIXELART_PAINT_H

#include <stdbool.h>
#include <stdint.h>

// Keep the palette and mode label outside the editable region.
enum {
    WIDTH_PX = 240, FIRST_ROW = 21, LAST_ROW = 299,
    COLOR_COUNT = 12, WHITE_INDEX = COLOR_COUNT - 1,
    DEBOUNCE_MS = 25
};

typedef struct {
    bool raw, stable;
    uint32_t changed_ms;
} Button;

typedef struct {
    uint8_t pixels[LAST_ROW - FIRST_ROW + 1][WIDTH_PX];
    int x, y;
    uint8_t color;
    bool drawing;
} Canvas;

bool pressed(Button *button, bool down, uint32_t now_ms);
void canvas_init(Canvas *c);
void canvas_clear(Canvas *c);
void canvas_next_color(Canvas *c);
uint8_t canvas_pixel(const Canvas *c);
void canvas_step(Canvas *c, int dx, int dy, bool toggle);

#endif
