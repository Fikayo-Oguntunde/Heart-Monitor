# Heart Monitor PCB RGB LEDs

The are 3 LEDs in cascade on the Heart Monitor PCB

- The Purpose of the RGB_LED files is to be able to send colors to the LEDs on the PCB, different colors trigger different color patterns
- **`Event_color_set`(Function):** This is how different colors are being set. The Coloring system is the 24bit RBG. This doesn’t actually make the LEDs blink it just pushes the color codes to be stored in the LED
- **`led_color_flash`(Function):** makes the LEDs blink after `Event_color_set` has been configured
- **Colors:**
  - Color RED on the 24bit RBG = (255, 0, 0); GREEN = (0,0,225) and BLUE = (0,255,0), however my color I chose to minimize current draws are, RED = (182, 8,8), Green = (12,174,49), BLUE = (12, 89,174) and additionally PURPLE (137,12,174)
- **`Led_off_index`(Function) :** This turns off an LED at the index in the LED cascade
- **`Led_off_all`(Function):** This turns off all the LEDs