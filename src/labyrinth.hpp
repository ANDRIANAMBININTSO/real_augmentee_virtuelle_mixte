#ifndef LABYRINTH_HPP
#define LABYRINTH_HPP
#include <opencv2/core.hpp>

using namespace cv;
using namespace std;


struct Cell {
    int row;
    int col;
    std::vector<Cell> neighbors;
    bool walls[2] = {1, 1}; // mur droite / mur bas
};


class Labyrinth{
public:
    explicit Labyrinth(){};
    explicit Labyrinth(int rows, int cols, int longueurF, int largeurF, std::vector<std::vector<Cell>> grid, std::vector<std::vector<Point3f>> outline) : 
        rows(rows), cols(cols), longueurF(longueurF), largeurF(largeurF), grid(rows, std::vector<Cell>(cols)), outline(outline) {};

    explicit Labyrinth(int rows, int cols, int longueurF, int largeurF) : rows(rows), cols(cols), longueurF(longueurF), largeurF(largeurF){};
    //explicit Labyrinth(int rows, int cols, std::vector<int>dimFeuille);

    void createGrid();
    std::vector<cv::Point3f> drawGrid(Labyrinth lab);
    void generateLabyrinth();
    void createPolygon(const Mat& frame, const Mat& rvec, const Mat& tvec, const Mat& cameraMatrix, const Mat& distCoeffs, vector<Point3f> virtualPoints, Scalar color);
    void drawOutline(Mat virtualFrame, Mat rvec, Mat tvec, Mat cameraMatrix, Mat distCoeffs);
    void drawCells(cv::Mat virtualFrame, cv::Mat rvec, cv::Mat tvec, cv::Mat cameraMatrix, cv::Mat distCoeffs);


private:
    int rows, cols;
    int longueurF, largeurF;
    float colSize = longueurF / cols; 
    float rowSize = largeurF / rows;
    std::vector<std::vector<Cell>> grid;
    std::vector<std::vector<Point3f>> outline;
};

#endif