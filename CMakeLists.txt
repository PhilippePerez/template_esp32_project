cmake_minimum_required(VERSION 3.31)
project(esp32_c_camera_s3_wroom)

set(CMAKE_CXX_STANDARD 11)

# All source files
set(SOURCES
        esp32_c_camera_s3_wroom.ino
)

# Treat .ino as C++
set_source_files_properties(esp32_c_camera_s3_wroom.ino PROPERTIES LANGUAGE CXX)

# ✅ Add root dir as an "angle-bracket include" path
include_directories(${CMAKE_SOURCE_DIR})

# Executable target for IntelliSense / CLion
add_executable(${PROJECT_NAME} ${SOURCES})
