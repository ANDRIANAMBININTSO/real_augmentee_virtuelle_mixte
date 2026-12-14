cmake_minimum_required(VERSION 3.5...3.30)
project(maind)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


list(APPEND CMAKE_PREFIX_PATH "$ENV{HOME}/local")


find_package(glfw3 3.3 REQUIRED)
find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(OpenCV REQUIRED)
find_package(glm REQUIRED)
find_package(ReactPhysics3D REQUIRED)



add_executable(maind 
    src/stb_image.cpp
    src/detection.cpp
    src/video.cpp
    src/shader.cpp
    src/labyrinth.cpp
    src/maind.cpp
)

target_include_directories(maind PRIVATE
    ${CMAKE_SOURCE_DIR}/src/
    ${OpenCV_INCLUDE_DIRS}
)
target_link_libraries(maind glfw)
target_link_libraries(maind OpenGL::GL)
target_link_libraries(maind GLEW::GLEW)
target_link_libraries(maind ${OpenCV_LIBS})
target_link_libraries(maind glm::glm)
target_link_libraries(maind ReactPhysics3D::ReactPhysics3D)