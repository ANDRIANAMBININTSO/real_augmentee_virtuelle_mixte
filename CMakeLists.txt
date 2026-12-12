cmake_minimum_required(VERSION 3.5)
project(main1)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(glfw3 3.3 REQUIRED)
find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(OpenCV REQUIRED)
find_package(glm REQUIRED)



add_executable(main1 
    src/detection.cpp
    src/video.cpp
    src/shader.cpp
    src/labyrinth.cpp
    src/main1.cpp
)

target_include_directories(main1 PRIVATE
    ${CMAKE_SOURCE_DIR}/src/
    ${OpenCV_INCLUDE_DIRS}
)
target_link_libraries(main1 glfw)
target_link_libraries(main1 OpenGL::GL)
target_link_libraries(main1 GLEW::GLEW)
target_link_libraries(main1 ${OpenCV_LIBS})
target_link_libraries(main1 glm::glm)