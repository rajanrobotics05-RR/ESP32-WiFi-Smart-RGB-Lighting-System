ESP32 Wi-Fi Smart RGB Lighting System

Rajan Robotics – Vision to Reality

Project Overview

This project demonstrates a Wi-Fi-controlled RGB lighting system using an ESP32 DevKit V1 and a WS2812B individually addressable RGB LED strip.

The ESP32 creates its own Wi-Fi access point and hosts a smartphone-friendly web dashboard. Users can select colours, adjust brightness, switch the LEDs ON or OFF, and activate lighting effects.

Each WS2812B LED can display a different colour, making it possible to create colourful animations and patterns.

Features

- Wi-Fi-based RGB LED control
- Smartphone web dashboard
- RGB colour picker
- Adjustable brightness
- LED ON/OFF control
- Solid colour mode
- Rainbow animation
- Colour-cycle effect
- Blinking effect
- Individually addressable LEDs
- No internet connection required

Hardware Requirements

Component| Quantity
ESP32 DevKit V1| 1
WS2812B RGB LED strip| 1
Regulated 5V power supply| 1
330Ω resistor| 1
1000µF electrolytic capacitor| 1
3.3V-to-5V logic-level shifter| 1 recommended
Jumper wires| As required

Start with 8–16 LEDs for testing.

Circuit Connections

WS2812B| Connection
DIN| ESP32 GPIO18 through 330Ω resistor and recommended level shifter
5V| External regulated 5V supply
GND| Common GND

Connect ESP32 GND to the external LED supply GND.

Connect a 1000µF capacitor across the LED strip's 5V and GND input terminals. Observe capacitor polarity.

Power Requirements

WS2812B LEDs require a stable 5V supply. Do not power a long LED strip from the ESP32 board's 5V pin.

For a conservative full-white estimate, allow up to approximately 60mA per LED, depending on the LED model and brightness. Size the supply for the number of LEDs and the intended maximum brightness.

Software Requirements

- Arduino IDE
- ESP32 board package
- Adafruit NeoPixel library

Install Adafruit NeoPixel using Arduino IDE Library Manager.

Wi-Fi Configuration

The ESP32 creates its own access point.

Parameter| Value
SSID| Rajan_Robotics
Password| RR123456
Dashboard| http://192.168.4.1

How to Use

1. Connect the WS2812B strip to the ESP32 and external 5V supply.
2. Ensure the ESP32 and LED supply share a common ground.
3. Install the Adafruit NeoPixel library.
4. Upload the Arduino sketch.
5. Connect your smartphone to Rajan_Robotics.
6. Enter password RR123456.
7. Open http://192.168.4.1 in your browser.
8. Select a colour using the colour picker.
9. Adjust brightness.
10. Select an effect or switch the LEDs OFF.

Working Principle

1. ESP32 starts a Wi-Fi access point.
2. A web server hosts the RGB control dashboard.
3. The user selects a colour, brightness or lighting effect.
4. The browser sends the selected setting to ESP32.
5. ESP32 generates the WS2812B data signal on GPIO18.
6. The LED strip displays the requested colour or animation.

Lighting Modes

Mode| Description
Solid| Displays the selected colour
Rainbow| Displays a moving rainbow pattern
Colour Cycle| Changes the entire strip through different colours
Blinking| Alternates between the selected colour and OFF
OFF| Turns all LEDs off

Applications

- Smart room lighting prototypes
- Decorative lighting
- Interactive displays
- Robotics demonstrations
- Classroom electronics projects
- Ambient lighting systems

Learning Outcomes

- WS2812B addressable LED interfacing
- RGB colour representation
- Digital LED communication
- Brightness control
- ESP32 Wi-Fi Access Point configuration
- Web server programming
- HTML and JavaScript interaction
- LED animation programming

Troubleshooting

LEDs do not glow

- Check the 5V supply and common ground.
- Confirm the data wire is connected to GPIO18.
- Check the direction of the LED strip's data input.
- Confirm the configured LED count.

Wrong colours

- Confirm the strip's colour order. Some strips may use a different order than GRB.
- Check the selected colour in the dashboard.

Flickering

- Use a stable 5V supply.
- Keep the data wire reasonably short.
- Add the recommended capacitor and series resistor.
- Use a suitable logic-level shifter.

ESP32 resets

- The LED supply may be overloaded.
- Use a separate regulated 5V supply with adequate current capacity.
- Connect all grounds together.

Safety Notes

- Never connect the LED strip's 5V supply directly to an ESP32 GPIO.
- Do not draw LED power from the ESP32 3.3V pin.
- Observe capacitor polarity.
- Avoid short circuits.
- Start with low brightness and a short LED strip.

Project Information

Project Number: 22
Project Name: ESP32 Wi-Fi Smart RGB Lighting System
Controller: ESP32 DevKit V1
LED Strip: WS2812B Addressable RGB
Data Pin: GPIO18
Wi-Fi Dashboard: 192.168.4.1
Organisation: Rajan Robotics
Tagline: Vision to Reality
Registration: UDYAM-TN-27-0023934

License

This project is provided for educational and demonstration purposes. You may adapt it for learning and non-commercial projects with appropriate attribution.

---
![ESP32 Wi-Fi Smart RGB Lighting System - Rajan Robotics](ESP32_WiFi_Smart_RGB_Lighting_System.png)
---

Rajan Robotics – Vision to Reality
