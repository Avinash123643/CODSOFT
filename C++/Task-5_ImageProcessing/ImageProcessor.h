// ImageProcessor.h
#ifndef IMAGEPROCESSOR_H
#define IMAGEPROCESSOR_H

#include <opencv2/opencv.hpp>
#include <string>

class ImageProcessor {
private:
    cv::Mat originalImage;
    cv::Mat currentImage;

public:
    // Constructor
    ImageProcessor();

    // Load image
    bool loadImage(const std::string& path);

    // Basic operations
    void displayImage(const std::string& windowName = "Image") const;
    void resetToOriginal();

    // Filters
    void toGrayscale();
    void applyBlur(int kernelSize = 15);
    void applySharpen();

    // Color & Lighting adjustments
    void adjustBrightnessContrast(double alpha = 1.0, int beta = 0);

    // Geometric transformations
    void resizeImage(int width, int height);
    void cropImage(int x, int y, int width, int height);

    // Save image
    bool saveImage(const std::string& path) const;

    // Get current image info
    cv::Mat getCurrentImage() const;
    bool isImageLoaded() const;
};

#endif