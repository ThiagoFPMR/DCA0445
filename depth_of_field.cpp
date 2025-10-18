#include <opencv2/opencv.hpp>
#include <iostream>
#include <string>

// Depth-of-field style accumulation using Laplacian "sharpness" per-pixel.
// Improvements made:
// - Keep Laplacian in CV_32F to avoid clipping/rounding from convertScaleAbs.
// - Compute absolute values in float and compare floats.
// - Initialize using the first frame and include it in the accumulation.
// - Clearer variable names and small robustness checks.

// You may replace the body of this function with different processing; it's
// unused in the depth-of-field algorithm below but left as a helper.
void processFrame(cv::Mat &frame, int frameIndex) {
    // Example placeholder: draw the frame index on the image
    cv::putText(frame, std::to_string(frameIndex),
                cv::Point(10, 30), cv::FONT_HERSHEY_SIMPLEX, 1.0,
                cv::Scalar(0, 255, 0), 2);
}

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <video_path>" << std::endl;
        return -1;
    }

    const std::string videoPath = argv[1];
    cv::VideoCapture cap(videoPath);
    if (!cap.isOpened()) {
        std::cerr << "Error: cannot open video file: " << videoPath << std::endl;
        return -1;
    }

    double fps = cap.get(cv::CAP_PROP_FPS);
    int delay = fps > 0 ? static_cast<int>(1000.0 / fps) : 30; // ms between frames for imshow

    cv::namedWindow("output", cv::WINDOW_NORMAL);
    int minWinW = 800;
    int minWinH = 600;
    cv::resizeWindow("output", minWinW, minWinH);

    // Laplacian kernel for "sharpness" measure
    cv::Mat laplacianKernel = (cv::Mat_<float>(3, 3) <<
        0, -1, 0,
        -1, 4, -1,
        0, -1, 0);

    // Read first non-black frame and initialize accumulators
    cv::Mat firstFrame;
    const double blackThreshold = 5.0; // mean grayscale below this is considered black (0..255)
    bool found = false;
    while (cap.read(firstFrame)) {
        cv::Mat tmpGray;
        if (firstFrame.channels() == 3) cv::cvtColor(firstFrame, tmpGray, cv::COLOR_BGR2GRAY);
        else tmpGray = firstFrame;
        cv::Scalar meanVal = cv::mean(tmpGray);
        if (meanVal[0] > blackThreshold) {
            found = true;
            // ensure color
            if (firstFrame.channels() != 3) cv::cvtColor(firstFrame, firstFrame, cv::COLOR_GRAY2BGR);
            break;
        }
        // otherwise drop this black frame and continue
    }
    if (!found) {
        std::cerr << "Error: no non-black frames found in video." << std::endl;
        return -1;
    }

    // final colored image (accumulated best pixels) - start with the first frame
    cv::Mat final_image = firstFrame.clone();

    // Compute initial laplacian (float absolute) for the first frame
    cv::Mat gray0;
    cv::cvtColor(firstFrame, gray0, cv::COLOR_BGR2GRAY);
    cv::Mat lap0; // CV_32F
    cv::filter2D(gray0, lap0, CV_32F, laplacianKernel);
    cv::Mat absLap0 = cv::abs(lap0); // CV_32F absolute values

    // Running per-pixel maximum of absolute Laplacian (CV_32F)
    cv::Mat runningMax = absLap0.clone();

    cv::Mat frame;
    int frameIndex = 1; // we've already consumed frame 0
    for (;;) {
        if (!cap.read(frame)) break; // end of video or read error

        // Ensure frame is BGR
        if (frame.channels() != 3) cv::cvtColor(frame, frame, cv::COLOR_GRAY2BGR);

        // Convert to grayscale and compute Laplacian (float)
        cv::Mat gray;
        cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
        cv::Mat lap; // CV_32F
        cv::filter2D(gray, lap, CV_32F, laplacianKernel);
        cv::Mat absLap = cv::abs(lap); // CV_32F

        // Compare absLap (float) against runningMax (float), get mask (CV_8U)
        cv::Mat mask;
        cv::compare(absLap, runningMax, mask, cv::CMP_GT); // mask -> 0 or 255 (CV_8U)

        // Use mask to copy pixels from current frame into final image
        frame.copyTo(final_image, mask);

        // Update running max (float)
        cv::max(runningMax, absLap, runningMax);

        // Optional: show progress
        cv::imshow("output", final_image);
        int key = cv::waitKey(delay) & 0xFF;
        if (key == 27) break; // ESC

        frameIndex++;
    }
    cap.release();
    cv::destroyAllWindows();
    
    // Save final image to same directory as input video
    std::string inputVideoPath = argv[1];
    std::string outputImagePath = inputVideoPath.substr(0, inputVideoPath.find_last_of(".")) + "_depth_of_field.png";
    if (!cv::imwrite(outputImagePath, final_image)) {
        std::cerr << "Error: could not save output image to " << outputImagePath << std::endl;
        return -1;
    } else {
        std::cout << "Saved output image to " << outputImagePath << std::endl;
    }

    return 0;
}