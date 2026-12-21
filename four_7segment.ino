#include <Arduino.h>
#include <TM1637Display.h>

#define CLK 3
#define DIO 2

TM1637Display display(CLK, DIO);

// 1. Create custom segment patterns for words
    //   -- A --
    //  |       |
    //  F       B
    //  |       |
    //   -- G --
    //  |       |
    //  E       C
    //  |       |
    //   -- D --   (DP)
// THIS IS 
// 0b[DP][G][F][E][D][C][B][A]

/*
0b means "the number that follows is written in Binary" (Base-2).
It is a special signal or prefix that tells the Arduino compiler:
 "Stop reading this number as a regular decimal number, 
 and read it as raw 1s and 0s instead."

Why do we need it?

Computers read binary, but humans usually read decimals.
 If you type 110 in your code, the Arduino thinks you mean one hundred and ten.
But if you type 0b110, the Arduino knows you mean the binary code 
for individual switches: On, On, Off (which is the math value 6).

1. CLK (Clock Line)

The CLK pin handles the timing.
• The Analogy: Think of CLK as a metronome or a steady heartbeat.
• How it works: Digital signals move incredibly fast. To prevent the data from getting scrambled, the Arduino toggles the CLK pin up and down (HIGH and LOW) at a steady pace. Every time the clock pin changes state, it signals to the display chip: "Okay, look at the Data pin right now!"

2. DIO (Data Input/Output)

The DIO pin carries the actual information.
• The Analogy: Think of DIO as a telegraph wire sending Morse code.
• How it works: This single wire carries the actual 1s and 0s that tell the display which LEDs to light up. The Arduino holds the DIO line high (1) or low (0) precisely when the CLK pin pulses. Because it is an Input/Output pin, the display can also use this same wire to tell the Arduino, "Got it, packet received!"
*/
const uint8_t word_HELO[] = {
  0b01110110, // H
  0b01111001, // E
  0b00111000, // L
  0b00111111  // O
};

const uint8_t word_FAIL[] = {
  0b01110001, // F
  0b01110111, // A
  0b00110000, // I
  0b00111000  // L
};

void setup() {
  display.setBrightness(1);
  display.clear();
}

void loop() {
  // --- EXAMPLE 1: Display a custom 4-letter word ---
  display.setSegments(word_HELO);
  delay(2000);
  
  display.setSegments(word_FAIL);
  delay(2000);

  // --- EXAMPLE 2: Control individual digits manually ---
  display.clear();
  
  // Arguments: showNumberDec(number, leadingZeros, length, position)
  // Position ranges from 0 (far left digit) to 3 (far right digit)
  
  display.showNumberDec(1, false, 1, 0); // Put '1' on the 1st digit
  delay(500);
  display.showNumberDec(2, false, 1, 1); // Put '2' on the 2nd digit
  delay(500);
  display.showNumberDec(3, false, 1, 2); // Put '3' on the 3rd digit
  delay(500);
  display.showNumberDec(4, false, 1, 3); // Put '4' on the 4th digit
  delay(2000);
}

/*
display.showNumberDec(number, leading_zeros, length, position);

Let's break down your specific code piece by piece:
• 1 (number): This is the actual math value you want to show on the screen. In this case, you are printing the number one.
• false (leading_zeros): This tells the display whether to fill empty spaces with zeros.
	• If true, it would print 0001.
	• Because it is false, it hides the zeros and just prints 1.
• 1 (length): This defines how many digits of your display this number is allowed to occupy.
 Since your number is just a single digit long (1), you set the length to 1.
• 0 (position): This sets the starting point on your 4-digit screen, 
counting from left to right. Microcontrollers start counting at 0:
	• 0 = Far Left Digit (Digit 1)
	• 1 = Second Digit (Digit 2)
	• 2 = Third Digit (Digit 3)
	• 3 = Far Right Digit (Digit 4)


---------------------------------------------------------------------------------------

1. The #define approach (Macro)

#define CLK 3  // Note: No semicolon at the end!

• How it works: This is a literal "find and replace" tool for the compiler. 
Right before your code compiles, the software scans your entire script, finds the word CLK, and mechanically swaps it with the number 3.
• Memory: It takes up zero memory (RAM) because the word CLK disappears entirely before the Arduino runs.

2.
 The const int approach (Constant Variable)


const int CLK = 3; // Semicolon is required here!

• How it works: This creates a real variable in your code named CLK and 
locks its value to 3 so it can never be changed while the program is running.
• Memory: Modern Arduino compilers are highly optimized. 
Because the compiler sees you never change the value of CLK,
 it treats it just like a #define and optimization removes it from RAM anyway.
• Safety: It is safer because it enforces data types, 
making it easier for the editor to spot mistakes.


Which one should you use?

In modern Arduino programming, const int CLK = 3; 
(or even better, const uint8_t CLK = 3; to save memory) is generally 
preferred over
 #define. It is cleaner, less prone to weird hidden bugs,
 and functions identically after code optimization.

*/