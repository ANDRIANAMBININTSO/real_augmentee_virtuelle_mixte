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

    GLFWwindow* Camera = glfwCreateWindow(windowWidth, windowHeigth, "Camera", NULL, NULL);

    if (Camera == NULL)
    {
        std::cout << "Failed to create GLFW windows" << std::endl;
        glfwTerminate();
        return -1;
    }

    GLFWwindow* Game = glfwCreateWindow(windowWidth, windowHeigth, "Game", NULL, NULL);

    if (Game == NULL)
    {
        std::cout << "Failed to create GLFW windows" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(Camera);

    if(glewInit())
    {
        std::cout << "Failed to initialize GLEW" << std::endl;
        return -1;
    }



    Shader ourShader("../src/shaders/VS_camera.vs", "../src/shaders/FS_camera.fs");
    Mesh window = createMesh(QUAD, sizeof(QUAD), indices, sizeof(indices));
    unsigned int texture = createTextureCamera();

/*
    Shader ourShader("../src/shaders/VS_camera.vs", "../src/shaders/FS_camera.fs");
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
    unsigned int texture = createTextureCamera();
*/
    glfwMakeContextCurrent(Game);


    Shader ourShader1("../src/shaders/VS_game.vs", "../src/shaders/FS_game.fs");
    Mesh virtualPlan = createMesh(SOL, sizeof(SOL), indices, sizeof(indices));
    unsigned int texture1 = createTextureGame(groundTexPath);

    /*
    unsigned int VBO1, VAO1, EBO1;
    glGenVertexArrays(1, &VAO1);
    glGenBuffers(1, &VBO1);
    glGenBuffers(1, &EBO1);

    glBindVertexArray(VAO1);

    glBindBuffer(GL_ARRAY_BUFFER, VBO1);
    glBufferData(GL_ARRAY_BUFFER, sizeof(SOL), SOL, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO1);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // texture coord attribute
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    unsigned int texture1 = createTextureGame(path);
*/
    //Video video(1);
    Video video("../input/input.mp4");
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

    //Mesh circle = createMesh(vert.data(), vert.size()*sizeof(float), idx.data(), idx.size()*sizeof(unsigned int));
    //unsigned int texture2 = createTextureGame(balltexPath);


    unsigned int VBO2, VAO2, EBO2;
    glGenVertexArrays(1, &VAO2);
    glGenBuffers(1, &VBO2);
    glGenBuffers(1, &EBO2);

    glBindVertexArray(VAO2);

    glBindBuffer(GL_ARRAY_BUFFER, VBO2);
    glBufferData(GL_ARRAY_BUFFER, vert.size()*sizeof(float), vert.data(), GL_DYNAMIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO2);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, idx.size()*sizeof(unsigned int), idx.data(), GL_DYNAMIC_DRAW);

    // position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // texture coord attribute
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    unsigned int texture2 = createTextureGame(balltexPath);


