#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>
#include <opencv2/calib3d.hpp>


#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "detection.hpp"
#include "video.hpp"
#include "shader.h"
#include "labyrinth.hpp"


using namespace cv;

void processInput(GLFWwindow *window);
unsigned int createTexture();
void drawImage(GLFWwindow* w, unsigned int texture, const Mat& frame, unsigned int VAO, Shader &ourShader);
vector<Point2f> traiter(Mat& frame, Mat& binary);
void drawAxes(const Mat& frame, const vector<Point2f>& corners, const Mat& distCoeffs, const Mat& cameraMatrix, const vector<Point3f>& virtualPoints,  Mat& rvec, Mat& tvec);
void buildMVP(Mat& view, Mat& model, Mat& projection, const Mat& cameraMatrix, const Mat& rvec, const Mat& tvec, int w, int h, float n, float f);

/*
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
*/
float virtualPlan[] = 
    {
        // vertices                // texCord
        0.0f, 0.0f,  0.0f,    0.0f, 0.0f, 
        297.f, 0.0f,  0.0f,    0.0f, 0.0f, 
        297.f, 205.f,  0.0f,    0.0f, 0.0f, 
        0.0f, 205.f,  0.0f,    0.0f, 0.0f  
    };

vector<Point3f> virtualPoints = 
    {
        // triangle 1              
        {0.0f,  0.0f,  0.0f},
        {297.f,  0.0f,  0.0f},
        {297.f, 205.f,  0.0f},    
        {0.0f, 205.f,  0.0f}   
    };

float QUAD[] = {
    -1.0f, -1.0f, 0.0f,   0.0f, 0.0f, // bottom left
     1.0f, -1.0f, 0.0f,   1.0f, 0.0f, // bottom right
     1.0f,  1.0f, 0.0f,   1.0f, 1.0f, // top right
    -1.0f,  1.0f, 0.0f,   0.0f, 1.0f  // top left
};

// pour les murs
// gros vecteurs contenant tous les points de tous les murs 
std::vector<float> WALL;


unsigned int indices[] = 
{
    0, 1, 2, // first triangle
    0, 2, 3  // second triangle
};

vector<unsigned int> indexes;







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

    if(glewInit())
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


    // FENETRE GAME
    glfwMakeContextCurrent(Game);
    Shader ourShader1("../src/vertexShader.vs", "../src/fragmentShader.fs");

    // plan virtuel
    unsigned int VBO1, VAO1, EBO1;
    glGenVertexArrays(1, &VAO1);
    glGenBuffers(1, &VBO1);
    glGenBuffers(1, &EBO1);

    glBindVertexArray(VAO1);

    glBindBuffer(GL_ARRAY_BUFFER, VBO1);
    glBufferData(GL_ARRAY_BUFFER, sizeof(virtualPlan), virtualPlan, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO1);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // texture coord attribute
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    unsigned int texture1 = createTexture();


    // murs 
 

    Labyrinth lab;
    lab.createGrid();
    //cout << "allo" <<endl;
    Cell c = lab.getFirstCell();
    //cout << c.valeur << endl;
    //cout << c.neighbors.size() << endl;
    //cout << c.neighbors[0]->row << c.neighbors[0]->col << endl;
    //cout << c.neighbors[1]->row << c.neighbors[1]->col << endl;
    lab.generateLabyrinth(c);
    //cout << "allo 1" <<endl;
    lab.printGrid(WALL, indexes);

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



    // autres
    Video video("../input/input.mp4");
    double fps = video.fps();
    std::cout << "Frames per seconds : " << fps << std::endl;

    double lastFrameTime = 0;
    double currentTime;
    double dureeFrame = 1.0/fps;
    Mat frame, binary, frame1;

    //variables pour le changement de coordonnées 
    Mat distCoeffs = Mat::zeros(4, 1, CV_64F);
    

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

        // definition de tout le bordel pour mvp
        vector<Point2f> corners = traiter(frame, binary);
        Mat rvec, tvec;
        Mat model, view, projection;
        int w = frame.cols;
        int h = frame.rows;
        float n = 1.0;
        float f = 5000.0;
        Mat cameraMatrix = (Mat_<double>(3,3) <<
                    frame.cols, 0, frame.cols / 2.0,
                    0, frame.cols, frame.rows / 2.0,
                    0, 0, 1);




        drawAxes(frame, corners, distCoeffs, cameraMatrix, virtualPoints, rvec, tvec);
        model = Mat::eye(4, 4, CV_32F);
        view = Mat::eye(4, 4, CV_32F);
        projection = Mat::eye(4, 4, CV_32F);
        drawImage(Camera, texture, frame, VAO, ourShader);
        GLint currentProgramID0;
        glGetIntegerv(GL_CURRENT_PROGRAM, &currentProgramID0);
        GLint locModel0 = glGetUniformLocation(currentProgramID0, "model");
        GLint locView0 = glGetUniformLocation(currentProgramID0, "view");
        GLint locProjection0 = glGetUniformLocation(currentProgramID0, "projection");
        glUniformMatrix4fv(locModel0, 1, GL_TRUE, model.ptr<float>());
        glUniformMatrix4fv(locView0, 1, GL_TRUE, view.ptr<float>());
        glUniformMatrix4fv(locProjection0, 1, GL_TRUE, projection.ptr<float>());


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

        // pour le plan virtuel
        buildMVP(view, model, projection, cameraMatrix, rvec, tvec, w, h, n, f);
        glBindTexture(GL_TEXTURE_2D, texture1);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, frame.cols, frame.rows, 0, GL_BGR, GL_UNSIGNED_BYTE, frame.data);

        // render container
        ourShader1.use();
        GLint currentProgramID;
        glGetIntegerv(GL_CURRENT_PROGRAM, &currentProgramID);
        GLint locModel = glGetUniformLocation(currentProgramID, "model");
        GLint locView = glGetUniformLocation(currentProgramID, "view");
        GLint locProjection = glGetUniformLocation(currentProgramID, "projection");
        //cout << "loc matrice : " << locModel << endl;
        //cout << "loc matrice : " << locView << endl;
        //cout << "loc matrice : " << locProjection << endl;
        glUniformMatrix4fv(locModel, 1, GL_TRUE, model.ptr<float>());
        glUniformMatrix4fv(locView, 1, GL_TRUE, view.ptr<float>());
        glUniformMatrix4fv(locProjection, 1, GL_TRUE, projection.ptr<float>());
        glBindVertexArray(VAO1);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);



        // pour les murs du labyrinthe 
        // on refait pas build MVP car on utilise les meme (l'orientation des murs est la meme que le plan)
        glBindTexture(GL_TEXTURE_2D, wall_texture);
        glUniformMatrix4fv(locModel, 1, GL_TRUE, model.ptr<float>());
        glUniformMatrix4fv(locView, 1, GL_TRUE, view.ptr<float>());
        glUniformMatrix4fv(locProjection, 1, GL_TRUE, projection.ptr<float>());
        glBindVertexArray(WALL_VAO);
        glDrawElements(GL_TRIANGLES, indexes.size(), GL_UNSIGNED_INT, 0);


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
vector<Point2f> traiter(Mat& frame, Mat& binary)
{
    binary = detection_amelioree::segmentSheet(frame);
    vector<Point> largest;
    detection_amelioree::findLargestContour(binary, largest);
    
    vector<Point2f> corners = detection_amelioree::findCorners(largest);
    detection::drawSheet(frame, corners);

    return corners;

}

