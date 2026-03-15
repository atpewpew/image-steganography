#include "src/steganography.h"
#include <iostream>
#include <fstream>
#include <limits>

void print_header() {
    std::cout << "\n============================================\n";
    std::cout << "      IMAGE STEGANOGRAPHY DEMO PROJECT      \n";
    std::cout << "============================================\n";
}

int main(int argc, char* argv[]) {
    if (argc > 1) {
        std::string mode = argv[1];
        try {
            if (mode == "encode-text" && argc == 5) {
                std::string input_image = argv[2];
                std::string text = argv[3];
                std::string output_image = argv[4];
                steg::StegCoding::LSB_encode(input_image, text, output_image);
                std::cout << "Done! Secret text hidden in '" << output_image << "'.\n";
                return 0;
            } else if (mode == "decode-text" && argc == 3) {
                std::string input_image = argv[2];
                std::string hidden_msg = steg::StegCoding::LSB_decode(input_image);
                std::cout << "DECODED MESSAGE: " << hidden_msg << "\n";
                return 0;
            } else if (mode == "encode-image" && argc == 5) {
                std::string input_image = argv[2];
                std::string secret_image_path = argv[3];
                std::string output_image = argv[4];

                std::ifstream src(input_image, std::ios::binary);
                std::ofstream dst(output_image, std::ios::binary);
                dst << src.rdbuf();
                src.close();
                dst.close();

                steg::StegCoding::encode_binary_image(output_image, secret_image_path);
                std::cout << "Done! Secret image hidden in '" << output_image << "'.\n";
                return 0;
            } else if (mode == "decode-image" && argc == 4) {
                std::string input_image = argv[2];
                std::string recovered_path = argv[3];

                std::string final_output = steg::StegCoding::decode_binary_image(input_image, recovered_path);
                std::cout << "Done! Extracted secret saved as '" << final_output << "'.\n";

                if (final_output.find(".pbm") != std::string::npos) {
                    std::string png_view_path = final_output + ".png";
                    steg::StegCoding::convert_image_format(final_output, png_view_path);
                    std::cout << "Visualizing: Converted to '" << png_view_path << "'.\n";
                }
                return 0;
            } else {
                std::cerr << "Invalid arguments for mode: " << mode << "\n";
                return 1;
            }
        } catch (const std::exception& e) {
            std::cerr << "ERROR: " << e.what() << "\n";
            return 1;
        } catch (...) {
            std::cerr << "An unknown error occurred.\n";
            return 1;
        }
    }

    int choice;
    std::string text, input_image, output_image;

    while (true) {
        print_header();
        std::cout << "1. Encode Message (Hide Text in Image)\n";
        std::cout << "2. Decode Message (Read Text from Image)\n";
        std::cout << "3. Encode Image (Hide an Image inside another)\n";
        std::cout << "4. Decode Image (Extract Hidden Image)\n";
        std::cout << "5. Exit\n";
        std::cout << "Enter your choice (1-5): ";
        
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // clear buffer

        if (choice == 5) break;

        try {
            if (choice == 1) {
                // Encode Text
                std::cout << "\n[ENCODE TEXT MODE]\n";
                // ... (rest of text encode logic) ...
                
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

            } else if (choice == 2) {
                // Decode Text
                std::cout << "\n[DECODE TEXT MODE]\n";
                
                std::cout << "Enter the path of the image with hidden message (e.g., secret.png): ";
                std::getline(std::cin, input_image);
                
                std::cout << "\nProcessing... Extracting message...\n";
                
                std::string hidden_msg = steg::StegCoding::LSB_decode(input_image);
                
                std::cout << "------------------------------------------------\n";
                std::cout << "DECODED MESSAGE: " << hidden_msg << "\n";
                std::cout << "------------------------------------------------\n";

            } else if (choice == 3) {
                // Encode Image
                std::cout << "\n[ENCODE IMAGE MODE]\n";
                
                std::cout << "Enter the path of the carrier image (e.g., examples/images/city.png): ";
                std::getline(std::cin, input_image);
                if (input_image.empty()) input_image = "examples/images/city.png"; 

                std::cout << "Enter the path of the secret image to hide (e.g., examples/images/nuclear.pbm): ";
                std::string secret_image_path;
                std::getline(std::cin, secret_image_path);
                if (secret_image_path.empty()) secret_image_path = "examples/images/nuclear.pbm";

                std::cout << "Enter output filename (e.g., encoded_city.png): ";
                std::getline(std::cin, output_image);
                if (output_image.empty()) output_image = "encoded_city.png";

                std::cout << "\nProcessing... Hiding " << secret_image_path << " inside " << input_image << "...\n";
                std::cout << "(Note: This may take a moment. We'll duplicate the carrier first.)\n";

                // The generic functionality of encode_binary_image overwrites 'name' (first arg).
                // So we should copy input_image to output_image first, then encode into output_image.
                
                // Simple file copy command for WSL/Linux compatibility in C++ is tedious, 
                // so we'll just let the library handle it if we can. 
                // But wait, implementaion of encode_binary_image calls LSB_encode(name, message).
                // LSB_encode(name, message) overwrites 'name'.
                // So we must copy input to output first.
                
                std::ifstream src(input_image, std::ios::binary);
                std::ofstream dst(output_image, std::ios::binary);
                dst << src.rdbuf();
                src.close();
                dst.close();

                steg::StegCoding::encode_binary_image(output_image, secret_image_path);
                
                std::cout << "Done! Secret image saved as '" << output_image << "'.\n";

            } else if (choice == 4) {
                // Decode Image
                std::cout << "\n[DECODE IMAGE MODE]\n";
                
                std::cout << "Enter the path of the image with hidden secret (e.g., encoded_city.png): ";
                std::getline(std::cin, input_image);

                std::cout << "Enter base output filename for extracted secret (e.g. 'recovered_secret'): ";
                std::string recovered_path;
                std::getline(std::cin, recovered_path);
                if (recovered_path.empty()) recovered_path = "recovered_secret";

                std::cout << "\nProcessing... Extracting hidden image...\n";
                
                // decode_binary_image now returns the final filename (with extension if found)
                std::string final_output = steg::StegCoding::decode_binary_image(input_image, recovered_path);
                
                std::cout << "Done! Extracted secret saved as '" << final_output << "'.\n";

                // Helper: If it's a PBM, convert to PNG for easy viewing on Windows
                if (final_output.find(".pbm") != std::string::npos) {
                    std::string png_view_path = final_output + ".png";
                    std::cout << "Visualizing: Converting '" << final_output << "' to '" << png_view_path << "'...\n";
                    steg::StegCoding::convert_image_format(final_output, png_view_path);
                    std::cout << "You can now open '" << png_view_path << "' to see the secret image!\n";
                }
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