/*
    Labyrinthe
    std::vector<float> mazeVert;
    std::vector<unsigned int> mazeIdx;
    buildMaze(GRID, CELL, UP * WALL_HEIGHT, OFFSET_X, OFFSET_Y, mazeVert, mazeIdx);
    unsigned int mazeIndexCount = (unsigned int)mazeIdx.size();

    unsigned int VAO3, VBO3, EBO3;
    glGenVertexArrays(1, &VAO3);
    glGenBuffers(1, &VBO3);
    glGenBuffers(1, &EBO3);

    glBindVertexArray(VAO3);
    glBindBuffer(GL_ARRAY_BUFFER, VBO3);
    glBufferData(GL_ARRAY_BUFFER, mazeVert.size() * sizeof(float), mazeVert.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO3);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, mazeIdx.size() * sizeof(unsigned int), mazeIdx.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    unsigned int texture3 = createTextureGame(path2);
*/
    Labyrinth lab;
    lab.createGrid();
    Cell& c = lab.getFirstCell();
    lab.generateLabyrinth(c);
    lab.determineMovingWalls();
    lab.printGrid(WALL, wallIndexes);


    Mesh labyrinth = createMesh(WALL.data(), WALL.size() * sizeof(float), wallIndexes.data(), wallIndexes.size() * sizeof(unsigned int));
    unsigned int labTexture = createTextureGame(wallTexPath);

    /*
    unsigned int WALL_VBO, WALL_VAO, WALL_EBO;
    glGenVertexArrays(1, &WALL_VAO);
    glGenBuffers(1, &WALL_VBO);
    glGenBuffers(1, &WALL_EBO);

    glBindVertexArray(WALL_VAO);

    glBindBuffer(GL_ARRAY_BUFFER, WALL_VBO);
    glBufferData(GL_ARRAY_BUFFER, WALL.size() * sizeof(float), WALL.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, WALL_EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indexes.size() * sizeof(unsigned int), indexes.data(), GL_STATIC_DRAW);

    // position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // texture coord attribute
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    unsigned int wall_texture = createTexture();
*/
    Mesh meshMovingWall = createMesh(MOVING_WALL.data(), MOVING_WALL.size() * sizeof(float), movingWallIndexes.data(), movingWallIndexes.size() * sizeof(unsigned int));
    unsigned int movingWallTexture = createTextureGame(wallTexPath);

    glfwMakeContextCurrent(Game);
    glEnable(GL_DEPTH_TEST);


    while (!glfwWindowShouldClose(Camera) &&
        !glfwWindowShouldClose(Game))
    {
        /* ################################ CAMERA ################################ */

        glfwMakeContextCurrent(Camera);
        processInput(Camera);

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Lecture vidéo
        currentTime = glfwGetTime();
        now = (float)glfwGetTime();
        // vitesse à laquelle les murs bougents dans level 2 
        float vitesse = 2*3.14 / 4;
        float t = 0.5 + 0.5 * sin(currentTime * vitesse);

        if (!video.read(frame, true)) {
            break;
        }

        lastFrameTime += dureeFrame;

        vector<Point2f> corners;
        traiter(frame, binary, corners);

        // Affichage de la caméra
        drawImageCamera(Camera, texture, frame, window.VAO, ourShader);

        glfwSwapBuffers(Camera);


        /* ################################ GAME ################################ */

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

            /* ---------- OpenCV -> GLM ---------- */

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

            /* ---------- OpenCV -> OpenGL ---------- */

            glm::mat4 flip = glm::scale(
                glm::mat4(1.0f),
                glm::vec3(1.0f, -1.0f, -1.0f)
            );

    

            /* ---------- Rendu de la feuille ---------- */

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
                sphere.bouger(model, dt/10, vert, WALL, VBO2);
            }

            
            drawImageGame(
                Game,
                idx.size(),
                texture2,
                VAO2,
                ourShader1
            );
            
            drawImageGame(
                Game,
                wallIndexes.size(),
                labTexture,
                labyrinth.VAO,
                ourShader1
            );


            // pour chaque mur qui bouge, on calcule sa position en focntion du temps et on le dessine 
            for (const movingWall mw : lab.getMovingWalls()) {
                float tx = (mw.startPos[0] + t * (mw.endPos[0] - mw.startPos[0]));
                float ty = (mw.startPos[1] + t * (mw.endPos[1] - mw.startPos[1]));
                // on multiplie model par une translation du mur qui bouge
                glm::mat4 wallModel = model * glm::translate(glm::mat4(1.0f), glm::vec3(tx, ty, 0.0f));
                // on met model avec translation
                ourShader1.setMat("model", wallModel);

                drawImageGame(
                    Game,
                    movingWallIndexes.size(),
                    labTexture,
                    meshMovingWall.VAO,
                    ourShader1
                );
            }

            //on remet model feuille
            ourShader1.setMat("model", model);


            
        }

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
