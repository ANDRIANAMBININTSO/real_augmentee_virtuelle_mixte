/*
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
    if (!glewStatus)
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
    Video video(3);
    // input video
    //Video video("../input/input.mp4");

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
    lab.printGrid(WALL, MOVING_WALL, wallIndexes);

    Mesh labyrinth = createMesh(WALL.data(), WALL.size() * sizeof(float), wallIndexes.data(), wallIndexes.size() * sizeof(unsigned int), 0);
    unsigned int labTexture = createTextureGame(wallTexPath);

    Mesh meshMovingWall = createMesh(MOVING_WALL.data(), MOVING_WALL.size() * sizeof(float), movingWallIndexes.data(), movingWallIndexes.size() * sizeof(unsigned int), 1);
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
                sphere.bouger(model, dt/10.0f, vert, WALL, MOVING_WALL, circle.VBO);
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
                lab1.printGrid(WALL, MOVING_WALL, wallIndexes);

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
                for (const movingWall mw : lab1.getMovingWalls()) {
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
*/

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>
#include <algorithm>
#include <memory>
#include <string>
#include <opencv2/calib3d.hpp>
#include <opencv2/imgproc.hpp>   // cv::putText pour le score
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
    if (!glewStatus)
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

    // =====================================================================
    // NIVEAUX : 3 labyrinthes, chacun avec sa texture de murs et de sol
    // =====================================================================
    // Le niveau 1 garde tes textures actuelles. Pour les niveaux 2 et 3,
    // REMPLACE les chemins ci-dessous par tes vraies images.
    const int NB_LEVELS = 3;

    std::string wallTexPaths[NB_LEVELS] = {
        "../images/level_1/murs.jpg",                      // niveau 1 (existant)
        "../images/level_2/murs.jpg", 
        "../images/level_3/murs.jpg"      // niveau 3 (a adapter)
    };
    std::string floorTexPaths[NB_LEVELS] = {
        "../images/level_1/sol.jpg",                    // niveau 1 (existant)
        "../images/level_2/sol.jpg", 
        "../images/level_3/sol.jpg"     // niveau 3 (a adapter)
    };

    // Murs mobiles actifs par niveau (change les booleens si tu veux)
    const bool levelHasMovingWalls[NB_LEVELS] = { false, true, true };

    unsigned int wallTextures[NB_LEVELS];
    unsigned int floorTextures[NB_LEVELS];
    for (int i = 0; i < NB_LEVELS; i++)
    {
        wallTextures[i]  = createTextureGame(wallTexPaths[i].c_str());
        floorTextures[i] = createTextureGame(floorTexPaths[i].c_str());
    }

    int currentLevel = 0;
    int score = 0;
    bool gameFinished = false;

    // Telephone Danih
    Video video(3);
    // input video
    //Video video("../input/input.mp4");

    double fps = video.fps();
    if (fps <= 0.0)
        fps = 30.0;
    std::cout << "Frames per seconds : " << fps << std::endl;
    float lastTime = (float)glfwGetTime();
    float levelStartTime = lastTime;   // pour le bonus de rapidite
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

    // Labyrinthe courant (regenere a chaque niveau)
    std::unique_ptr<Labyrinth> lab;

    // Genere le labyrinthe du niveau demande et remplit WALL / MOVING_WALL
    auto generateLevel = [&](int level)
    {
        WALL.clear();
        wallIndexes.clear();
        MOVING_WALL.clear();
        movingWallIndexes.clear();

        lab = std::make_unique<Labyrinth>();
        lab->createGrid();
        Cell& firstCell = lab->getFirstCell();
        lab->generateLabyrinth(firstCell);
        if (levelHasMovingWalls[level])
            lab->determineMovingWalls();
        lab->printGrid(WALL, MOVING_WALL, wallIndexes);
    };

    generateLevel(currentLevel);

    Mesh labyrinth = createMesh(WALL.data(), WALL.size() * sizeof(float), wallIndexes.data(), wallIndexes.size() * sizeof(unsigned int), 0);
    Mesh meshMovingWall = createMesh(MOVING_WALL.data(), MOVING_WALL.size() * sizeof(float), movingWallIndexes.data(), movingWallIndexes.size() * sizeof(unsigned int), 1);

    // Evite plusieurs générations pendant la même arrivée 
    bool arrivalHandled = false;




    while (!glfwWindowShouldClose(Camera))
    {
        processInput(Camera);

        float now = (float)glfwGetTime();
        float dt = glm::min(now - lastTime, 0.05f);
        lastTime = now;

        // vitesse à laquelle les murs bougents (niveaux 2 et 3)
        float vitesse = 2*3.14 / 4;
        float t = 0.5 + 0.5 * sin(now * vitesse);

        if (!video.read(frame, true)) {
            break;
        }

        vector<Point2f> corners;
        traiter(frame, binary, corners);

        // Score affiche directement sur l'image de la camera
        // (apres traiter() pour ne pas perturber la detection de la feuille)
        {
            std::string hud;
            if (gameFinished)
                hud = "Termine ! Score final : " + std::to_string(score);
            else
                hud = "Niveau " + std::to_string(currentLevel + 1) + "/" + std::to_string(NB_LEVELS)
                    + "  |  Score : " + std::to_string(score);

            // contour noir puis texte blanc pour rester lisible
            cv::putText(frame, hud, cv::Point(20, 40), cv::FONT_HERSHEY_SIMPLEX,
                        1.0, cv::Scalar(0, 0, 0), 4, cv::LINE_AA);
            cv::putText(frame, hud, cv::Point(20, 40), cv::FONT_HERSHEY_SIMPLEX,
                        1.0, cv::Scalar(255, 255, 255), 2, cv::LINE_AA);
        }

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

            // Sol (texture du niveau courant)
            drawImageGame(
                Camera,
                sizeof(indices),
                floorTextures[currentLevel],
                floor.VAO,
                ourShader1
            );

            // Déplacement
            for (int i = 0; i<10; i++){
                sphere.bouger(model, dt/10.0f, vert, WALL, MOVING_WALL, circle.VBO);
            }

            // Arrivée --> niveau suivant (ou fin du jeu)
            if (sphere.checkarrivee() && !arrivalHandled && !gameFinished)
            {
                arrivalHandled = true;

                // Score : 100 points par niveau + bonus de rapidite (max 50)
                int bonus = std::max(0, 50 - (int)(now - levelStartTime));
                score += 100 + bonus;
                std::cout << "Niveau " << (currentLevel + 1) << " termine ! "
                          << "Score : " << score << std::endl;

                if (currentLevel + 1 >= NB_LEVELS)
                {
                    gameFinished = true;
                    std::cout << "Jeu termine ! Score final : " << score << std::endl;
                }
                else
                {
                    currentLevel++;
                    generateLevel(currentLevel);

                    // Libere les anciens buffers puis recree les meshes
                    glDeleteVertexArrays(1, &labyrinth.VAO);
                    glDeleteBuffers(1, &labyrinth.VBO);
                    glDeleteVertexArrays(1, &meshMovingWall.VAO);
                    glDeleteBuffers(1, &meshMovingWall.VBO);

                    labyrinth = createMesh(
                        WALL.data(),
                        WALL.size() * sizeof(float),
                        wallIndexes.data(),
                        wallIndexes.size() * sizeof(unsigned int),
                        0
                    );
                    meshMovingWall = createMesh(
                        MOVING_WALL.data(),
                        MOVING_WALL.size() * sizeof(float),
                        movingWallIndexes.data(),
                        movingWallIndexes.size() * sizeof(unsigned int),
                        1
                    );

                    sphere.setPosInit(vert, circle.VBO);
                    levelStartTime = now;
                }
            }

            if (!sphere.checkarrivee())
            {
                arrivalHandled = false;
            }

            // Murs mobiles : dessines a chaque frame (et plus seulement a l'arrivee)
            // pour chaque mur qui bouge, on calcule sa position en fonction du temps
            for (const auto& mw : lab->getMovingWalls()) {
                float tx = (mw.startPos[0] + t * (mw.endPos[0] - mw.startPos[0]));
                float ty = (mw.startPos[1] + t * (mw.endPos[1] - mw.startPos[1]));
                // on multiplie model par une translation du mur qui bouge
                glm::mat4 wallModel = model * glm::translate(glm::mat4(1.0f), glm::vec3(tx, ty, 0.0f));
                ourShader1.setMat("model", wallModel);

                drawImageGame(
                    Camera,
                    movingWallIndexes.size(),
                    wallTextures[currentLevel],
                    meshMovingWall.VAO,
                    ourShader1
                );
            }
            // on remet model feuille
            ourShader1.setMat("model", model);

            // Balle
            drawImageGame(
                Camera,
                idx.size(),
                circleTexture,
                circle.VAO,
                ourShader1
            );
            
            // Labyrinthe (texture du niveau courant)
            drawImageGame(
                Camera,
                wallIndexes.size(),
                wallTextures[currentLevel],
                labyrinth.VAO,
                ourShader1
            );
        }

        glfwSwapBuffers(Camera);
        glfwPollEvents();
    }

    glDeleteTextures(1, &windowTexture);
    glDeleteTextures(NB_LEVELS, wallTextures);
    glDeleteTextures(NB_LEVELS, floorTextures);
    glDeleteTextures(1, &circleTexture);

    glfwTerminate();

    return 0;
}