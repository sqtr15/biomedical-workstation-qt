cmake_minimum_required(VERSION 3.21)
project(MedicalInterface LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(Qt6_DIR "C:/Qt/6.10.2/msvc2022_64/lib/cmake/Qt6")

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

qt_add_executable(MedicalInterface
    MedicalInterface.cpp
)

target_link_libraries(MedicalInterface PRIVATE Qt6::Widgets)