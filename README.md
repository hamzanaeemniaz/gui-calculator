# Simple GUI Calculator (Raylib)

**Name:** Hamza Naeem
**Roll Number:** 250201080
**Section:** CS07 A

A simple calculator with a GUI, made in C++ using raylib.

## Features
- Mouse and keyboard input
- +, -, *, / with correct order
- Decimals, DEL, and C buttons

## Build and Run (Ubuntu / WSL)

Install raylib first, then run:

```bash
g++ calculator.cpp -o calculator -std=c++17 -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./calculator
```