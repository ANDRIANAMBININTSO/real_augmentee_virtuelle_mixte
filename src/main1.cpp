#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>
#include <opencv2/calib3d.hpp>

#include "detection.hpp"
#include "video.hpp"
#include "shader.h"


using namespace cv;
void processInput(GLFWwindow *window);
unsigned int createTexture();
void drawImage(GLFWwindow* w, unsigned int texture, const Mat& frame, unsigned int VAO, Shader &ourShader);
void traiter(Mat& frame, Mat& binary);

float QUAD[] = 
{
    // triangle 1         // texCord
    -1.0f, -1.0f, 0.0f,   0.0f, 0.0f, // bottom left
     1.0f, -1.0f, 0.0f,   1.0f, 0.0f, // bottom right
     1.0f,  1.0f, 0.0f,   1.0f, 1.0f, // top right
    -1.0f,  1.0f, 0.0f,   0.0f, 1.0f  // top left
};
unsigned int indices[] = 
{
    0, 1, 2, // first triangle
    0, 2, 3  // second triangle
};


int main(int argc, char* argv[])
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* Camera = glfwCreateWindow(800, 600, "Camera", NULL, NULL);

    if (Camera == NULL)
    {
        std::cout << "Failed to create GLFW windows" << std::endl;
        glfwTerminate();
        return -1;
    }

    GLFWwindow* Game = glfwCreateWindow(800, 600, "Game", NULL, NULL);

    if (Game == NULL)
    {
        std::cout << "Failed to create GLFW windows" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(Camera);

    if(!glewInit())
    {
        std::cout << "Failed to initialize GLEW" << std::endl;
        return -1;
    }

    Shader ourShader("../src/vertexShader.vs", "../src/fragmentShader.fs");

    unsigned int VBO, VAO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(QUAD), QUAD, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // texture coord attribute
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    unsigned int texture = createTexture();

    glfwMakeContextCurrent(Game);


    Shader ourShader1("../src/vertexShader.vs", "../src/fragmentShader.fs");

    unsigned int VBO1, VAO1, EBO1;
    glGenVertexArrays(1, &VAO1);
    glGenBuffers(1, &VBO1);
    glGenBuffers(1, &EBO1);

    glBindVertexArray(VAO1);

    glBindBuffer(GL_ARRAY_BUFFER, VBO1);
    glBufferData(GL_ARRAY_BUFFER, sizeof(QUAD), QUAD, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO1);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // texture coord attribute
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    unsigned int texture1 = createTexture();

    Video video(3);
    double fps = video.fps();
    std::cout << "Frames per seconds : " << fps << std::endl;

    double lastFrameTime = 0;
    double currentTime;
    double dureeFrame = 1.0/fps;
    Mat frame, binary, frame1;
    

    while (!glfwWindowShouldClose(Camera) && !glfwWindowShouldClose(Game))
    {
        /*###################################Camera###############################*/
        // input
        // -----
        glfwMakeContextCurrent(Camera);
        processInput(Camera);

        // render
        // ------
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        currentTime = glfwGetTime();
        if(!(video.read(frame, true))){
            break;
        }
        lastFrameTime += dureeFrame;
        traiter(frame, binary);
        drawImage(Camera, texture, frame, VAO, ourShader);


        // glfw: swap buffers and poll IO events
        // -------------------------------------
        
        glfwSwapBuffers(Camera);

        /*###################################Game###############################*/
        
        glfwMakeContextCurrent(Game);
        processInput(Game);

        // render
        // ------
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        drawImage(Game, texture1, binary, VAO1, ourShader1);

        // glfw: swap buffers and poll IO events
        // -------------------------------------
        glfwSwapBuffers(Game);
        

        glfwPollEvents();
    }
    glfwMakeContextCurrent(Camera);
    glDeleteTextures(1, &texture);
    glfwMakeContextCurrent(Game);
    glDeleteTextures(1, &texture1);
    glfwTerminate();
    return 0;
}
void processInput(GLFWwindow* window)
{
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}
unsigned int createTexture()
{
    unsigned int texture;
    glGenTextures(1, &texture);
    // set the texture wrapping parameters
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);	// set texture wrapping to GL_REPEAT (default wrapping method)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    // set texture filtering parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    return texture;
}
void drawImage(GLFWwindow* w, unsigned int texture, const Mat& frame, unsigned int VAO, Shader &ourShader)
{
    Mat flipped, rgb;
    if(frame.channels() == 1)
        cvtColor(frame, rgb, COLOR_GRAY2RGB);
    else
        rgb = frame;
    flip(rgb, flipped, 0);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, flipped.cols, flipped.rows, 0, GL_BGR, GL_UNSIGNED_BYTE, flipped.data);

    // render container
    ourShader.use();
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}
void traiter(Mat& frame, Mat& binary)
{
    binary = detection_amelioree::segmentSheet(frame);
    vector<Point> largest;
    detection_amelioree::findLargestContour(binary, largest);
    
    vector<Point2f> corners = detection_amelioree::findCorners(largest);
    detection::drawSheet(frame, corners);
    
}