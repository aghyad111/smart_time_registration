# Wiring Diagram & BOM

## Wiring Diagram

### Introduction
A **wiring diagram** shows exactly how all electronic components in the embedded device are connected.  
It is used to help others replicate the prototype and to ensure that the wiring is safe, correct, and clear.  
The diagram visualizes each component (WeMos D1 Mini, RC522 RFID reader, LCD, LED, button, resistors, wiring, and power rails) and shows how they are placed on the breadboard and interconnected using horizontal/vertical wires with 90° angles as required.

The diagram also illustrates power (Vcc) and ground (GND) connections, using a consistent color scheme:
- **Red wires = Vcc**
- **Black wires = GND**
- Other signal wires are colored differently for clarity.

**Power Supply:**  
The entire embedded system is powered using a **USB Micro cable** connected to the WeMos D1 Mini.  
This provides both **5V Vcc** and **GND** to the breadboard power rails.


 > Note: The final wiring diagram was created using **Fritzing**.



### 📷 Wiring Diagram  


![Wiring Diagram – Smart Time Registration](../assets/Wiring_diagram_v3.JPG)



---

## Bill of Materials (BOM)

### Introduction
A **Bill of Materials (BOM)** is a detailed list of every physical part used in the embedded prototype.  
It contains:
- The **manufacturer’s part number**
- **Manufacturer**
- A clear **description**
- **Exact quantity** used
- **Price including VAT**
- **Subtotal** for each line
- A **clickable URL** where the part can be purchased

This allows anyone to reproduce the prototype accurately.

---

## Bill of Materials Table

| Part #        | Manufacturer | Description                           | Quantity | Price (incl. VAT) | Subtotal (incl. VAT) | Example URL |
|---------------|--------------|---------------------------------------|----------|--------------------|------------------------|-------------|
| WMD1MINIV4    | Lolin        | WeMos D1 Mini V4 – ESP8266 – CH340    | 1        | €7.00              | €7.00                 | [Link](https://www.tinytronics.nl/shop/en/development-boards/microcontroller-boards/with-wi-fi/wemos-d1-mini-v4-esp8266-ch340) |
| MFRC522       | NXP          | RC522 RFID Reader Module + Antenna    | 1        | €6.00              | €6.00                 | [Link](https://www.tinytronics.nl/en/communication-and-signals/wireless/rfid/rfid-kit-mfrc522-s50-mifare-with-card-and-key-tag) |
| LCD1602-I2C   | Keyestudio      | 16x2 LCD Display with I2C Backpack | 1        | €7.50              | €7.50                 | [Link](https://www.tinytronics.nl/en/displays/lcd/keyestudio-16x2-1602-i2c-lcd-display-white-characters-and-blue-background) |
| LED-5MM-RED   | Teng Jie   | 5mm Red LED Indicator                   | 1        | €0.10              | €0.10                 | [Link](https://www.tinytronics.nl/en/components/leds/leds/teng-jie-red-led-5mm-diffused) |
| RES-220OHM    | Generic        | 220Ω Resistor (¼W, 5%)              | 1        | €0.05              | €0.05                 | [Link](https://www.tinytronics.nl/en/components/resistors/resistors/220%CF%89-resistor(led-series-resistor))|
| BTN-TAC-SW    | Generic      | 4-pin Tactile Button / Pushbutton     | 1        | €0.10              | €0.10                 | [Link](https://www.tinytronics.nl/en/switches/manual-switches/pcb-switches/tactile-pushbutton-switch-momentary-4pin-6*6*6mm) |
| JumperWires-MF| Generic      | Jumper Wires (Male/Female, 10cm)      | 4       | €0.05              | €0.20                 | [Link](https://www.tinytronics.nl/en/cables-and-connectors/cables-and-adapters/prototyping-wires/dupont-compatible-and-jumper/dupont-jumper-wire-male-female-10cm-10-wires) |
| JumperWires-MM| Generic      | Jumper Wires (Male-Male, 10cm)        | 13       | €0.05              | €0.65                 | [Link](https://www.tinytronics.nl/en/cables-and-connectors/cables-and-adapters/prototyping-wires/dupont-compatible-and-jumper/dupont-jumper-wire-male-male-10cm-10-wires) |
| Breadboard-830| Generic      | Large Breadboard 830 Points           | 1        | €3.00              | €3.00                 | [Link](https://www.tinytronics.nl/en/tools-and-mounting/prototyping-supplies/breadboards/breadboard-830-points) |
| USB-MICRO-CABLE | Goobay    | USB Micro Cable – Power Supply         | 1        | €2.75              | €2.75                 | [Link](https://www.tinytronics.nl/en/cables-and-connectors/cables-and-adapters/usb/micro-usb/goobay-72227-micro-usb-cable-1m-2.5a-zwart) |

---

## Total Estimated Cost
**€27.35 (incl. VAT)**

> Note: Prices are based on typical Dutch/EU suppliers and may vary.

---

## Summary
This section documents the wiring diagram and complete Bill of Materials for the **Smart Time Registration** embedded system.  
It ensures:
- Reproducibility of the hardware
- Clear visibility of all connections
- Complete transparency of all component specifications  


---

