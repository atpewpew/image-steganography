cmake_minimum_required(VERSION 3.10)
project(ImageSteganography)

set(CMAKE_CXX_STANDARD 11)

# Include src directory for finding steganography.h and CImg.h
include_directories(src)

# Initial setup for CImg
# CImg often requires standard system libraries for display and format support
if(UNIX)
    find_package(X11 REQUIRED)
    link_libraries(${X11_LIBRARIES} pthreadX11)
elseif(WIN32)
    # On Windows (MinGW/MSVC), link GDI32, User32, Shell32
    link_libraries(gdi32 user32 shell32)
endif()

# Gathers all .cpp files in src/
file(GLOB SOURCES "src/*.cpp")

# Define the executable
add_executable(steganography_app main.cpp ${SOURCES})

message(STATUS "Build setup complete. Ensure src/CImg.h is present.")
