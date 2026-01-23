#include "src/steganography.h"
#include <iostream>
#include <limits>

void print_header() {
    std::cout << "\n============================================\n";
    std::cout << "      IMAGE STEGANOGRAPHY DEMO PROJECT      \n";
    std::cout << "============================================\n";
}

int main() {
    int choice;
    std::string text, input_image, output_image;

    while (true) {
        print_header();
        std::cout << "1. Encode Message (Hide Text in Image)\n";
        std::cout << "2. Decode Message (Read Text from Image)\n";
        std::cout << "3. Exit\n";
        std::cout << "Enter your choice (1-3): ";
        
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // clear buffer

        if (choice == 3) break;

        try {
            if (choice == 1) {
                // Encode
                std::cout << "\n[ENCODE MODE]\n";
                
                std::cout << "Enter the path of the source image (e.g., examples/images/skull2.png): ";
                std::getline(std::cin, input_image);
                if (input_image.empty()) input_image = "examples/images/skull2.png"; // Default

                std::cout << "Enter the secret message to hide: ";
                std::getline(std::cin, text);

                std::cout << "Enter output filename (e.g., secret.png): ";
                std::getline(std::cin, output_image);
                if (output_image.empty()) output_image = "secret.png"; // Default

                std::cout << "\nProcessing... Hiding message in " << input_image << "...\n";
                
                // Using Standard LSB Method
                steg::StegCoding::LSB_encode(input_image, text, output_image);
                
                std::cout << "Done! Secret image saved as '" << output_image << "'.\n";
                std::cout << "You can open it - it looks identical to the original!\n";

            } else if (choice == 2) {
                // Decode
                std::cout << "\n[DECODE MODE]\n";
                
                std::cout << "Enter the path of the image with hidden message (e.g., secret.png): ";
                std::getline(std::cin, input_image);
                
                std::cout << "\nProcessing... Extracting message...\n";
                
                std::string hidden_msg = steg::StegCoding::LSB_decode(input_image);
                
                std::cout << "------------------------------------------------\n";
                std::cout << "DECODED MESSAGE: " << hidden_msg << "\n";
                std::cout << "------------------------------------------------\n";
            }
        } catch (const std::exception& e) {
            std::cout << "\nERROR: " << e.what() << "\n";
            std::cout << "Tip: Ensure the input image path is correct/exists.\n";
        } catch (...) {
             std::cout << "\nAn unknown error occurred. (Did you check image paths?)\n";
        }
    }

    return 0;
}
