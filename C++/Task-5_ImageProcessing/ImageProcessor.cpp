#include "processor.h"
#include <iostream>

ImageProcessor::ImageProcessor() {}

bool ImageProcessor::loadFromFile(const std::string& filepath) {
    sourceImage = cv::imread(filepath);
    if (sourceImage.empty()) {
        std::cout << "Failed to load image: " << filepath << std::endl;
        return false;
    }
    workingImage = sourceImage.clone();
    printImageInfo("Image loaded successfully");
    return true;
}

void ImageProcessor::printImageInfo(const std::string& message) const {
    if (!workingImage.empty()) {
        std::cout << message << " | Size: " << workingImage.cols 
                  << "x" << workingImage.rows << std::endl;
    }
}

void ImageProcessor::showImage(const std::string& title) const {
    if (!workingImage.empty()) {
        cv::imshow(title, workingImage);
        cv::waitKey(0);
        cv::destroyAllWindows();
    }
}

void ImageProcessor::convertToGray() {
    if (!workingImage.empty()) {
        cv::cvtColor(workingImage, workingImage, cv::COLOR_BGR2GRAY);
        std::cout << "Converted to Grayscale.\n";
    }
}

void ImageProcessor::applyGaussianBlur(int intensity) {
    if (intensity % 2 == 0) intensity++;
    if (!workingImage.empty()) {
        cv::GaussianBlur(workingImage, workingImage, cv::Size(intensity, intensity), 0);
        std::cout << "Applied Gaussian Blur (Intensity: " << intensity << ")\n";
    }
}

void ImageProcessor::applySharpening() {
    if (!workingImage.empty()) {
        cv::Mat kernel = (cv::Mat_<float>(3,3) << 0,-1,0, -1,5,-1, 0,-1,0);
        cv::filter2D(workingImage, workingImage, -1, kernel);
        std::cout << "Applied Sharpening Filter.\n";
    }
}

void ImageProcessor::adjustLighting(double contrast, int brightness) {
    if (!workingImage.empty()) {
        workingImage.convertTo(workingImage, -1, contrast, brightness);
        std::cout << "Adjusted Lighting (Contrast: " << contrast 
                  << ", Brightness: " << brightness << ")\n";
    }
}

void ImageProcessor::resizeTo(int newWidth, int newHeight) {
    if (!workingImage.empty()) {
        cv::resize(workingImage, workingImage, cv::Size(newWidth, newHeight));
        std::cout << "Image resized to " << newWidth << "x" << newHeight << "\n";
    }
}

void ImageProcessor::cropRegion(int x, int y, int w, int h) {
    if (!workingImage.empty()) {
        if (x + w <= workingImage.cols && y + h <= workingImage.rows) {
            workingImage = workingImage(cv::Rect(x, y, w, h));
            std::cout << "Image cropped successfully.\n";
        } else {
            std::cout << "Crop dimensions out of bounds!\n";
        }
    }
}

bool ImageProcessor::saveToFile(const std::string& filepath) const {
    if (!workingImage.empty()) {
        bool success = cv::imwrite(filepath, workingImage);
        std::cout << (success ? "Image saved successfully!" : "Failed to save image!") << std::endl;
        return success;
    }
    return false;
}

void ImageProcessor::resetImage() {
    if (!sourceImage.empty()) {
        workingImage = sourceImage.clone();
        std::cout << "Image reset to original.\n";
    }
}

bool ImageProcessor::isLoaded() const {
    return !workingImage.empty();
}