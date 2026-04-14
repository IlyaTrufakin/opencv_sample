cmake_minimum_required(VERSION 3.10)
project(OpenCVSample VERSION 1.0 LANGUAGES CXX)

find_package(OpenCV REQUIRED COMPONENTS core imgproc highgui videoio)

add_executable(OpenCVSample main.cpp)

target_compile_features(OpenCVSample PRIVATE cxx_std_17)
target_link_libraries(OpenCVSample PRIVATE ${OpenCV_LIBS})
