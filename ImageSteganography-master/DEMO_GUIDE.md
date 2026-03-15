# Image Steganography Demo Guide

This guide explains how to demonstrate the project for your college assignment.

## 1. What is this project?

This is a C++ application that implements **Image Steganography**.
**Steganography** is the art of hiding secret data (like text) inside an ordinary file (like an image) so that the file looks normal to anyone who sees it.

Unlike encryption, where the message is scrambled but visible, steganography hides the *existence* of the message.

## 2. Technical Explanation (How it works)

The project uses the **Least Significant Bit (LSB)** algorithm.

*   **Digital Images**: An image is made of pixels. Each pixel has colors (Red, Green, Blue).
*   **Bytes & Bits**: Each color value is a number from 0-255 (1 byte = 8 bits).
    *   Example Blue value: `200` -> Binary: `11001000`
*   **The Trick**: The last bit (the 8th bit) is the **Least Significant Bit**. Changing it from `0` to `1` (or vice versa) changes the color value by only 1 (e.g., `200` vs `201`).
    *   **Human Eye**: The human eye cannot detect this tiny difference.
*   **Encoding**: We take the secret text, convert it to binary (0s and 1s), and replace the LSBs of the image pixels with our secret bits.
*   **Decoding**: We read the LSBs of the pixels to reconstruct the binary data and convert it back to text.

## 3. How to Demonstrate

### Prerequisites
Ensure `steg_app` is compiled. (If not, run the compilation command below).

### Step-by-Step Demo Script

1.  **Open the Terminal** (Bash/WSL).
2.  **Run the App**:
    ```bash
    wsl ./steg_app
    ```
3.  **Show the Clean Image**:
    *   Open `examples/images/skull2.png` (or any other image you want to use) and show it to the professor. "This is our original image."

4.  **Perform Encoding**:
    *   Select **Option 1 (Encode)** in the app.
    *   **Image**: Enter `examples/images/skull2.png`.
    *   **Message**: Enter a secret message (e.g., "This project deserves an A+").
    *   **Output**: Enter `secret.png`.
    *   *Explain*: "The program is now modifying the pixel bits to store our text."

5.  **Show the Result**:
    *   Open `secret.png` (created in the current folder).
    *   Show it side-by-side with the original.
    *   *Point*: "As you can see, they look exactly the same. The secret is well hidden."

6.  **Perform Decoding**:
    *   Select **Option 2 (Decode)** in the app.
    *   **Image**: Enter `secret.png`.
    *   *Result*: The program will print: `DECODED MESSAGE: This project deserves an A+`.
    *   *Conclusion*: "We successfully extracted the hidden message from the image."

## Compilation (If needed)

If the executable is missing, run this in your terminal:

```bash
wsl g++ -o steg_app main.cpp src/*.cpp -O2 -Dcimg_display=0 -Dcimg_use_png -lpthread -lpng -lz
```

## Faster Path-Free Demo Commands (Recommended)

If you are in the outer folder (`.../Downloads/ImageSteganography-master`) and want to avoid typing long paths each time:

1. Make the helper script executable once:

```bash
wsl chmod +x demo.sh
```

Important: use `./demo.sh` (with `./`).
`wsl demo.sh ...` will fail because Linux does not run current-folder scripts by name unless they are in `PATH`.

2. Build only:

```bash
wsl ./demo.sh build
```

3. Build + run app directly:

```bash
wsl ./demo.sh run
```

4. Clean executable:

```bash
wsl ./demo.sh clean
```

This script automatically enters the correct inner project directory for you.
