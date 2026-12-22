#include <iostream>
#include <opencv2/opencv.hpp>

void onMouse(int event, int x, int y, int flags, void* userdata) {
    if (event != cv::EVENT_LBUTTONDOWN) return;

    std::vector<cv::Point2f>* corners = (std::vector<cv::Point2f>*)(userdata);
    corners->push_back(cv::Point2f(x,y));
}

int main() {
    int SIZE = 100;
    int N = 8;

    cv::Mat img = cv::imread("./test_images/IMG_2767.jpg");

    if (img.empty()) {
        std::cerr << "Error: Could not load image.\n";
        return 1;
    }

    cv::namedWindow("Board", cv::WINDOW_NORMAL);
    cv::resizeWindow("Board", cv::Size(960, 720));

    cv::imshow("Board", img);

    std::vector<cv::Point2f> corners;
    std::vector<cv::Point2f> dest = {
        cv::Point2f(0,0),
        cv::Point2f(0,N * SIZE),
        cv::Point2f(N * SIZE,N * SIZE),
        cv::Point2f(N * SIZE,0),
    };

    cv::setMouseCallback("Board", onMouse, &corners);

    while (corners.size() < 4) {
        int key = cv::waitKey(20);
        if (key == 27) break;
    }

    if (corners.size() != 4) return 1;

    cv::Mat perspective = cv::getPerspectiveTransform(corners, dest);
    cv::Mat warped;
    cv::warpPerspective(img, warped, perspective, cv::Size(N * SIZE,N * SIZE));
    cv::cvtColor(warped, warped, cv::COLOR_BGR2HSV);

    cv::imshow("Board", warped);

    cv::waitKey(0);

    int countOrange = 0;

    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            cv::Mat roi = warped(cv::Rect(row * SIZE + 20, col * SIZE + 20, SIZE - 40, SIZE - 40));

            cv::Scalar avgColor = cv::mean(roi);
            
            if (avgColor[1] >= 128) {
                countOrange++;
            }
        }
    }

    std::cout << "orange: " << countOrange << std::endl;
    std::cout << "black : " << (64 - countOrange) << std::endl;

    return 0;
}