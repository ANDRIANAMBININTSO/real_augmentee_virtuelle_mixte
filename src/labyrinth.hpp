#ifndef LABYRINTH_HPP
#define LABYRINTH_HPP
#include <opencv2/core.hpp>

using namespace cv;
using namespace std;



// variables globales
// niveau 1  : 11 / 19
// niveau 2 : 17 / 25
// niveau 3 : 25 / 39

static int ROW = 15;
static int COL = 21;

// constantes longueur, largeur de la feuille 
static int SHEET_LENGHT = 297;
static int SHEET_WIDTH = 210;
static float COL_SIZE = SHEET_LENGHT / COL; 
static float ROW_SIZE = SHEET_WIDTH / ROW;

static float COL_SIZE_GOOD = static_cast<float>(SHEET_LENGHT) / COL;
static float ROW_SIZE_GOOD = static_cast<float>(SHEET_WIDTH) / ROW;




struct Cell {
    // détermine si il y a un mu (1) ou non (0)
    bool valeur = 0;
    int row;
    int col;
    bool isVisited = 0;
    vector<Cell*> neighbors; // les 4 voisins (pointeurs pour avoir les vraies copies)
};


class Labyrinth{
public:
    // constructeurs
    explicit Labyrinth() : grid(ROW, vector<Cell>(COL)) {};

    //explicit Labyrinth(int r, int c, int longueurF, int largeurF) : r(r), c(c), longueurF(longueurF), largeurF(largeurF){};
    //explicit Labyrinth(int rows, int cols, std::vector<int>dimFeuille);

    Cell getFirstCell();
    void createGrid();
    void printGrid(vector<float>& WALL, vector<unsigned int>& indices);
    void generateLabyrinth(Cell& c);
    //std::vector<cv::Point3f> drawGrid(Labyrinth lab);
    //void createPolygon(const Mat& frame, const Mat& rvec, const Mat& tvec, const Mat& cameraMatrix, const Mat& distCoeffs, vector<Point3f> virtualPoints, Scalar color);
    //void drawOutline(Mat virtualFrame, Mat rvec, Mat tvec, Mat cameraMatrix, Mat distCoeffs);
    //void drawCells(cv::Mat virtualFrame, cv::Mat rvec, cv::Mat tvec, cv::Mat cameraMatrix, cv::Mat distCoeffs);
    //vector<bool> isThereAWall (Cell c);



private:
    vector<vector<Cell>> grid;
    //vector<vector<Cell>> outline;
};

#endif