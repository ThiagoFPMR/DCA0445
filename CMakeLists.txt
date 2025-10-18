cmake_minimum_required(VERSION 3.0.0)
project(convolucao VERSION 0.1.0 LANGUAGES C CXX)

find_package(OpenCV REQUIRED)
include_directories(${OpenCV_INCLUDE_DIRS})

add_executable(convolution convolution.cpp)
target_link_libraries(convolution ${OpenCV_LIBS})

add_executable(convolve_mean convolve_mean.cpp)
target_link_libraries(convolve_mean ${OpenCV_LIBS})

add_executable(depth_of_field depth_of_field.cpp)
target_link_libraries(depth_of_field ${OpenCV_LIBS})

add_executable(tilt_shift tilt_shift.cpp)
target_link_libraries(tilt_shift ${OpenCV_LIBS})