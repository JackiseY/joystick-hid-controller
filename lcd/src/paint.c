#include "paint.h"
#include <string.h>

bool pressed(Button *b, bool down, uint32_t now_ms) {
    if (down != b->raw) {
        b->raw = down;
        b->changed_ms = now_ms;
    }
    // Unsigned elapsed time also works across a millisecond counter wrap.
    if (down == b->stable || now_ms - b->changed_ms < DEBOUNCE_MS)
        return false;
    b->stable = down;
    return down;
}

void canvas_clear(Canvas *c) {
    memset(c->pixels, 0, sizeof c->pixels);
}

void canvas_init(Canvas *c) {
    canvas_clear(c);
    c->x = WIDTH_PX / 2;
    c->y = (FIRST_ROW + LAST_ROW) / 2;
    c->drawing = false;
    c->color = WHITE_INDEX;
}

void canvas_next_color(Canvas *c) {
    c->color = (c->color + 1) % COLOR_COUNT;
}

uint8_t canvas_pixel(const Canvas *c) {
    return c->pixels[c->y - FIRST_ROW][c->x];
}

void canvas_step(Canvas *c, int dx, int dy, bool toggle) {
    if (toggle) c->drawing = !c->drawing;
    if (c->drawing) c->pixels[c->y - FIRST_ROW][c->x] = c->color;
    if (dx < 0 && c->x > 0) --c->x;
    if (dx > 0 && c->x < WIDTH_PX - 1) ++c->x;
    if (dy < 0 && c->y > FIRST_ROW) --c->y;
    if (dy > 0 && c->y < LAST_ROW) ++c->y;
    if (c->drawing) c->pixels[c->y - FIRST_ROW][c->x] = c->color;
}
