# Joystick Mouse with TFT Drawing Interface

**Purdue University · ECE 36200 · Fall 2025 · Team 57**

One analog joystick drives two applications on the RP2350. It moves a computer pointer over USB or draws in 12 colors on a TFT display.

[![USB mouse demo showing the joystick, breadboard and desktop as Firefox opens](media/preview.gif)](https://raw.githubusercontent.com/JackiseY/joystick-hid-controller/main/media/joystick-mouse.mp4)

**[Open the full USB mouse demo · 28.6 s](https://raw.githubusercontent.com/JackiseY/joystick-hid-controller/main/media/joystick-mouse.mp4)** · **[Project poster (PDF)](docs/ECE362_Team57_Poster.pdf)** · [Download MP4](https://github.com/JackiseY/joystick-hid-controller/raw/refs/heads/main/media/joystick-mouse.mp4)

The recording shows the breadboard prototype controlling a desktop. Watch the pointer move across the editor and open Firefox at about 13 seconds.

## Controls

The two applications are separate PlatformIO projects for the Proton board. Open `usb/` for the mouse or `lcd/` for PixelArt Pro+. Pressing the stick in PixelArt changes how the cursor behaves within the drawing app.

| Input | [USB HID mouse](usb/src/main.c) | [PixelArt Pro+](lcd/src/main.c) |
| --- | --- | --- |
| Move stick · GP40 / GP41 | Move the pointer | Move the cursor or draw a stroke |
| Press stick · GP20 | Middle click | Switch between cursor and draw |
| Left button · GP38 | Left click | Cycle through 12 colors |
| Right button · GP39 | Right click | Clear the canvas |

The PCB labels the right button **Save**. The drawing firmware clears the canvas when pressed.

## Drawing firmware and verification

The revised [drawing loop](lcd/src/main.c) polls the three active-low buttons. Each change must remain stable for 25 ms. A held button produces a single press, including the button that dismisses the startup screen. The status LED follows the debounced inputs. The USB application retains its original timer-driven HID reports.

The palette starts on white. The [canvas](lcd/src/paint.c) stores one color index per pixel in 66,960 bytes of static RAM. Rows 21–299 are editable on the 240 × 320 TFT. The palette and status text occupy separate rows. Moving the cursor restores the pixel beneath it. Clearing the canvas preserves the selected color and mode.

Run the host tests from the repository root with a C11 compiler.

```sh
cc -std=c11 -Wall -Wextra -Werror -pedantic -Ilcd/include lcd/src/paint.c tests/test_paint.c -o /tmp/test-paint
/tmp/test-paint
```

The [tests](tests/test_paint.c) cover bounce, long presses, timer wraparound, color selection, cursor traversal, clearing and movement at the canvas boundaries. The photographs and USB video document the original course prototype. The revised drawing firmware has been tested on a host computer and still needs a Proton board check.

For a board check, build and upload the LCD project from `lcd/` with PlatformIO and a PicoProbe. Hold the start button, verify that white stays selected, then hold the stick down to enter drawing mode once. Draw a line, switch to cursor mode and cross it. Check that the line remains intact, cycle the palette and clear the display with GP39.

## Hardware

| Breadboard prototype | Powered PCB with external joystick |
| :---: | :---: |
| [![Breadboard with the Proton board, two LCDs, keypad and seven-segment display](media/breadboard.webp)](media/breadboard.webp) | [![Proton board powered on the custom PCB with a wired joystick and two buttons](media/pcb-test.jpeg)](media/pcb-test.jpeg) |

[![PCB layout showing the joystick footprint, Proton headers and two buttons](media/pcb-layout.png)](media/pcb-layout.png)

[PCB design files](Joystick-Controller-PCB/) · [All photos and video](media/)

## Team

Andrew Loh, Bryan Chiang, Jingbo (Jackie) Yue, and Roy Liu · [Original team repository](https://github.com/bchiang100/joystick-hid-controller)
