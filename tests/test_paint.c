#include "paint.h"
#include <assert.h>
#include <stdio.h>

static Canvas c;

static void test_debounce(void) {
    Button mode = {0};
    assert(!pressed(&mode, true, 0));
    assert(!pressed(&mode, false, 5));
    assert(!pressed(&mode, true, 10));
    assert(!pressed(&mode, true, 34));
    assert(pressed(&mode, true, 35));
    for (uint32_t t = 40; t < 2040; t += 10) assert(!pressed(&mode, true, t));
    assert(!pressed(&mode, false, 2040));
    assert(!pressed(&mode, true, 2045));  // release bounce
    assert(!pressed(&mode, true, 2090));
    assert(!pressed(&mode, false, 2100));
    assert(!pressed(&mode, false, 2125));
    assert(!pressed(&mode, true, UINT32_MAX - 10));
    assert(!pressed(&mode, true, 13));
    assert(pressed(&mode, true, 14));
}

static void test_palette_and_cursor(void) {
    canvas_init(&c);
    assert(c.color == WHITE_INDEX && !c.drawing);
    int x = c.x, y = c.y;
    for (int i = 0; i < COLOR_COUNT; ++i) {
        canvas_next_color(&c);
        assert(c.color == i);
        canvas_step(&c, 1, 0, true);
        assert(canvas_pixel(&c) == i);
        canvas_step(&c, 0, 0, true);
    }
    for (int i = COLOR_COUNT - 1; i >= 0; --i) {
        canvas_step(&c, -1, 0, false);
        assert(!c.drawing && canvas_pixel(&c) == i);
    }
    assert(c.x == x && c.y == y);
    canvas_clear(&c);
    for (int i = 0; i <= COLOR_COUNT; ++i) {
        assert(canvas_pixel(&c) == 0);
        canvas_step(&c, 1, 0, false);
    }
}

static void test_edges(void) {
    canvas_init(&c);
    canvas_step(&c, 0, 0, true);
    for (int i = 0; i < 500; ++i) canvas_step(&c, -1, -1, false);
    assert(c.x == 0 && c.y == FIRST_ROW && canvas_pixel(&c) == WHITE_INDEX);
    for (int i = 0; i < 500; ++i) canvas_step(&c, 1, 1, false);
    assert(c.x == WIDTH_PX - 1 && c.y == LAST_ROW);
    canvas_clear(&c);
    assert(canvas_pixel(&c) == 0 && c.drawing && c.color == WHITE_INDEX);
}

int main(void) {
    test_debounce();
    test_palette_and_cursor();
    test_edges();
    puts("Paint controls and canvas checks passed.");
    return 0;
}
