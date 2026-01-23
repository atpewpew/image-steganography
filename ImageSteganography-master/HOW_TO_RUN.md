# How to Run ImageSteganography

This project is a C++ library that requires a compiler and the CImg library.

## Prerequisites

1.  **C++ Compiler**: You need `g++` (MinGW on Windows) or a similar compiler installed.
    -   To check, run: `g++ --version`
2.  **CImg Library**: This project depends on `CImg.h`.
    -   **Action Required**: Download `CImg.h` and place it in the `src/` folder.
    -   Download link: [https://raw.githubusercontent.com/GreycLab/CImg/master/CImg.h](https://raw.githubusercontent.com/GreycLab/CImg/master/CImg.h)
    -   Or from: [http://cimg.eu/](http://cimg.eu/) (Download zip, extract CImg.h)

## Steps to Run

1.  **Prepare dependencies**:
    Ensure `src/CImg.h` exists.

2.  **Compile**:
    Open a terminal in the `ImageSteganography-master` directory (where `main.cpp` is located).
    Run the following command:

    ```bash
    g++ -o steg_app main.cpp src/*.cpp -O2 -lgdi32 -luser32 -lshell32
    ```
    *(Note: `-lgdi32` is for Windows/MinGW. On Linux use `-lX11 -lpthread`)*

3.  **Run**:
    ```bash
    ./steg_app
    ```

    This will run the examples defined in `main.cpp` using the image `examples/images/skull2.png`. The output images will be saved in the current directory (e.g., `out_lsb.png`, `out_odd.png`).

## Troubleshooting

-   **"CImg.h not found"**: Make sure you copied the valid header file into `src/`.
-   **"Linker error"**: Ensure you included `-lgdi32` on Windows.
-   **"Image not found"**: The code looks for `examples/images/skull2.png`. Ensure you run the command from the root folder `ImageSteganography-master`.
