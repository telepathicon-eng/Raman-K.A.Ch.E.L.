cmake_minimum_required(VERSION 3.10)
project(SmartRamanSpectrometer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find required packages
find_package(OpenCV REQUIRED)
find_package(Qt5 COMPONENTS Core Widgets Charts REQUIRED)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${OpenCV_INCLUDE_DIRS})

# Source files
set(SOURCES
    src/main.cpp
    src/SpectrometerController.cpp
    src/Processing/SpectralProcessor.cpp
    src/Camera/CameraInterface.cpp
    src/Laser/LaserController.cpp
    src/Data/SpectralData.cpp
    src/Data/MaterialDatabase.cpp
    src/Calibration/CalibrationManager.cpp
    src/GUI/SpectrometerGUI.cpp
    src/Utils/SerialInterface.cpp
    src/Utils/ImageUtils.cpp
)

# Header files
set(HEADERS
    include/SpectrometerController.h
    include/Processing/SpectralProcessor.h
    include/Camera/CameraInterface.h
    include/Laser/LaserController.h
    include/Data/SpectralData.h
    include/Data/MaterialDatabase.h
    include/Calibration/CalibrationManager.h
    include/GUI/SpectrometerGUI.h
    include/Utils/SerialInterface.h
    include/Utils/ImageUtils.h
)

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Link libraries
target_link_libraries(${PROJECT_NAME}
    ${OpenCV_LIBS}
    Qt5::Core
    Qt5::Widgets
    Qt5::Charts
)

# Compiler flags
target_compile_options(${PROJECT_NAME} PRIVATE
    -Wall
    -Wextra
    -O3
    -march=native
)

# Install
install(TARGETS ${PROJECT_NAME} DESTINATION bin)
install(DIRECTORY data/ DESTINATION share/${PROJECT_NAME}/data)
