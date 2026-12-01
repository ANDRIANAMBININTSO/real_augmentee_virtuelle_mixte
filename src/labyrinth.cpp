#include "labyrinth.hpp"

/*
Labyrinth::Labyrinth(int rows, int columns, std::vector<Cell> grid) :  10, 5, {
  if (!Labyrinthe)
    cout << "Impossible de créer le labyrinthe" << endl;
}
*/


void Labyrinth::createGrid(int rows, int cols, float longueurFeuille, float largeurFeuille, std::vector<cv::Point3f>sheetPoints){
    // calcul de la taille des cellules
    float colCells = longueurFeuille / cols; 
    float rowCells = largeurFeuille / rows;

    std::vector<std::vector<Cell>> cells(cols*rows);

    for (int c; c<cells.size(); c++) {
        
    }

    // on dessine le labyrinthe avec tous les murs
    return drawGrid(colCells, rowCells, sheetPoints);
}

void Labyrinth::drawGrid(float colCells, float rowCells, std::vector<cv::Point3f>sheetPoints){

}