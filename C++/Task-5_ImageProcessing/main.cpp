#include "ImageProcessor.h"
#include <iostream>

int main() {
    ImageProcessor processor;
    std::string path;

    std::cout << "=== Advanced Image Processing Tool ===\n";
    std::cout << "Enter image path: ";
    std::getline(std::cin, path);

    if (!processor.loadFromFile(path)) {
        return -1;
    }

    int choice;
    while (true) {
        std::cout << "\n--- Menu ---\n";
        std::cout << "1. Show Image\n2. Grayscale\n3. Blur\n4. Sharpen\n";
        std::cout << "5. Adjust Lighting\n6. Resize\n7. Crop\n8. Reset\n9. Save\n0. Exit\n";
        std::cout << "Enter choice: ";
        std::cin >> choice;

        if (choice == 0) break;

        switch(choice) {
            case 1: processor.showImage(); break;
            case 2: processor.convertToGray(); break;
            case 3: {
                int k; std::cout << "Blur intensity (odd number): "; std::cin >> k;
                processor.applyGaussianBlur(k);
                break;
            }
            case 4: processor.applySharpening(); break;
            case 5: {
                double c; int b;
                std::cout << "Contrast (e.g. 1.3): "; std::cin >> c;
                std::cout << "Brightness (e.g. 30): "; std::cin >> b;
                processor.adjustLighting(c, b);
                break;
            }
            case 6: {
                int w, h;
                std::cout << "New Width: "; std::cin >> w;
                std::cout << "New Height: "; std::cin >> h;
                processor.resizeTo(w, h);
                break;
            }
            case 7: {
                int x,y,w,h;
                std::cout << "x y width height: ";
                std::cin >> x >> y >> w >> h;
                processor.cropRegion(x, y, w, h);
                break;
            }
            case 8: processor.resetImage(); break;
            case 9: {
                std::string savePath;
                std::cout << "Save as: ";
                std::cin >> savePath;
                processor.saveToFile(savePath);
                break;
            }
            default: std::cout << "Invalid choice!\n";
        }
        
        if (choice != 1 && choice != 9) {
            processor.showImage("After Operation");
        }
    }
    
    std::cout << "Thank you for using the tool!\n";
    return 0;
}