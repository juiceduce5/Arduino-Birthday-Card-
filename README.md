# Arduino-Birthday-Card-
A custom Arduino-based electronic birthday card built using a 16×2 LCD, MAX7219 LED matrix, passive buzzer, LED, and push button. When powered on, the system displays an intro message, animates a falling heart on an LED matrix, and waits for a button press. Pressing the button plays the full Happy Birthday melody.
# Arduino Birthday Card (LCD + MAX7219 + Buzzer)

A handmade “electronic birthday card” built on a breadboard using an Arduino, a 16x2 LCD (parallel), a MAX7219 8x8 LED matrix, a passive buzzer, a button, and a flashing LED.

### What it does (exact behavior)
1. When powered on:
   - The LCD shows:  
     **“Press button if / getting older!”**
   - The MAX7219 continuously shows a **falling heart** animation.
2. When the button is pressed:
   - The LCD switches to:  
     **“Happy Birthday / you old hag!”**
   - The buzzer plays the full **Happy Birthday** song.
   - The LED flashes **in sync with the notes**.
   - The heart animation continues while the song plays.
3. After the song ends:
   - The LCD turns off (text display shuts off).

> Note: This project includes logic to prevent “false starts” at boot (button arming / debounce), because on breadboards it’s easy to accidentally short the button line.

---

## Parts Used
- Arduino Uno or Nano
- LCD1602 16x2 **parallel** (pins labeled: VSS, VDD, V0, RS, RW, E, D0–D7, A, K)
- MAX7219 8x8 LED matrix module
- Passive buzzer
- 1 LED + 220Ω resistor
- 1 pushbutton
- 1 potentiometer (10k) for LCD contrast
- Breadboard + jumper wires

---

## Wiring

### LCD 16x2 (Parallel / 4-bit mode)
**LCD → Arduino**

| LCD Pin | Label | Connect to |
|---:|---|---|
| 1 | VSS | GND |
| 2 | VDD | 5V |
| 3 | V0 | Potentiometer middle pin (contrast) |
| 4 | RS | D12 |
| 5 | RW | GND |
| 6 | E | D11 |
| 11 | D4 | D5 |
| 12 | D5 | D4 |
| 13 | D6 | D3 |
| 14 | D7 | D2 |
| 15 | A | 5V *(use a resistor if your module doesn’t have one built-in)* |
| 16 | K | GND |

**Potentiometer (10k) for contrast**
- Pot left pin → GND  
- Pot middle pin → LCD V0 (pin 3)  
- Pot right pin → 5V  

> Tip: If the LCD is “super dark” or blank, turn the potentiometer slowly while powered.  
> Also make sure RW (pin 5) is tied to GND.

---

### MAX7219 8x8 Matrix → Arduino
This project uses these pins (matches the code):

| MAX7219 | Connect to |
|---|---|
| VCC | 5V |
| GND | GND |
| DIN | D6 |
| CLK | D13 |
| CS / LOAD | D10 |

> Important: DIN is on D6 here to avoid conflicts with the LCD pins.

**Matrix orientation note**
My matrix is physically mounted **rotated 90°**, so the code compensates so the heart appears to fall “down” for the viewer.

---

### Button (INPUT_PULLUP)
- One leg → **D7**
- Other leg → **GND**

No resistor needed because the code uses `INPUT_PULLUP`.

> Do NOT wire 5V to the button in this setup.  
> If you do, it can short 5V to GND depending on how the button is placed.

---

### Buzzer
- Buzzer + → D8  
- Buzzer – → GND  

---

### Flash LED
- D9 → 220Ω resistor → LED (long leg/anode)  
- LED short leg/cathode → GND  

---

## Libraries
- `LiquidCrystal` (built into Arduino IDE)
- `LedControl` (install from Library Manager)

**Install LedControl**
Arduino IDE → Sketch → Include Library → Manage Libraries → search **“LedControl”** → Install.

---

## How to Run
1. Wire everything exactly as shown above.
2. Install the LedControl library.
3. Open the `.ino` file in Arduino IDE.
4. Select your board and COM port.
5. Upload.
6. Power the Arduino and press the button to start the song.

---

## Troubleshooting
### LCD shows blocks or nothing
- Make sure **RW is GND**
- Verify LCD pins are not flipped (pin 1 is VSS)
- Turn the **contrast potentiometer** while powered
- Confirm 5V and GND rails on the breadboard are correct

### Arduino turns off when connecting 5V rail
- You likely have a short between 5V and GND (often caused by the button wired incorrectly)
- Disconnect everything and reconnect components one at a time to find the short

### Song starts immediately without pressing the button
- Button line is being held LOW (short to GND) or button is placed wrong on breadboard
- Ensure button is wired only between **D7 and GND** and placed correctly across the breadboard gap

---

## Demo / Photos
See images in the `/images` folder.

---

## Future Improvements
- Turn LCD backlight off using a transistor (so the backlight actually goes dark, not just the characters)
- Add a replay/reset mode (hold button to replay)
- Add more matrix animations
- Build an enclosure so it looks like a real “gift card”
