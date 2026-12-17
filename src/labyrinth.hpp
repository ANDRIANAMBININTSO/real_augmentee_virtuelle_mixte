#ifndef LABYRINTH_HPP
#define LABYRINTH_HPP
#include <opencv2/core.hpp>

using namespace cv;
using namespace std;



// variables globales
// niveau 1  : 11 / 19
// niveau 2 : 17 / 25
// niveau 3 : 25 / 39

static int ROW = 17;
static int COL = 25;

// constantes longueur, largeur de la feuille 
static int SHEET_LENGHT = 297;
static int SHEET_WIDTH = 210;
static float COL_SIZE = SHEET_LENGHT / COL; 
static float ROW_SIZE = SHEET_WIDTH / ROW;

static float COL_SIZE_GOOD = static_cast<float>(SHEET_LENGHT) / COL;
static float ROW_SIZE_GOOD = static_cast<float>(SHEET_WIDTH) / ROW;

//int MAX_MOVING_WALL = 8;


struct Cell {
    // détermine si il y a un mur (1) ou non (0)
    bool valeur = 0;
    int row;
    int col;
    bool isVisited = 0;
    bool isMoving = false;
    vector<Cell*> neighbors; // les 4 voisins (pointeurs pour avoir les vraies copies)
};

struct movingWall {
    // position {x,y} en mm
    vector<float> startPos;
    vector<float> endPos;
    int start_row;
    int start_col;
    int end_row;
    int end_col;
};


class Labyrinth{
public:
    // constructeur
    explicit Labyrinth() : grid(ROW, vector<Cell>(COL)) {};

    Cell& getFirstCell();
    void createGrid();
    void printGrid(vector<float>& WALL, vector<float>& MOVING_WALL, vector<unsigned int>& indices);
    void generateLabyrinth(Cell& c);
    void determineMovingWalls();
    bool isAValidWall(Cell& c, movingWall& mw);
    vector<float> calculatePixelPos(float r, float c);
    bool isNeighbor(Cell& c1, Cell& c2);
    const vector<movingWall>& getMovingWalls();
    





private:
    vector<vector<Cell>> grid;
    int size = ROW * COL;
    vector<movingWall> movingWalls;
    //vector<vector<Cell>> outline;
};

#endif