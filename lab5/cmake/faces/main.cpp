#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/objdetect.hpp>

#include <filesystem>
#include <iostream>
#include <vector>

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Usage: face_demo <input image> <cascade XML> <output image>\n";
        return 2;
    }
    if (std::filesystem::absolute(argv[1]).lexically_normal()
        == std::filesystem::absolute(argv[3]).lexically_normal()) {
        std::cerr << "Choose a separate output image\n";
        return 2;
    }

    try {
        auto image = cv::imread(argv[1]);
        if (image.empty()) {
            std::cerr << "Cannot read input image\n";
            return 1;
        }

        cv::CascadeClassifier classifier;
        if (!classifier.load(argv[2])) {
            std::cerr << "Cannot load cascade XML\n";
            return 1;
        }

        cv::Mat gray;
        cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);
        cv::equalizeHist(gray, gray);
        std::vector<cv::Rect> faces;
        classifier.detectMultiScale(gray, faces, 1.1, 4, 0, cv::Size(30, 30));
        for (const auto& face : faces) {
            cv::rectangle(image, face, cv::Scalar(30, 190, 30), 2);
        }

        if (!cv::imwrite(argv[3], image)) {
            std::cerr << "Cannot save output image\n";
            return 1;
        }
        std::cout << "Faces detected: " << faces.size() << '\n';
        return 0;
    } catch (const cv::Exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
