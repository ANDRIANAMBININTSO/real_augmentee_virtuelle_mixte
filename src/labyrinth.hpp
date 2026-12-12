#ifndef LABYRINTH_HPP
#define LABYRINTH_HPP
#include <opencv2/core.hpp>

using namespace cv;
using namespace std;



// variables globales
// doivent être impaires
int ROW = 11;
int COL = 7;




struct Cell {
    // détermine si il y a un mu (1) ou non (0)
    bool valeur;
    int row;
    int col;
    bool isVisited = 0;
    vector<Cell> neighbors[4]; // les 4 voisins
};


class Labyrinth{
public:
    // constructeurs
    explicit Labyrinth(){};
    explicit Labyrinth(int longueurF, int largeurF, vector<vector<Cell>> grid) : 
        longueurF(longueurF), largeurF(largeurF), grid(ROW, vector<Cell>(COL)) {};

    //explicit Labyrinth(int r, int c, int longueurF, int largeurF) : r(r), c(c), longueurF(longueurF), largeurF(largeurF){};
    //explicit Labyrinth(int rows, int cols, std::vector<int>dimFeuille);

    void createGrid();
    void printGrid();
    //std::vector<cv::Point3f> drawGrid(Labyrinth lab);
    //void createPolygon(const Mat& frame, const Mat& rvec, const Mat& tvec, const Mat& cameraMatrix, const Mat& distCoeffs, vector<Point3f> virtualPoints, Scalar color);
    //void drawOutline(Mat virtualFrame, Mat rvec, Mat tvec, Mat cameraMatrix, Mat distCoeffs);
    //void drawCells(cv::Mat virtualFrame, cv::Mat rvec, cv::Mat tvec, cv::Mat cameraMatrix, cv::Mat distCoeffs);
    //vector<bool> isThereAWall (Cell c);
    //void generateLabyrinth(Cell c);


private:
    // constantes longueur, largeur de la feuille 
    int longueurF, largeurF;
    float colSize = longueurF / COL; 
    float rowSize = largeurF / ROW;
    vector<vector<Cell>> grid;
    //vector<vector<Cell>> outline;
};

#endif