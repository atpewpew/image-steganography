# Image Steganography

A simple and robust application to hide secret messages and images inside other images without visibly altering them (using the Least Significant Bit algorithm). 

It features a fast C++ core wrapped in a modern Python GUI, making it incredibly easy to use, test, and demonstrate.

## Features

- **Encode Text**: Hide a secret text message inside an image.
- **Decode Text**: Extract a hidden text message from an image.
- **Encode Image**: Hide a secret image inside another larger "carrier" image.
- **Decode Image**: Extract a hidden image from a carrier image.

## How to Run

### Windows (Easiest)
Simply double-click `launch.bat`. 
*Note: This will automatically compile the C++ backend if it hasn't been built yet, and then launch the graphical user interface. Requires `g++` (via MinGW/MSYS2) and Python installed.*

### Linux / macOS / Terminal
You can run the interactive demo script from the terminal to launch the GUI or build the app:

```bash
# Launch GUI (compiles automatically if needed)
./demo.sh gui

# Build the C++ CLI app manually
./demo.sh build

# Run the interactive terminal CLI
./demo.sh run
```

## How It Works
The project uses the **Least Significant Bit (LSB)** algorithm. It manipulates the lowest bit of the RGB color values of the carrier image's pixels. Since changing the lowest bit only alters the color value by a unit of 1, the difference is practically invisible to the human eye, allowing data to be hidden seamlessly.

## GUI App
The Python UI (`gui.py`) interacts directly with the compiled C++ application (`steg_app`). It supports various standard image formats (PNG, BMP, JPG) and automatically opens the extracted/encoded files to improve your workflow!