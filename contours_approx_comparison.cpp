#include <fstream>
#include <iostream>
#include <opencv2/opencv.hpp>

int countContourPoints(std::vector<std::vector<cv::Point>> contours) {
    int num_points = 0;
    for (auto& contour : contours)
        num_points += contour.size();
    return num_points;
}

int main(int argc, char** argv) {
    cv::Mat image, gray;
    std::ofstream file;

    image = cv::imread(argv[1], cv::IMREAD_GRAYSCALE);

    if (!image.data) {
        std::cout << "nao abriu " << argv[1] << std::endl;
        return 0;
    }

    cv::bitwise_not(image, image);
    cv::threshold(image, image, 1, 255, cv::THRESH_BINARY + cv::THRESH_OTSU);

    std::vector<std::vector<cv::Point>> contours_no_approx, contours_simple_approx;
    std::vector<cv::Vec4i> hierarchy_no_approx, hierarchy_simple_approx;

    cv::findContours(image, contours_no_approx, hierarchy_no_approx, cv::RETR_EXTERNAL,
                    cv::CHAIN_APPROX_NONE);
    
    cv::findContours(image, contours_simple_approx, hierarchy_simple_approx, cv::RETR_EXTERNAL,
                    cv::CHAIN_APPROX_SIMPLE);


    int num_points_no_approx = countContourPoints(contours_no_approx);
    std::cout << "Contour Points No Approx.: " << num_points_no_approx << std::endl;
    int num_points_simple_approx = countContourPoints(contours_simple_approx);
    std::cout << "Contour Points Simple Approx.: " << num_points_simple_approx << std::endl;

    cv::cvtColor(image, image, cv::COLOR_GRAY2BGR);

    file.open("contornos.svg");
    if (!file.is_open()) {
        std::cout << "nao abriu contornos.svg" << std::endl;
        return 0;
    }

    file << "<svg height=\"" << image.rows << "\" width=\"" << image.cols
        << "\" xmlns=\"http://www.w3.org/2000/svg\"> " << std::endl;

    for (size_t i = 0; i < contours_no_approx.size(); i++) {
        file << "<path d=\"M " << contours_no_approx[i][0].x << " " << contours_no_approx[i][0].y
                << " ";
        for (size_t j = 1; j < contours_no_approx[i].size(); j++) {
            file << "L" << contours_no_approx[i][j].x << " " << contours_no_approx[i][j].y << " ";
        }
        file << "Z\" fill=\"#cccccc\" stroke=\"black\" stroke-width=\"1\" />"
                << std::endl;
        cv::drawContours(image, contours_no_approx, i, CV_RGB(255, 0, 0));
    }
    file << "</svg>" << std::endl;

    cv::imshow("imagem", image);
    cv::waitKey();
    return 0;
}