#include <iostream>
#include <opencv2/opencv.hpp>

int main(int argc, char** argv) {
    if (argc < 2 || argc > 3) {
        std::cerr << "Usage: " << argv[0] << " <image_path> [filter_size]" << std::endl;
        std::cerr << "  filter_size must be an odd integer >= 3 (default 5)" << std::endl;
        return -1;
    }

    // Load the image
    cv::Mat image = cv::imread(argv[1], cv::IMREAD_GRAYSCALE);
    if (image.empty()) {
        std::cerr << "Error: Could not open or find the image!" << std::endl;
        return -1;
    }

    // Define the size of the mean filter (optional argument)
    int filterSize = 3; // default
    if (argc == 3) {
        try {
            filterSize = std::stoi(argv[2]);
        } catch (...) {
            std::cerr << "Invalid filter_size: must be an integer." << std::endl;
            return -1;
        }
        if (filterSize < 3 || (filterSize % 2) == 0) {
            std::cerr << "filter_size must be an odd integer >= 3." << std::endl;
            return -1;
        }
    }

    cv::Mat mask = cv::Mat::ones(filterSize, filterSize, CV_32F) / static_cast<float>(filterSize * filterSize);

    // Apply the convolution using filter2D
    cv::Mat filteredImage;
    cv::filter2D(image, filteredImage, -1, mask, cv::Point(-1, -1), 0, cv::BORDER_DEFAULT);

    // Save filtered image to same directory as input image
    std::string inputImagePath = argv[1];
    std::string outputImagePath = inputImagePath.substr(0, inputImagePath.find_last_of(".")) + "_filtered_k" + std::to_string(filterSize) + ".png";

    // Save the original image as grayscale
    cv::imwrite(inputImagePath.substr(0, inputImagePath.find_last_of(".")) + "_grayscale.png", image);

    // Save the result
    cv::imwrite(outputImagePath, filteredImage);
    cv::waitKey(0);

    return 0;
}