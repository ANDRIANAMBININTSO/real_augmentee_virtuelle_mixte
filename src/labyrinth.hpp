#ifndef LABYRINTH_HPP
#define LABYRINTH_HPP
#include <opencv2/core.hpp>


#include <list>


struct Cell {
    int row;
    int col;
    std::list<Cell> neighbors;
};


class Labyrinth{
public:
    explicit Labyrinth(int rows, int cols, std::vector<Cell> grid) : rows(rows), cols(cols), grid(grid){};
    explicit Labyrinth(){};
    void createGrid(int rows, int cols, float longueurFeuille, float largeurFeuille, std::vector<cv::Point3f> sheetpoints);
    void drawGrid(float colCells, float rowCells, std::vector<cv::Point3f> sheetpoints);
    void generateLabyrinth();
private:
    int rows;
    int cols;
    std::vector<Cell> grid;
};

#endif