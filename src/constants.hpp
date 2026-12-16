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

bool LEVEL_1 = true;
bool LEVEL_2 = false;
bool LEVEL_3 = false;
char* groundTexPath = "../images/sol.jpg";
char* balltexPath = "../images/orange.jpg";
char* wallTexPath = "../images/rock.jpg";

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
    glBindTexture(GL_TEXTURE_2D, texture);
    ourShader.use();
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, nb_idx, GL_UNSIGNED_INT, 0);

}
void drawImageCamera(GLFWwindow* w, unsigned int texture, const Mat& frame, unsigned int VAO, Shader &ourShader)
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
void traiter(Mat& frame, Mat& binary, vector<Point2f>& corners)
{
    binary = detection_amelioree::segmentSheet(frame);
    vector<Point> largest;
    detection_amelioree::findLargestContour(binary, largest);
    
    corners = detection_amelioree::findCorners(largest);
    detection::drawSheet(frame, corners);
    
}


static void addQuad(std::vector<float>& vert, std::vector<unsigned int>& idx,
                    glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec3 d)
{
    unsigned int base = (unsigned int)(vert.size() / 5);   // index du 1er sommet de ce quad
    glm::vec3 p[4] = {a, b, c, d};
    float uv[4][2] = {{0,0}, {1,0}, {1,1}, {0,1}};

    for (int i = 0; i < 4; ++i)
        vert.insert(vert.end(), {p[i].x, p[i].y, p[i].z, uv[i][0], uv[i][1]});

    idx.insert(idx.end(), {base, base+1, base+2,  base, base+2, base+3});  // 2 triangles
}

void buildMaze(const std::vector<std::vector<int>>& grid, float cell, float h,
               float offsetX, float offsetY,
               std::vector<float>& vert, std::vector<unsigned int>& idx)
{
    for (size_t r = 0; r < grid.size(); ++r)
        for (size_t c = 0; c < grid[r].size(); ++c) {
            if (grid[r][c] != 1) continue;

            float x0 = offsetX + c * cell,  x1 = x0 + cell;
            float y0 = offsetY + r * cell,  y1 = y0 + cell;

            addQuad(vert, idx, {x0,y0,h}, {x1,y0,h}, {x1,y1,h}, {x0,y1,h});  // dessus
            addQuad(vert, idx, {x0,y0,0}, {x1,y0,0}, {x1,y0,h}, {x0,y0,h});  // face y0
            addQuad(vert, idx, {x1,y1,0}, {x0,y1,0}, {x0,y1,h}, {x1,y1,h});  // face y1
            addQuad(vert, idx, {x0,y1,0}, {x0,y0,0}, {x0,y0,h}, {x0,y1,h});  // face x0
            addQuad(vert, idx, {x1,y0,0}, {x1,y1,0}, {x1,y1,h}, {x1,y0,h});  // face x1
        }
}







// (PAPER_WIDTH et PAPER_HEIGHT doivent être définis avant, en mm)

const float CELL        = 15.0f;   // largeur d'un couloir et d'un mur (mm)
const int   GRID_COLS   = 19;
const int   GRID_ROWS   = 13;
const float WALL_HEIGHT = 30.0f;   // hauteur des murs (mm)

// Centre la grille sur la feuille (les collisions devront utiliser les mêmes valeurs)
const float OFFSET_X = (PAPER_WIDTH  - GRID_COLS * CELL) / 2.0f;   // 6 mm
const float OFFSET_Y = (PAPER_HEIGHT - GRID_ROWS * CELL) / 2.0f;   // 7.5 mm

// Balle : le couloir fait 15 mm, donc le rayon doit être nettement inférieur à 7.5
const float BALL_RADIUS  = 5.0f;
const float BALL_START_X = OFFSET_X + 1.5f * CELL;   // centre de la case de départ
const float BALL_START_Y = OFFSET_Y + 1.5f * CELL;

// 1 = mur, 0 = couloir. GRID[ligne][colonne].
// ATTENTION : la 1re ligne est le BAS de la feuille (y = 0), donc le texte est à l'envers
// par rapport à ce que tu verras à l'écran. Départ en bas à gauche, arrivée en haut à gauche.
const std::vector<std::vector<int>> GRID = {
    {0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},   // 0  (bord bas)
    {0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,1},   // 1  <- départ en colonne 1
    {1,1,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,0,1},   // 2
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},   // 3
    {1,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},   // 4
    {1,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,1},   // 5
    {1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,1,1,0,1},   // 6
    {1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1},   // 7
    {1,0,1,1,1,1,1,1,1,1,1,1,1,0,1,1,1,1,1},   // 8
    {1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1},   // 9
    {1,1,1,1,1,1,1,1,1,1,1,0,1,1,1,1,1,0,1},   // 10
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},   // 11 <- arrivée en colonne 1
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}    // 12 (bord haut)
};



#endif