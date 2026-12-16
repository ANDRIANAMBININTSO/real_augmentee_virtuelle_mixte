#ifndef LABYRINTH_HPP
#define LABYRINTH_HPP
#include <opencv2/core.hpp>

using namespace cv;
using namespace std;



// variables globales
// niveau 1  : 11 / 19
// niveau 2 : 17 / 25
// niveau 3 : 25 / 39

static int ROW = 11;
static int COL = 21;

// constantes longueur, largeur de la feuille 
static int SHEET_LENGHT = 297;
static int SHEET_WIDTH = 210;
static float COL_SIZE = SHEET_LENGHT / COL; 
static float ROW_SIZE = SHEET_WIDTH / ROW;

static float COL_SIZE_GOOD = static_cast<float>(SHEET_LENGHT) / COL;
static float ROW_SIZE_GOOD = static_cast<float>(SHEET_WIDTH) / ROW;




struct Cell {
    // détermine si il y a un mur (1) ou non (0)
    bool valeur = 0;
    int row;
    int col;
    bool isVisited = 0;
    vector<Cell*> neighbors; // les 4 voisins (pointeurs pour avoir les vraies copies)
};


class Labyrinth{
public:
    // constructeur
    explicit Labyrinth() : grid(ROW, vector<Cell>(COL)) {};

    Cell getFirstCell();
    void createGrid();
    void printGrid(vector<float>& WALL, vector<unsigned int>& indices);
    void generateLabyrinth(Cell& c);
    void movingWalls();
    bool isAValidWall(Cell& c);
    vector<vector<float>> calculatePixelPos(Cell& arrivalCell);
    bool isNeighbor(Cell& c1, Cell& c2);
    





private:
    vector<vector<Cell>> grid;
    int size = ROW * COL;
    vector<vector<vector<float>>> movingWall;
    //vector<vector<Cell>> outline;
};

#endif