void drawAxes(const Mat& frame, const vector<Point2f>& corners, const Mat& distCoeffs, const Mat& cameraMatrix, const vector<Point3f>& virtualPoints,  Mat& rvec, Mat& tvec){

    float virtualPlan[] = 
    {
        // triangle 1              // texCord
        -148.5f,  105.f,  0.0f,    0.0f, 0.0f, // bottom left
         148.5f,  105.f,  0.0f,    1.0f, 0.0f, // bottom right
         148.5f, -105.f,  0.0f,    1.0f, 1.0f, // top right
        -148.5f, -105.f,  0.0f,    0.0f, 1.0f  // top left
    };

    double f = frame.cols;
    solvePnP(virtualPoints, corners, cameraMatrix, distCoeffs, rvec, tvec);
    drawFrameAxes(frame, cameraMatrix, distCoeffs, rvec, tvec, 100.f);
    //glBindBuffer(GL_ARRAY_BUFFER, VBO1);
    //glBufferData(GL_ARRAY_BUFFER, sizeof(virtualPlan), virtualPlan, GL_STATIC_DRAW); 
}

void buildMVP(Mat& view, Mat& model, Mat& projection, const Mat& cameraMatrix, const Mat& rvec, const Mat& tvec, int w, int h, float n, float f) {
        Mat R, t;
        // model = identité
        model = Mat::eye(4, 4, CV_32F);
        //cout << "taille rvec : " << rvec.size() << endl;
        // conversion des vecteurs rvec et tvec en matrices
        Rodrigues(rvec, R);
        R.convertTo(R, CV_32F);
        tvec.convertTo(t, CV_32F);

        //cout << R.size() << endl;

        // on construit la matrice view 
        try{
            view = Mat::eye(4, 4, CV_32F);
            R.copyTo(view(Rect(0, 0, 3, 3)));
            t.copyTo(view(Rect(3, 0, 1, 3)));     
        } catch (const exception& e) {
            cerr << "Impossible de construire la matrice View : " << e.what() << endl;
        }
        // OpenCV : y vers le bas et z vers l'avant, OpenGL : y vers le haut et z vers l'arrière
        // on doit donc inverser les lignes y et z de view
        view.row(1) *= -1;
        view.row(2) *= -1;

        // on construit la matrice projection
        float fx = cameraMatrix.at<double>(0,0), fy = cameraMatrix.at<double>(1,1);
        float cx = cameraMatrix.at<double>(0,2), cy = cameraMatrix.at<double>(1,2);

        projection = Mat::zeros(4, 4, CV_32F);
        projection.at<float>(0,0) = 2*fx / w;
        projection.at<float>(0,2) = 1 - 2*cx / w;
        projection.at<float>(1,1) = 2*fy / h;
        projection.at<float>(1,2) = 2*cy / h - 1;
        projection.at<float>(2,2) = -(f + n) / (f - n);
        projection.at<float>(2,3) = -2*f*n / (f - n);
        projection.at<float>(3,2) = -1.0f;
}