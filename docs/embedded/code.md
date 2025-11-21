#  Embedded Code

The full embedded program running on the **WeMos D1 Mini (ESP8266)** controls all hardware interactions of the Smart Time Registration system.
It reads RFID tags, controls LEDs and the LCD screen, sends data to the backend API, and supports both **remote** and **physical** restart.

Your full code is stored in GitLab and can be accessed here:

**[View main embedded code (.ino file)](https://gitlab.fdmci.hva.nl/IoT/herkansers/iot-herkansing-aghyad-othman/-/blob/main/docs/embedded/code.md?ref_type=heads)**

This page explains the structure of the code, the goal of each component, and shows the most important parts as highlighted snippets.

---

#  1. Code Overview

The embedded code follows all required **HvA IoT Coding Conventions (CC#01–CC#06)**:

*  Author & license header
*  Consistent indentation
*  No magic numbers (using `#define` or `const`)
*  Clear comments explaining logic
*  Functions split to avoid duplication
*  Consistent naming conventions (`camelCase` & `SCREAMING_SNAKE_CASE`)