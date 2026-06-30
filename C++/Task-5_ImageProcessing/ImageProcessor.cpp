// ImageProcessor.cpp
#include "ImageProcessor.h"
#include <iostream>

ImageProcessor::ImageProcessor() {}

bool ImageProcessor::loadImage(const std::string& path) {
    originalImage = cv::imread(path);
    if (originalImage.empty()) {
        std::cout << "Error: Could not load image from " << path << std::endl;
        return false;
    }
    currentImage = originalImage.clone();
    std::cout << "Image loaded successfully! Size: " 
              << originalImage.cols << "x" << originalImage.rows << std::endl;
    return true;
}

void ImageProcessor::displayImage(const std::string& windowName) const {
    if (!currentImage.empty()) {
        cv::imshow(windowName, currentImage);
        cv::waitKey(0);
        cv::destroyAllWindows();
    }
}

void ImageProcessor::resetToOriginal() {
    if (!originalImage.empty()) {
        currentImage = originalImage.clone();
        std::cout << "Reset to original image.\n";
    }
}

void ImageProcessor::toGrayscale() {
    if (!currentImage.empty()) {
        cv::cvtColor(currentImage, currentImage, cv::COLOR_BGR2GRAY);
        std::cout << "Converted to Grayscale.\n";
    }
}

void ImageProcessor::applyBlur(int kernelSize) {
    if (!currentImage.empty()) {
        if (kernelSize % 2 == 0) kernelSize++; // Ensure odd kernel size
        cv::GaussianBlur(currentImage, currentImage, cv::Size(kernelSize, kernelSize), 0);
        std::cout << "Applied Gaussian Blur (Kernel: " << kernelSize << "x" << kernelSize << ").\n";
    }
}

void ImageProcessor::applySharpen() {
    if (!currentImage.empty()) {
        cv::Mat kernel = (cv::Mat_<float>(3, 3) << 
            0, -1,  0,
           -1,  5, -1,
            0, -1,  0);
        cv::filter2D(currentImage, currentImage, -1, kernel);
        std::cout << "Applied Sharpen filter.\n";
    }
}

void ImageProcessor::adjustBrightnessContrast(double alpha, int beta) {
    if (!currentImage.empty()) {
        currentImage.convertTo(currentImage, -1, alpha, beta);
        std::cout << "Adjusted Brightness/Contrast (alpha=" << alpha << ", beta=" << beta << ").\n";
    }
}

void ImageProcessor::resizeImage(int width, int height) {
    if (!currentImage.empty()) {
        cv::resize(currentImage, currentImage, cv::Size(width, height));
        std::cout << "Image resized to " << width << "x" << height << ".\n";
    }
}

void ImageProcessor::cropImage(int x, int y, int width, int height) {
    if (!currentImage.empty()) {
        if (x + width <= currentImage.cols && y + height <= currentImage.rows) {
            currentImage = currentImage(cv::Rect(x, y, width, height));
            std::cout << "Image cropped successfully.\n";
        } else {
            std::cout << "Error: Crop dimensions out of bounds!\n";
        }
    }
}

bool ImageProcessor::saveImage(const std::string& path) const {
    if (!currentImage.empty()) {
        bool success = cv::imwrite(path, currentImage);
        if (success) {
            std::cout << "Image saved successfully as: " << path << std::endl;
        } else {
            std::cout << "Error: Failed to save image!\n";
        }
        return success;
    }
    return false;
}

cv::Mat ImageProcessor::getCurrentImage() const {
    return currentImage;
}

bool ImageProcessor::isImageLoaded() const {
    return !currentImage.empty();
}