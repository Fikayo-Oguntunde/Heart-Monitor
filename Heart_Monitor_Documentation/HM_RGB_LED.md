# Heart Monitor RGB LED Driver

There are 3 LEDs in cascade on the Heart Monitor PCB.

- **Purpose:** Send colors to the LEDs on the PCB; different colors trigger different color patterns.
- **`Event_color_set` (Function):** Sets the color using a 24-bit RBG format. Pushes the color values to be stored in the LED buffer rather than making the LEDs blink immediately.
- **`led_color_flash` (Function):** Blinks the LEDs after `Event_color_set` has been configured.
- **Color Palette (24-bit RBG):**
  - Full-scale reference: RED = `(255, 0, 0)`, GREEN = `(0, 0, 255)`, BLUE = `(0, 255, 0)`
  - Low-current palette: RED = `(182, 8, 8)`, GREEN = `(12, 174, 49)`, BLUE = `(12, 89, 174)`, PURPLE = `(137, 12, 174)`
- **`Led_off_index` (Function):** Turns off the LED at a specific index in the 3-LED cascade (`0`, `1`, or `2`).
- **`Led_off_all` (Function):** Turns off all LEDs in the cascade.