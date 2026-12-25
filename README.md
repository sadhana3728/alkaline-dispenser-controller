PROJECT OVERVIEW:

The **Alkaline Dispenser Controller** is an Arduino Uno-based embedded prototype that simulates the control panel of a smart alkaline water dispenser. It lets users choose from five pH levels (5.5, 7.5, 8.5, 9.5, and 10.5) or trigger a Stop/Flush cycle using debounced push buttons, providing immediate feedback through an I2C SSD1306 OLED display (with animated water droplet and wave visuals), a buzzer, and Pump/Outlet status LEDs.


FEATURES:

> Startup Screen: Displays `ALKALINE DISPENSE CONTROLLER` with animated water waves on boot; both LEDs remain OFF.
> 5 pH Level Selections: Dedicated push buttons for **pH 5.5, 7.5, 8.5, 9.5, and 10.5.
> Animated OLED UI: Custom water droplet icon and rippling wave animation drawn dynamically using `Adafruit_GFX` and `math.h`.
> Audio & Visual Feedback: Single confirmation beep (`2000 Hz`) on pH selection, plus dedicated Pump (Green) and Outlet (Blue) status LEDs.
> Stop / Flush Mode: Immediately stops the pump indicator, activates the outlet indicator, and plays a `FLUSHING` wave animation.
> Reliable Input Handling: Non-blocking `millis()` button debouncing (`50 ms`) with internal `INPUT_PULLUP` resistors.


HARDWARE MAPPING:

<img width="524" height="295" alt="Screenshot 2026-12-25 141150" src="https://github.com/user-attachments/assets/732132ca-18fd-4bd0-b4bf-d5318c2ff1cb" />

REQUIRED LIBRARY:

Install these libraries in the Arduino IDE via **Sketch → Include Library → Manage Libraries**:
- `Adafruit SSD1306`
- `Adafruit GFX Library`
- `Wire` (built-in)
- `math.h` (built-in)

  
CIRCUIT CONNECTIONS:

<p align="center">
  <img width="400" alt="Circuit Connections" src="https://github.com/user-attachments/assets/80892a7d-3537-4487-8be0-5b504a8465ce" />
</p>

<p align="center">
  <img width="400" alt="Circuit Connections" src="https://github.com/user-attachments/assets/99756397-6c9c-42a5-8a80-f5c041519caf" />
</p>

<p align="center">
  <img width="448" height="296" alt="image" src="https://github.com/user-attachments/assets/500fd12f-775c-4e93-be8f-e6f2d6f0a088" />
</p>


VIDEO DEMO:

https://drive.google.com/file/d/1KhuvQMfV8QSDEUKvggkDKNy4YdaHwIEC/view?usp=drivesdk
