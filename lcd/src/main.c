#include "pico/stdlib.h"
#include "hardware/spi.h"
#include "hardware/adc.h"
#include "lcd.h"
#include "paint.h"

#define PIN_SDI    19
#define PIN_CS     17
#define PIN_SCK    18
#define PIN_DC     16
#define PIN_nRESET 15

#define PIN_X_OUT 40
#define PIN_Y_OUT 41
#define PIN_JOYSTICK_BTN 20
#define PIN_NEXT_BTN 38
#define PIN_CLEAR 39
#define SELECTOR_COLOR 0x01FF

#define USER_LED 2

#define DEADZONE_RADIUS 500

#define TASKBAR_X1 40
#define TASKBAR_X2 200
#define TASKBAR_Y1 0
#define TASKBAR_Y2 20
#define TAN 0xF5AD

static Canvas canvas;
static const uint16_t colors[COLOR_COUNT] = {
    BLACK, 0x7BEF, 0x8000, RED, 0xFD20, YELLOW,
    GREEN, 0x07FF, BLUE, 0x8010, MAGENTA, WHITE
};

_Static_assert(WIDTH_PX == LCD_W && LAST_ROW < LCD_H, "Canvas must fit the TFT");
_Static_assert(FIRST_ROW > TASKBAR_Y2 && LAST_ROW < 300, "Reserve the control bars");

static void init_spi_lcd(void) {
    gpio_set_function(PIN_CS, GPIO_FUNC_SIO);
    gpio_set_function(PIN_DC, GPIO_FUNC_SIO);
    gpio_set_function(PIN_nRESET, GPIO_FUNC_SIO);

    gpio_set_dir(PIN_CS, GPIO_OUT);
    gpio_set_dir(PIN_DC, GPIO_OUT);
    gpio_set_dir(PIN_nRESET, GPIO_OUT);

    gpio_put(PIN_CS, 1);
    gpio_put(PIN_DC, 0);
    gpio_put(PIN_nRESET, 1);

    // initialize SPI0
    gpio_set_function(PIN_SCK, GPIO_FUNC_SPI);
    gpio_set_function(PIN_SDI, GPIO_FUNC_SPI);
    spi_init(spi0, 100 * 1000 * 1000);
    spi_set_format(spi0, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);
}

static void init_joystick(void) {
    adc_init();

    adc_gpio_init(PIN_X_OUT);
    adc_gpio_init(PIN_Y_OUT);

    for (int i = 0; i < 20; i++) {
        adc_select_input(0);
        adc_read();
        adc_select_input(1);
        adc_read();
        sleep_ms(10);
    }

    gpio_init(PIN_JOYSTICK_BTN); // joystick button
    gpio_set_dir(PIN_JOYSTICK_BTN, GPIO_IN);
    gpio_pull_up(PIN_JOYSTICK_BTN);
}

static void init_color_buttons(void) {
    // push buttons are in active low configuration for better reliability
    gpio_init(PIN_CLEAR);
    gpio_set_dir(PIN_CLEAR, GPIO_IN);
    gpio_pull_up(PIN_CLEAR);

    gpio_init(PIN_NEXT_BTN);
    gpio_set_dir(PIN_NEXT_BTN, GPIO_IN);
    gpio_pull_up(PIN_NEXT_BTN);
}

static void draw_taskbar(void) {
    LCD_DrawFillRectangle(TASKBAR_X1, TASKBAR_Y1, TASKBAR_X2, TASKBAR_Y2, TAN);

    int box_width = 12;
    int box_height = 15;
    int start_x = TASKBAR_X1 + 5;
    int start_y = TASKBAR_Y1 + 2;

    for (int i = 0; i < COLOR_COUNT; i++) {
        LCD_DrawFillRectangle(start_x + i*box_width, start_y, start_x + i*box_width + box_width - 2, start_y + box_height, colors[i]);
    }

    int sel_x = start_x + canvas.color * box_width;

    LCD_DrawRectangle(sel_x - 2, start_y - 2, sel_x + box_width, start_y + box_height + 2, SELECTOR_COLOR);
    LCD_DrawRectangle(sel_x - 1, start_y - 1, sel_x + box_width - 1, start_y + box_height + 1, SELECTOR_COLOR);
}

static int axis(unsigned channel) {
    adc_select_input(channel);
    sleep_us(10);
    int value = adc_read();
    return (value > 2048 + DEADZONE_RADIUS) - (value < 2048 - DEADZONE_RADIUS);
}

static void show_mode(void) {
    LCD_DrawFillRectangle(0, 300, LCD_W - 1, LCD_H - 1, BLACK);
    LCD_DrawString(5, 300, WHITE, BLACK, canvas.drawing ? "Mode: Draw" : "Mode: Cursor", 12, 0);
}

static void show_cursor(void) {
    uint16_t pixel = colors[canvas_pixel(&canvas)];
    // Draw a contrasting overlay without changing the underlying color index.
    LCD_DrawPoint(canvas.x, canvas.y, canvas.drawing ? pixel : (uint16_t)~pixel);
}

int main(void) {
    stdio_init_all();
    init_spi_lcd();
    LCD_Setup();
    LCD_Clear(BLACK);
    init_joystick();
    init_color_buttons();
    gpio_init(USER_LED);
    gpio_set_dir(USER_LED, GPIO_OUT);
    gpio_put(USER_LED, false);
    canvas_init(&canvas);
    draw_taskbar();
    LCD_DrawString(73, 150, WHITE, BLACK, "PixelArt Pro+", 16, 0);
    LCD_DrawString(24, 170, WHITE, BLACK, "Press either button", 16, 0);

    Button mode = {0}, next = {0}, clear = {0};
    bool started = false;
    while (true) {
        uint32_t now = to_ms_since_boot(get_absolute_time());
        bool toggle = pressed(&mode, !gpio_get(PIN_JOYSTICK_BTN), now);
        bool cycle = pressed(&next, !gpio_get(PIN_NEXT_BTN), now);
        bool erase = pressed(&clear, !gpio_get(PIN_CLEAR), now);
        gpio_put(USER_LED, mode.stable || next.stable || clear.stable);
        if (!started) {
            if (cycle || erase) {
                started = true;  // Consume the start press, even if held.
                LCD_DrawFillRectangle(0, FIRST_ROW, LCD_W - 1, LAST_ROW, BLACK);
                show_mode();
                show_cursor();
            }
        } else if (erase) {
            canvas_clear(&canvas);
            LCD_DrawFillRectangle(0, FIRST_ROW, LCD_W - 1, LAST_ROW, BLACK);
            show_cursor();
        } else if (!clear.stable) {
            if (cycle) {
                canvas_next_color(&canvas);
                draw_taskbar();
            }
            int x = canvas.x, y = canvas.y;
            uint8_t previous = canvas_pixel(&canvas);
            int dx = axis(1);  // PCB maps horizontal motion to ADC1.
            int dy = axis(0);
            // Leave a cleared canvas blank until movement or a new draw press.
            if (dx || dy || toggle || cycle) {
                canvas_step(&canvas, dx, dy, toggle);
                if (toggle) show_mode();
                if (x != canvas.x || y != canvas.y)
                    LCD_DrawPoint(x, y, colors[canvas.drawing ? canvas.color : previous]);
                show_cursor();
            }
        }
        sleep_ms(10);
    }
}
