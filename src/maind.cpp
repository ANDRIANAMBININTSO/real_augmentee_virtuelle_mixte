#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>
#include <opencv2/calib3d.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <numbers>

#include "detection.hpp"
#include "video.hpp"
#include "shader.h"
#include "constants.hpp"
#include "sphere.hpp"
#include "labyrinth.hpp"
#include "mesh.hpp"



int main(int argc, char* argv[])
{

    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    if (!glfwInit())
        return -1;

    GLFWwindow* Camera = glfwCreateWindow(windowWidth, windowHeigth, "Camera", nullptr, nullptr);
    if (Camera == nullptr)
    {
        std::cout << "Failed to create GLFW windows" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(Camera);

    GLenum glewStatus = glewInit();
    if (glewStatus)
    {
        std::cout << "Failed to initialize GLEW" << std::endl;
        glfwTerminate();
        return -1;
    }

    glEnable(GL_DEPTH_TEST);
    
    Shader ourShader("../src/shaders/VS_camera.vs", "../src/shaders/FS_camera.fs");
    Mesh window = createMesh(QUAD, sizeof(QUAD), indices, sizeof(indices), 0);
    unsigned int windowTexture = createTextureCamera();

    Shader ourShader1("../src/shaders/VS_game.vs", "../src/shaders/FS_game.fs");
    Mesh floor = createMesh(SOL, sizeof(SOL), indices, sizeof(indices), 0);
    unsigned int floorTexture = createTextureGame(groundTexPath);

    // Telephone Danih
    //Video video(3);
    // input video
    Video video("../input/input.mp4");

    double fps = video.fps();
    if (fps <= 0.0)
        fps = 30.0;
    std::cout << "Frames per seconds : " << fps << std::endl;
    float lastTime = (float)glfwGetTime();
    //double lastFrameTime = 0;
    //double currentTime;
    //float now, lastTime = 0;
    //double dureeFrame = 1.0/fps;
    Mat frame, binary, frame1;
    
    //Balle
    int stacks = 24;
    int slices = 32;
    std::vector<float> vert;
    std::vector<unsigned int> idx;

    sphere sphere(BALL_RADIUS, stacks, slices, vert, idx);

    Mesh circle = createMesh(
        vert.data(),
        vert.size() * sizeof(float),
        idx.data(),
        idx.size() * sizeof(unsigned int),
        1
    );
    unsigned int circleTexture = createTextureGame(balltexPath);

    // Labyrinthe
    Labyrinth lab;
    lab.createGrid();
    Cell& firstCell = lab.getFirstCell();
    lab.generateLabyrinth(firstCell);
    lab.determineMovingWalls();
    lab.printGrid(WALL, wallIndexes);

    Mesh labyrinth = createMesh(WALL.data(), WALL.size() * sizeof(float), wallIndexes.data(), wallIndexes.size() * sizeof(unsigned int), 0);
    unsigned int labTexture = createTextureGame(wallTexPath);

    Mesh meshMovingWall = createMesh(MOVING_WALL.data(), MOVING_WALL.size() * sizeof(float), movingWallIndexes.data(), movingWallIndexes.size() * sizeof(unsigned int), 0);
    unsigned int movingWallTexture = createTextureGame(wallTexPath);

    // Evite plusieurs générations pendant la même arrivée 
    bool arrivalHandled = false;




    while (!glfwWindowShouldClose(Camera))
    {
        processInput(Camera);

        float now = (float)glfwGetTime();
        float dt = glm::min(now - lastTime, 0.05f);
        lastTime = now;

        // vitesse à laquelle les murs bougents dans level 2 
        float vitesse = 2*3.14 / 4;
        float t = 0.5 + 0.5 * sin(now * vitesse);

        if (!video.read(frame, true)) {
            break;
        }

        vector<Point2f> corners;
        traiter(frame, binary, corners);

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Camera 
        glDisable(GL_DEPTH_TEST);

        drawImageCamera(
            Camera, windowTexture, frame, window.VAO, ourShader
        );

        glClear(GL_DEPTH_BUFFER_BIT);
        glEnable(GL_DEPTH_TEST);



        // Pose de la feuille 
        Mat cameraMatrix = Mat_<double>(3, 3);

        cameraMatrix.at<double>(0, 0) = frame.cols;
        cameraMatrix.at<double>(0, 1) = 0;
        cameraMatrix.at<double>(0, 2) = frame.cols / 2.0;

        cameraMatrix.at<double>(1, 0) = 0;
        cameraMatrix.at<double>(1, 1) = frame.cols;
        cameraMatrix.at<double>(1, 2) = frame.rows / 2.0;

        cameraMatrix.at<double>(2, 0) = 0;
        cameraMatrix.at<double>(2, 1) = 0;
        cameraMatrix.at<double>(2, 2) = 1;

        // Coefficients de distorsion
        Mat distCoeffs = Mat::zeros(4, 1, CV_64F);
        Mat rvec, tvec;

        bool ok = corners.size() == 4 && solvePnP(
            objectPoints,
            corners,
            cameraMatrix,
            distCoeffs,
            rvec,
            tvec
        );

        // Transformation de la feuille
        if (ok)
        {
            Mat R;
            Rodrigues(rvec, R);
            glm::mat4 T(1.0f);

            for (int row = 0; row < 3; ++row) {
                for (int col = 0; col < 3; ++col) {
                    T[col][row] = (float)(R.at<double>(row, col));
                }
            }
            T[3][0] = (float)(tvec.at<double>(0));
            T[3][1] = (float)(tvec.at<double>(1));
            T[3][2] = (float)(tvec.at<double>(2));

            glm::mat4 flip = glm::scale(
                glm::mat4(1.0f),
                glm::vec3(1.0f, -1.0f, -1.0f)
            );
            glm::mat4 model = flip * T;
            glm::mat4 view(1.0f);

            float fovY = 2.0f * atan(
                (frame.rows / 2.0f) / (float)frame.cols
            );
            float aspect = (float)frame.cols / (float)frame.rows;

            glm::mat4 projection = glm::perspective(
                fovY,
                aspect,
                0.1f,
                3000.0f
            );

            ourShader1.use();
            ourShader1.setMat("model", model);
            ourShader1.setMat("view", view);
            ourShader1.setMat("projection", projection);

            // Sol
            drawImageGame(
                Camera,
                sizeof(indices),
                floorTexture,
                floor.VAO,
                ourShader1
            );

            // Déplacement
            for (int i = 0; i<10; i++){
                sphere.bouger(model, dt/10.0f, vert, WALL, circle.VBO);
            }

            // Arrivée --> LEVEL 2
            if (sphere.checkarrivee() && !arrivalHandled)
            {
                arrivalHandled = true;

                std::cout << "Arrivee ! Generation du nouveau labyrinthe."
                          << std::endl;

                WALL.clear();
                wallIndexes.clear();

                Labyrinth lab1;
                lab1.createGrid();
                Cell newFirstCell = lab1.getFirstCell();
                lab1.generateLabyrinth(newFirstCell);
                lab1.printGrid(WALL, wallIndexes);

                sphere.setPosInit(vert, circle.VBO);

                // Remplacer le mesh en conservant son interface habituelle.
                // La recréation complète est évitée ici : voir note ci-dessous.
                labyrinth = createMesh(
                    WALL.data(),
                    WALL.size() * sizeof(float),
                    wallIndexes.data(),
                    wallIndexes.size() * sizeof(unsigned int),
                    0
                );

                // pour chaque mur qui bouge, on calcule sa position en focntion du temps et on le dessine 
                for (const movingWall mw : lab.getMovingWalls()) {
                    float tx = (mw.startPos[0] + t * (mw.endPos[0] - mw.startPos[0]));
                    float ty = (mw.startPos[1] + t * (mw.endPos[1] - mw.startPos[1]));
                    // on multiplie model par une translation du mur qui bouge
                    glm::mat4 wallModel = model * glm::translate(glm::mat4(1.0f), glm::vec3(tx, ty, 0.0f));
                    // on met model avec translation
                    ourShader1.setMat("model", wallModel);

                    // Labyrinthe avec les murs qui bougent 
                    drawImageGame(
                        Camera,
                        movingWallIndexes.size(),
                        labTexture,
                        meshMovingWall.VAO,
                        ourShader1
                    );
                }
                // on remet model feuille
                ourShader1.setMat("model", model);

            }

            if (!sphere.checkarrivee())
            {
                arrivalHandled = false;
            }

            // Balle
            drawImageGame(
                Camera,
                idx.size(),
                circleTexture,
                circle.VAO,
                ourShader1
            );
            
            // Labyrinthe
            drawImageGame(
                Camera,
                wallIndexes.size(),
                labTexture,
                labyrinth.VAO,
                ourShader1
            );
        }

        glfwSwapBuffers(Camera);
        glfwPollEvents();
    }

    glDeleteTextures(1, &windowTexture);
    glDeleteTextures(1, &floorTexture);
    glDeleteTextures(1, &labTexture);
    glDeleteTextures(1, &circleTexture);

    glfwTerminate();

    return 0;
}
