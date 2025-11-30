#include <opencv2/opencv.hpp>
#include <iostream>
#include <cmath>
#include <limits>

using namespace cv;
using namespace std;

// 1. Helper function to apply the Log Transform (Your Logic)
// We add a small epsilon to avoid log(0) errors for perfect shapes
void logTransformHu(double huMoments[7]) {
    for (int i = 0; i < 7; i++) {
        if (huMoments[i] == 0) continue; 
        huMoments[i] = -1 * copysign(1.0, huMoments[i]) * log10(abs(huMoments[i]));
    }
}

// 2. The Comparison Function
// Returns a "distance" score. Lower is better. 0 is a perfect match.
double compareHuMoments(const double huA[7], const double huB[7]) {
    double totalDistance = 0.0;
    
    // We compare all 7 moments
    // You can iterate to < 6 if you don't care about mirror reflection (skew)
    for (int i = 0; i < 7; i++) {
        // L1 Norm (Manhattan Distance) is generally robust for Hu Moments
        totalDistance += abs(huA[i] - huB[i]);
    }
    
    return totalDistance;
}

int main(int argc, char* argv[]) {
    // Check for correct usage
    if (argc < 3) {
        cout << "Usage: " << argv[0] << " <main_image_path> <template_image_path>" << endl;
        return -1;
    }

    // Load main image and the template from arguments
    Mat mainImage = imread(argv[1], IMREAD_GRAYSCALE);
    Mat templateImage = imread(argv[2], IMREAD_GRAYSCALE);

    if (mainImage.empty() || templateImage.empty()) {
        cout << "Could not load images." << endl;
        return -1;
    }

    // --- STEP 1: Process Template ---
    double templateHu[7];
    Moments templateMoments = moments(templateImage, false);
    HuMoments(templateMoments, templateHu);
    logTransformHu(templateHu);

    // --- STEP 2: Slide Window ---
    int w = templateImage.cols;
    int h = templateImage.rows;

    double minDistance = std::numeric_limits<double>::max();
    Point bestMatchLoc;

    // Loop over the main image
    // Note: step size (stride) of 1 is slow. Increase stride for speed.
    int stride = 3; 
    
    for (int y = 0; y < mainImage.rows - h; y += stride) {
        for (int x = 0; x < mainImage.cols - w; x += stride) {
            
            // Extract Region of Interest (ROI)
            Rect roi(x, y, w, h);
            Mat window = mainImage(roi);

            // Compute Moments for this window
            // Note: Binary thresholding usually gives better Hu moments than raw grayscale
            // Mat binaryWindow;
            // threshold(window, binaryWindow, 128, 255, THRESH_BINARY); 
            
            Moments winMoments = moments(window, false);
            double winHu[7];
            HuMoments(winMoments, winHu);
            
            // Transform
            logTransformHu(winHu);

            // Compare
            double dist = compareHuMoments(templateHu, winHu);

            // Check if this is the best match so far
            if (dist < minDistance) {
                minDistance = dist;
                bestMatchLoc = Point(x, y);
            }
        }
    }

    // --- STEP 3: Output Result ---
    cout << "Best Match Found at: " << bestMatchLoc << " with distance: " << minDistance << endl;

    // Draw rectangle on result (convert to color for visualization)
    Mat result;
    cvtColor(mainImage, result, COLOR_GRAY2BGR);
    rectangle(result, Rect(bestMatchLoc.x, bestMatchLoc.y, w, h), Scalar(0, 0, 255), 2);

    imshow("Best Match", result);
    waitKey(0);
    
    imwrite("template_match.png", result);

    return 0;
}