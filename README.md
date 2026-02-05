# Rocket Trajectory Simulator in C

## Description
A console-based rocket launch simulator written in C that models vertical motion
under gravity. The program allows users to input launch parameters, simulate the
rocket's trajectory, visualize the motion using an ASCII graph, and save trajectory
data to a file.

## Features
- Menu-driven user interface
- Input validation for all parameters
- Physics-based trajectory calculation
- ASCII visualization of rocket motion
- File-based data persistence
- Exportable trajectory graph and statistics

## Physics Model
The rocket's vertical motion is calculated using the equation:

height(t) = - (g / 2) * t² + v₀ * t + h₀

Where:
- g  : gravitational acceleration
- v₀ : initial velocity
- h₀ : initial height

## Technologies
- C
- GCC
- Standard C libraries (`stdio.h`, `stdlib.h`, `math.h`)

## How to Compile and Run
```bash
gcc rocket_simulator.c -o rocket_simulator -lm
./rocket_simulator
