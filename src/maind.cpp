#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>
#include <opencv2/calib3d.hpp>
#include <reactphysics3d/reactphysics3d.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "detection.hpp"
#include "video.hpp"
#include "shader.h"
#include "constants.hpp"
#include "sphere.hpp"
#include "labyrinth.hpp"
#include "mesh.hpp"

using namespace reactphysics3d;



int main(int argc, char* argv[])
{

    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* Camera = glfwCreateWindow(windowWidth, windowHeigth, "Camera", NULL, NULL);

    if (Camera == NULL)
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



    Shader ourShader("../src/shaders/VS_camera.vs", "../src/shaders/FS_camera.fs");
    Mesh window = createMesh(QUAD, sizeof(QUAD), indices, sizeof(indices), 0);
    unsigned int windowTexture = createTextureCamera();

    //glfwMakeContextCurrent(Game);


    Shader ourShader1("../src/shaders/VS_game.vs", "../src/shaders/FS_game.fs");
    Mesh floor = createMesh(SOL, sizeof(SOL), indices, sizeof(indices), 0);
    unsigned int floorTexture = createTextureGame(path);


    Video video(3);

    double fps = video.fps();
    std::cout << "Frames per seconds : " << fps << std::endl;
    double lastFrameTime = 0;
    double currentTime;
    float now, lastTime = 0;
    double dureeFrame = 1.0/fps;
    Mat frame, binary, frame1;
    
    /*Cercle*/
    int stacks = 24;
    int slices = 32;
    std::vector<float> vert;
    std::vector<unsigned int> idx;

    sphere sphere(BALL_RADIUS, stacks, slices, vert, idx);

    Mesh circle = createMesh(vert.data(), vert.size()*sizeof(float), idx.data(), idx.size()*sizeof(unsigned int), 1);
    unsigned int circleTexture = createTextureGame(path1);

    Labyrinth lab;
    lab.createGrid();
    Cell c = lab.getFirstCell();
    lab.generateLabyrinth(c);
    lab.printGrid(WALL, wallIndexes);


    Mesh labyrinth = createMesh(WALL.data(), WALL.size() * sizeof(float), wallIndexes.data(), wallIndexes.size() * sizeof(unsigned int), 0);
    unsigned int labTexture = createTextureGame(path2);


    //glfwMakeContextCurrent(Game);
    //glEnable(GL_DEPTH_TEST);

/*
    while (!glfwWindowShouldClose(Camera) &&
        !glfwWindowShouldClose(Game))
    {
        

        glfwMakeContextCurrent(Camera);
        processInput(Camera);

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Lecture vidéo
        currentTime = glfwGetTime();
        now = (float)glfwGetTime();

        if (!video.read(frame, true)) {
            break;
        }

        lastFrameTime += dureeFrame;

        vector<Point2f> corners;
        traiter(frame, binary, corners);

        // Affichage de la caméra
        drawImageCamera(Camera, texture, frame, window.VAO, ourShader);

        glfwSwapBuffers(Camera);


        

        glfwMakeContextCurrent(Game);
        processInput(Game);

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Matrice intrinsèque de la caméra
        Mat cameraMatrix = (Mat_<double>(3, 3) <<
            frame.cols, 0, frame.cols / 2.0,
            0, frame.cols, frame.rows / 2.0,
            0, 0, 1
        );

        // Coefficients de distorsion
        Mat distCoeffs = Mat::zeros(4, 1, CV_64F);

        // Estimation de pose
        Mat rvec, tvec;

        bool is2D = solvePnP(
            objectPoints,
            corners,
            cameraMatrix,
            distCoeffs,
            rvec,
            tvec
        );

        float dt = glm::min(now - lastTime, 0.05f);
        lastTime = now;

        // Transformation de la feuille
        if (is2D)
        {
            Mat R;
            Rodrigues(rvec, R);

            

            glm::mat4 T(1.0f);

            for (int row = 0; row < 3; ++row) {
                for (int col = 0; col < 3; ++col) {
                    T[col][row] =
                        static_cast<float>(R.at<double>(row, col));
                }
            }

            T[3][0] = static_cast<float>(tvec.at<double>(0));
            T[3][1] = static_cast<float>(tvec.at<double>(1));
            T[3][2] = static_cast<float>(tvec.at<double>(2));

            

            glm::mat4 flip = glm::scale(
                glm::mat4(1.0f),
                glm::vec3(1.0f, -1.0f, -1.0f)
            );

    

            

            glm::mat4 model = flip * T;
            glm::mat4 view(1.0f);

            glm::mat4 projection = glm::perspective(
                glm::radians(45.0f),
                800.0f / 600.0f,
                0.1f,
                3000.0f
            );

            ourShader1.setMat("model", model);
            ourShader1.setMat("view", view);
            ourShader1.setMat("projection", projection);

            drawImageGame(
                Game,
                sizeof(indices),
                texture1,
                virtualPlan.VAO,
                ourShader1
            );
            for (int i = 0; i<10; i++){
                sphere.bouger(model, dt/10, vert, WALL, circle.VAO);
            }

            
            drawImageGame(
                Game,
                idx.size(),
                texture2,
                circle.VAO,
                ourShader1
            );
            
            drawImageGame(
                Game,
                wallIndexes.size(),
                labTexture,
                labyrinth.VAO,
                ourShader1
            );
            
        }

        glfwSwapBuffers(Game);
        glfwPollEvents();
    }
*/
    while (!glfwWindowShouldClose(Camera))
{
    processInput(Camera);
    now = (float)glfwGetTime();

    if (!video.read(frame, true)) break;
    //flip(frame, frame, 1);
    vector<Point2f> corners;
    traiter(frame, binary, corners);

    glfwMakeContextCurrent(Camera);   // une seule fois, ou avant la boucle
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    /* ---------- 1. Fond : image de la caméra ---------- */
    glDisable(GL_DEPTH_TEST);
    drawImageCamera(Camera, windowTexture, frame, window.VAO, ourShader);
    glClear(GL_DEPTH_BUFFER_BIT);     // la 3D se dessine par-dessus
    glEnable(GL_DEPTH_TEST);

    /* ---------- 2. Pose de la feuille ---------- */
    Mat cameraMatrix = (Mat_<double>(3, 3) <<
        frame.cols, 0, frame.cols / 2.0,
        0, frame.cols, frame.rows / 2.0,
        0, 0, 1);
    Mat distCoeffs = Mat::zeros(4, 1, CV_64F);
    Mat rvec, tvec;

    bool ok = corners.size() == 4 &&
              solvePnP(objectPoints, corners, cameraMatrix, distCoeffs, rvec, tvec);

    float dt = glm::min(now - lastTime, 0.05f);
    lastTime = now;

    if (ok)
    {
        Mat R;
        Rodrigues(rvec, R);

        glm::mat4 T(1.0f);
        for (int row = 0; row < 3; ++row)
            for (int col = 0; col < 3; ++col)
                T[col][row] = (float)R.at<double>(row, col);
        T[3][0] = (float)tvec.at<double>(0);
        T[3][1] = (float)tvec.at<double>(1);
        T[3][2] = (float)tvec.at<double>(2);

        glm::mat4 flip = glm::scale(glm::mat4(1.0f), glm::vec3(1.0f, -1.0f, -1.0f));
        glm::mat4 model = flip * T;
        glm::mat4 view(1.0f);

        // FOV déduit de la matrice intrinsèque (au lieu de 45° au hasard)
        float fovY   = 2.0f * atan((frame.rows / 2.0f) / (float)frame.cols);
        float aspect = (float)frame.cols / (float)frame.rows;
        glm::mat4 projection = glm::perspective(fovY, aspect, 0.1f, 3000.0f);

        ourShader1.use();

        ourShader1.setMat("model", model);
        ourShader1.setMat("view", view);
        ourShader1.setMat("projection", projection);

        /* ---------- 3. Tout le monde partage le même model ---------- */
        drawImageGame(Camera, sizeof(indices), floorTexture, floor.VAO, ourShader1);

        for (int i = 0; i < 10; i++)
            sphere.bouger(model, dt / 10, vert, WALL, circle.VBO);

        drawImageGame(Camera, idx.size(), circleTexture, circle.VAO, ourShader1);
        drawImageGame(Camera, wallIndexes.size(), labTexture, labyrinth.VAO, ourShader1);
    }

    glfwSwapBuffers(Camera);
    glfwPollEvents();
}
    
    glfwMakeContextCurrent(Camera);
    glDeleteTextures(1, &windowTexture);
    glDeleteTextures(1, &floorTexture);
    glDeleteTextures(1, &labTexture);
    glDeleteTextures(1, &circleTexture);
    glfwTerminate();
    return 0;
}
