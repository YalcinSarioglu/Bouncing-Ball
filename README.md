# Bouncing Ball Simulator

A lightweight physics simulator built in C using the Raylib graphics library. 
This project was built to learn and demonstrate core embedded engineering and low-level software principles.

## Features
- **Super Loop Architecture:** Uses an infinite main loop for constant input checking, physics state updates, and rendering (running at 60 FPS).
- **Custom Physics:** Basic gravity calculations and wall collision detection with kinetic energy loss (bounciness).
- **Interactive UI:** Click anywhere on the screen to instantly drop the ball from your cursor's position.
- **State Reset:** A clickable "RESTART" button that returns the ball to the last saved drop location without needing to restart the executable.

## How to Build

This project uses CMake and requires a C compiler and the `ninja` build system. Because it is configured to use your system's native Raylib installation (or fetch it if configured differently), you can build it easily:

```bash
cmake -S . -B build -G Ninja
cmake --build build
```

## How to Run

After successfully compiling, you can run the executable from the project root:

```bash
./build/simulator
```
