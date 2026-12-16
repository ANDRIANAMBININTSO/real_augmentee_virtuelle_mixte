#ifndef CONSTANTS_HPP
#define CONSTANTS_HPP
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>
#include <string>
#include <opencv2/calib3d.hpp>
#include "stb_image.h"
#include "labyrinth.hpp"

const float PAPER_WIDTH = 297.0f;
const float PAPER_HEIGHT = 210.0f;
const float PAPER_THICKNESS = 2.0f;
const float GRAVITY_MM = 9810.0f;
const float UP = -1.0f;
char* groundTexPath = "../images/sol.jpg";
char* balltexPath = "../images/orange.jpg";
char* wallTexPath = "../images/rock.jpg";
const float BALL_RADIUS  = 6.0f;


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

float SOL[] = 
{
    0.0f  , 0.0f  , 0.0f,  0.0f, 0.0f,
    297.0f, 0.0f  , 0.0f,  1.0f, 0.0f,
    297.0f, 210.0f, 0.0f,  1.0f, 1.0f,
    0.0f  , 210.0f, 0.0f,  0.0f, 1.0f
};

vector<Point3f> objectPoints = {
    // face fond
    {0.f, 0.f, 0.f},    // point haut gauche
    {297.f, 0.f, 0.f},  // point haut droite
    {297.f, 210.f, 0.f},// point bas droite
    {0.f, 210.f, 0.f},  // point bas gauche
};

// pour les murs
// gros vecteurs contenant tous les points de tous les murs 
std::vector<float> WALL;
vector<unsigned int> wallIndexes;

// pour les murs qui bougent
// on fait que un cube positionné d'abord a 0,0, qu'on transformera ensuite avec model
std::vector<float> MOVING_WALL = {
    0.0f, 0.0f, 0.0f,       0.0f, 0.0f,
    COL_SIZE_GOOD, 0.0f, 0.0f,       1.0f, 0.0f,
    COL_SIZE_GOOD, ROW_SIZE_GOOD, 0.0f,       1.0f, 1.0f,
    0.0f, ROW_SIZE_GOOD, 0.0f,       0.0f, 1.0f,

    0.0f, 0.0f, -10.0f,       0.0f, 0.0f,
    COL_SIZE_GOOD, 0.0f, -10.0f,       1.0f, 0.0f,
    COL_SIZE_GOOD, ROW_SIZE_GOOD, -10.0f,       1.0f, 1.0f,
    0.0f, ROW_SIZE_GOOD, -10.0f,       0.0f, 1.0f
};

vector<unsigned int> movingWallIndexes = {
    // avant (z = 0)
    0, 1, 2,  0, 2, 3,
    // arrière (z = -10)
    4, 5, 6,  4, 6, 7,
    // côté r
    0, 1, 5,  0, 5, 4,
    // côté r+1
    3, 2, 6,  3, 6, 7,
    // côté c
    0, 3, 7,  0, 7, 4,
    // côté c+1
    1, 2, 6,  1, 6, 5
};

int windowWidth = 800;
int windowHeigth = 600;




void processInput(GLFWwindow* window)
{
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

unsigned int createTextureGame(const char* path)
{
    unsigned int texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture); // all upcoming GL_TEXTURE_2D operations now have effect on this texture object
    // set the texture wrapping parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);	// set texture wrapping to GL_REPEAT (default wrapping method)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    // set texture filtering parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    // load image, create texture and generate mipmaps
    int width, height, nrChannels;
    // The FileSystem::getPath(...) is part of the GitHub repository so we can find files on any IDE/platform; replace it with your own image path.
    unsigned char *data = stbi_load(path, &width, &height, &nrChannels, 0);
    if (data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
    }
    else
    {
        std::cout << "Failed to load texture" << std::endl;
    }
    stbi_image_free(data);

    return texture;

}

unsigned int createTextureCamera()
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

void drawImageGame(GLFWwindow* w, int nb_idx, unsigned int texture, unsigned int VAO, Shader &ourShader)
{
    glfwMakeContextCurrent(w);
    glBindTexture(GL_TEXTURE_2D, texture);
    ourShader.use();
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, nb_idx, GL_UNSIGNED_INT, 0);

}

void drawImageCamera(GLFWwindow* w, unsigned int texture, const Mat& frame, unsigned int VAO, Shader &ourShader)
{
    glfwMakeContextCurrent(w);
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

void traiter(Mat& frame, Mat& binary, vector<Point2f>& corners)
{
    binary = detection_amelioree::segmentSheet(frame);
    vector<Point> largest;
    detection_amelioree::findLargestContour(binary, largest);
    
    corners = detection_amelioree::findCorners(largest);
    detection::drawSheet(frame, corners);
    
}






#endif