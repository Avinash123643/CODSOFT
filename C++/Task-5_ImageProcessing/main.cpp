// main.cpp
#include "ImageProcessor.h"
#include <iostream>
#include <string>

int main() {
    ImageProcessor processor;
    std::string imagePath;

    std::cout << "=== Image Processing Tool (C++) ===\n";
    std::cout << "Enter image path (e.g., image.jpg or full path): ";
    std::getline(std::cin, imagePath);

    if (!processor.loadImage(imagePath)) {
        return -1;
    }

    int choice;
    while (true) {
        std::cout << "\n--- Menu ---\n";
        std::cout << "1. Display Current Image\n";
        std::cout << "2. Convert to Grayscale\n";
        std::cout << "3. Apply Blur\n";
        std::cout << "4. Apply Sharpen\n";
        std::cout << "5. Adjust Brightness & Contrast\n";
        std::cout << "6. Resize Image\n";
        std::cout << "7. Crop Image\n";
        std::cout << "8. Reset to Original\n";
        std::cout << "9. Save Image\n";
        std::cout << "0. Exit\n";
        std::cout << "Enter your choice: ";
        std::cin >> choice;

        if (choice == 0) break;

        switch (choice) {
            case 1:
                processor.displayImage("Current Image");
                break;

            case 2:
                processor.toGrayscale();
                break;

            case 3: {
                int ksize;
                std::cout << "Enter kernel size (odd number, e.g. 15): ";
                std::cin >> ksize;
                processor.applyBlur(ksize);
                break;
            }

            case 4:
                processor.applySharpen();
                break;

            case 5: {
                double alpha;
                int beta;
                std::cout << "Enter alpha (contrast, e.g. 1.2): ";
                std::cin >> alpha;
                std::cout << "Enter beta (brightness, e.g. 30): ";
                std::cin >> beta;
                processor.adjustBrightnessContrast(alpha, beta);
                break;
            }

            case 6: {
                int w, h;
                std::cout << "Enter new width: "; std::cin >> w;
                std::cout << "Enter new height: "; std::cin >> h;
                processor.resizeImage(w, h);
                break;
            }

            case 7: {
                int x, y, w, h;
                std::cout << "Enter x y width height: ";
                std::cin >> x >> y >> w >> h;
                processor.cropImage(x, y, w, h);
                break;
            }

            case 8:
                processor.resetToOriginal();
                break;

            case 9: {
                std::string savePath;
                std::cout << "Enter save path (e.g., output.jpg): ";
                std::cin >> savePath;
                processor.saveImage(savePath);
                break;
            }

            default:
                std::cout << "Invalid choice! Please try again.\n";
        }

        // Show result after each operation (except display and save)
        if (choice != 1 && choice != 9) {
            processor.displayImage("Processed Image");
        }
    }

    std::cout << "\nThank you for using the Image Processing Tool!\n";
    return 0;
}