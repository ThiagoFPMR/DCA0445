#include <iostream>
#include <cstdio>
#include <opencv2/opencv.hpp>
#include <cmath>

// Slider values
int center_slider = 0;
int center_slider_max = 100;

int length_slider = 0;
int length_slider_max = 100;

int decay_slider = 0;
int decay_slider_max = 100;

// Parameter initialization
int width, height;
int length, center_row;
double decay = 6;

// Image variables
cv::Mat image1, image2, blended;

// Trackbar names (used to query positions inside callbacks)
std::string centerTrackbarName, lengthTrackbarName, decayTrackbarName;

void weighted_scanline_blend() {
  int l1 = std::max(0, center_row - (length / 2));
  int l2 = std::min(height - 1, center_row + (length / 2));
  std::cout << "l1: " << l1 << " l2: " << l2 << " length: " << length << " center: " << center_row << " decay: " << decay << std::endl;
  double alpha;
  for(int y = 0; y < image1.rows; y++) {
    alpha = (std::tanh((y - l1) / decay) - std::tanh((y - l2) / decay)) / 2;
    cv::addWeighted(image1.row(y), alpha, image2.row(y), 1-alpha, 0.0, blended.row(y));
  }
  cv::imshow("addweighted", blended);
}

void on_trackbar_decay(int, void*){
  int pos = cv::getTrackbarPos(decayTrackbarName, "addweighted");
  decay = (double) pos/decay_slider_max * 20.0 + 1.0; // decay in [1..21]
  weighted_scanline_blend();
}

void on_trackbar_length(int, void*){
  int pos = cv::getTrackbarPos(lengthTrackbarName, "addweighted");
  length = (int)( (double) pos/length_slider_max * height);
  weighted_scanline_blend();
}

void on_trackbar_center(int, void*){
  int pos = cv::getTrackbarPos(centerTrackbarName, "addweighted");
  center_row = (int)( (double) pos/center_slider_max * height);
  weighted_scanline_blend();
}

int main(int argvc, char** argv){
  image1 = cv::imread(argv[1]);
  image2 = cv::imread(argv[2]);

  width = image1.cols;  
  height = image1.rows;
  if (image2.cols != width || image2.rows != height) {
    std::cerr << "Error: Images must be the same size for blending." << std::endl;
    return -1;
  }
  length = width / 2;
  center_row = image1.rows / 2;
  // Prepare output and window
  blended = image1.clone();
  cv::namedWindow("addweighted", cv::WINDOW_NORMAL);

  // Create trackbars: center, length and decay
  std::string centerLabel = std::string("Center") + " x " + std::to_string(center_slider_max);
  centerTrackbarName = centerLabel; // store full label so getTrackbarPos can find it
  cv::createTrackbar(centerLabel, "addweighted", nullptr, center_slider_max, on_trackbar_center);
  // initialize to middle
  cv::setTrackbarPos(centerTrackbarName, "addweighted", center_slider_max/2);

  std::string lengthLabel = std::string("Length") + " x " + std::to_string(length_slider_max);
  lengthTrackbarName = lengthLabel;
  cv::createTrackbar(lengthLabel, "addweighted", nullptr, length_slider_max, on_trackbar_length);
  cv::setTrackbarPos(lengthTrackbarName, "addweighted", length_slider_max/2);

  std::string decayLabel = std::string("Decay") + " x " + std::to_string(decay_slider_max);
  decayTrackbarName = decayLabel;
  cv::createTrackbar(decayLabel, "addweighted", nullptr, decay_slider_max, on_trackbar_decay);
  cv::setTrackbarPos(decayTrackbarName, "addweighted", decay_slider_max/2);

  // Initialize parameters and render once
  on_trackbar_center(center_slider, nullptr);
  on_trackbar_length(length_slider, nullptr);
  on_trackbar_decay(decay_slider, nullptr);

  cv::waitKey(0);

  // Save result to the directory of image1
  std::string image1Path = argv[1];
  std::string outputPath = image1Path.substr(0, image1Path.find_last_of(".")) + "_tilt_shift.png";
  cv::imwrite(outputPath, blended);
  cv::destroyAllWindows();
  return 0;
}

