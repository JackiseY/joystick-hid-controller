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

## Hardware

| Breadboard prototype | Powered PCB with external joystick |
| :---: | :---: |
| [![Breadboard with the Proton board, two LCDs, keypad and seven-segment display](media/breadboard.webp)](media/breadboard.webp) | [![Proton board powered on the custom PCB with a wired joystick and two buttons](media/pcb-test.jpeg)](media/pcb-test.jpeg) |

[![PCB layout showing the joystick footprint, Proton headers and two buttons](media/pcb-layout.png)](media/pcb-layout.png)

[PCB design files](Joystick-Controller-PCB/) · [All photos and video](media/)

## Team

Andrew Loh, Bryan Chiang, Jingbo (Jackie) Yue, and Roy Liu · [Original team repository](https://github.com/bchiang100/joystick-hid-controller)
