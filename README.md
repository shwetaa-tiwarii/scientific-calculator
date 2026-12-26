# scientific-calculator
A multi-mode scientific calculator built using Arduino Mega 2560, 4x4 keypad, SSD1306 OLED display and buzzer, simulated in Wokwi.

The calculator supports basic arithmetic, trigonometric calculations and advanced mathematical operations through an interactive keypad-based interface.

# Project Overview

This project demonstrates the integration of embedded systems, keypad interfacing, OLED display communication and mathematical computation using Arduino.

The calculator has three operating modes:

- Basic Mode: Performs addition, subtraction, multiplication and division.
- Trigonometry Mode: Calculates sine, cosine, tangent and square root.
- Advanced Mode: Performs square, logarithm (log₁₀), natural logarithm (ln) and power calculations.

Features

- Three selectable calculator modes.
- Single-tap and double-tap functionality using the C key.
- Single tap C: Clears the current calculation.
- Double tap C: Switches between calculator modes.
- Real-time keypad input.
- OLED-based output display.
- Buzzer feedback for key presses.
- Error handling for invalid mathematical operations.
- Degree-based trigonometric calculations.

# Components Used

Component                         Quantity
Arduino Mega 2560                    1
4×4 Matrix Keypad                    1
SSD1306 OLED Display (128×64)        1
Piezo Buzzer                         1

# Keypad Functions

## Basic Mode

Key     Function
A  :   Addition (+)
B  :   Subtraction (-)
*  :   Multiplication              
D  :   Division (÷)
#  :   Calculate
C  :   Clear / Change Mode

## Trigonometry Mode

Key     Function
A  :     sin(x)
B  :     cos(x)
D  :     tan(x)
*  :     Square Root
#  :     Calculate

## Advanced Mode

Key      Function
A  :     Square (x²)
B  :     Logarithm (log₁₀)
D  :     Natural Logarithm (ln)
*  :     Power (xʸ)
#  :     Calculate

Mode Switching: Press C twice quickly to switch modes. A single press of C clears the current calculation after the double-tap detection interval.

# Working Principle

The Arduino Mega 2560 acts as the main processing unit. It receives input from the 4×4 keypad, processes the selected mathematical operation and displays the result on the OLED screen.

The buzzer provides audio feedback during keypad interaction. The C key uses double-tap detection to distinguish between clearing the current calculation and switching operating modes.

# Simulation

The complete circuit is simulated using Wokwi.

Wokwi Project: https://wokwi.com/projects/484397513638283265

# Learning Outcomes

Through this project, I explored:

- Matrix keypad interfacing.
- I2C communication with OLED displays.
- Arduino-based embedded programming.
- Mathematical function implementation.
- User input handling and mode switching.
- Basic error handling and interface design.

# Future Improvements

- Decimal number support.
- Negative number input.
- Backspace functionality.
- Calculation history.
- Memory functions.
- Improved OLED user interface.

# Author

Electronics and Communication Engineering Student

Interested in Embedded Systems, Electronics and Robotics.

Built and simulated as a hands-on electronics and embedded systems learning project.
