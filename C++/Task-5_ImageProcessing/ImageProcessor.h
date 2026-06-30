#ifndef IMAGEPROCESSOR_H
#define IMAGEPROCESSOR_H

#include <opencv2/opencv.hpp>
#include <string>

class ImageProcessor {
private:
    cv::Mat sourceImage;
    cv::Mat workingImage;

    void printImageInfo(const std::string& message) const;

public:
    ImageProcessor();
    bool loadFromFile(const std::string& filepath);
    void showImage(const std::string& title = "Preview") const;
    
    // Filters
    void convertToGray();
    void applyGaussianBlur(int intensity = 11);
    void applySharpening();
    
    // Adjustments
    void adjustLighting(double contrast = 1.0, int brightness = 0);
    
    // Transformations
    void resizeTo(int newWidth, int newHeight);
    void cropRegion(int x, int y, int w, int h);
    
    bool saveToFile(const std::string& filepath) const;
    void resetImage();
    
    bool isLoaded() const;
};

#endif