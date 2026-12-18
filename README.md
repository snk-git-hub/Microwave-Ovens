<h1 align="center"> Microwave Oven – Embedded System</h1>

<p align="center">
  A microwave oven controller built in embedded C on the PIC16F877A, tested in PICSimLab.
</p>



##  About

This project was built during my embedded systems internship at **Emertxe Information Technology**. The firmware is written in C using **MPLAB X IDE** and tested on the **PICSimLab** simulator (PICGenios board). It models how a microwave oven works from the embedded side: keypad input, CLCD display, timers and power control.

A microwave oven heats food by exposing it to electromagnetic radiation in the microwave frequency range. It is an embedded system that interacts with its environment through sensors and actuators.

> **Embedded System = Hardware + Software**

---

## Features

- Power-on screen and menu on the CLCD
- Matrix keypad input for modes and cooking time
- Timer-based countdown after start
- Start / pause / stop control

> Edit this list to match your final build.

---

## Block Diagram

| Block | Role |
|-------|------|
| MCU | Central controller, runs the firmware |
| Power circuit | Supplies high voltage to the magnetron |
| IGBT + coupler | Switches the power circuit, driven by PWM |
| Magnetron | Generates the microwaves |
| Temp / humidity sensor | Read by the MCU through the A/D converter |
| LCD / LED display | Shows time, mode and status |
| Key matrix | User input |
| Non-volatile memory | Stores settings |
| POR IC | Power-on reset |

Physical parts: stirrer, waveguide, cooking cavity, turntable, door and choke.

<!-- Add your images: ![Block diagram](images/block_diagram.png) -->

---

##  Working Principle

The **magnetron** converts electricity from the power outlet into high-powered microwaves. These are sent through a waveguide into the cooking cavity, where they make the water molecules in the food vibrate and heat it. The stirrer and turntable spread the heat evenly.

---

## Tools Used

| Tool | Purpose |
|------|---------|
| MPLAB X IDE v5.50 | Writing and building the firmware |
| PICSimLab (PICGenios, PIC16F877A) | Simulating and testing the board |

### PICSimLab board peripherals

RS232, LEDs, buzzer, digital keypad, seven-segment displays, matrix keypad, LM35 temperature sensor, I2C (RTC / EEPROM), GPIO.

---

##  Project Structure

```
MicrowaveOven/
├── main.c / main.h      # Main loop, power-on screen, menu, modes
├── clcd.c / clcd.h      # Character LCD driver
├── keypad.c / keypad.h  # Matrix keypad driver
├── timers.c             # Timer setup for the countdown
├── isr.c                # Interrupt service routine
└── README.md
```

---

## Getting Started

1. Clone the repository
   ```bash
   git clone https://github.com/<your-username>/<your-repo>.git
   ```
2. Open the project in **MPLAB X IDE v5.50**.
3. Build the project to generate the `.hex` file.
4. Open **PICSimLab**, choose the **PICGenios** board with **PIC16F877A**.
5. Load the `.hex` file and run the simulation.

---

##  Other Applications of Microwaves

- Detecting non-metallic weapons
- Postal screening of envelopes for bacteria
- Homeland security applications
- Detection of hidden weapons and explosives
- Chemical / biological detection and security screening

---

## Advantages and Disadvantages

| Advantages | Disadvantages |
|------------|---------------|
| Volumetric heating | High equipment cost |
| Quick and convenient heating | Unsafe dishes can react chemically with food |
| Precise control through the user interface | High microwave exposure can burn body tissue |

---

##  Conclusion

Microwave processing technology requires learning and understanding. Microwave ovens will keep evolving with technology, and future large-scale applications are likely to take full advantage of the unique characteristics of microwaves.

---

## 👤 Author

**Saad Zaheer Ansari**
Embedded Systems Intern, Emertxe Information Technology
