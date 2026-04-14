#include <opencv2/opencv.hpp>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    std::string imagePath;
    std::string videoPath;

    if (argc > 1) {
        imagePath = argv[1];
    }
    if (argc > 2) {
        videoPath = argv[2];
    }

    cv::Mat image;
    if (!imagePath.empty()) {
        image = cv::imread(imagePath, cv::IMREAD_COLOR);
        if (image.empty()) {
            std::cerr << "Не удалось загрузить изображение: " << imagePath << std::endl;
        } else {
            cv::imshow("Image Viewer", image);
            std::cout << "Нажмите любую клавишу, чтобы закрыть окно изображения." << std::endl;
            cv::waitKey(0);
            cv::destroyWindow("Image Viewer");
        }
    } else {
        std::cout << "Аргумент 1: путь к изображению (опционально)." << std::endl;
    }

    cv::VideoCapture cap(0);
    if (!cap.isOpened()) {
        std::cerr << "Не удалось открыть камеру по умолчанию." << std::endl;
    } else {
        std::cout << "Открыта камера. Нажмите ESC для выхода из режима камеры." << std::endl;
        cv::Mat frame;
        while (true) {
            cap >> frame;
            if (frame.empty()) {
                break;
            }
            cv::imshow("Webcam", frame);
            int key = cv::waitKey(30);
            if (key == 27) {
                break;
            }
        }
        cv::destroyWindow("Webcam");
        cap.release();
    }

    if (!videoPath.empty()) {
        cv::VideoCapture video(videoPath);
        if (!video.isOpened()) {
            std::cerr << "Не удалось открыть видеофайл: " << videoPath << std::endl;
        } else {
            int width = static_cast<int>(video.get(cv::CAP_PROP_FRAME_WIDTH));
            int height = static_cast<int>(video.get(cv::CAP_PROP_FRAME_HEIGHT));
            double fps = video.get(cv::CAP_PROP_FPS);
            cv::VideoWriter writer("output_gray.mp4", cv::VideoWriter::fourcc('a','v','c','1'), fps, cv::Size(width, height), false);

            cv::Mat frame;
            cv::Mat gray;
            while (true) {
                if (!video.read(frame) || frame.empty()) {
                    break;
                }
                cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
                writer.write(gray);
                cv::imshow("Video Playback", gray);
                if (cv::waitKey(10) == 27) {
                    break;
                }
            }
            cv::destroyWindow("Video Playback");
            writer.release();
            video.release();
            std::cout << "Обработка видео завершена. Сохранено output_gray.mp4" << std::endl;
        }
    } else {
        std::cout << "Аргумент 2: путь к видеофайлу (опционально)." << std::endl;
    }

    return 0;
}
