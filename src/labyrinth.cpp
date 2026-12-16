#include "labyrinth.hpp"
#include <GLFW/glfw3.h>
#include <iostream>
#include <opencv2/calib3d.hpp>

#include "detection.hpp"
#include "video.hpp"
#include "labyrinth.hpp"

#include <random>

using namespace cv;
using namespace std;





Cell Labyrinth::getFirstCell() {
  return grid[1][1];
}


void Labyrinth::createGrid(){
  for (int r=0; r<ROW; r++) {
    for (int c=0; c<COL; c++){
      Cell& cell = grid[r][c];
      cell.row = r;
      cell.col = c;
      if (r==ROW-1 || c==COL-1 || c%2==0 || r%2 == 0) {
        // on met un mur
        cell.valeur = 1;
      }
      else {
        cell.valeur = 0;
        if (cell.row-2 > 0) {cell.neighbors.push_back(&grid[cell.row-2][cell.col]);}
        if (cell.col+2 < COL-1) {cell.neighbors.push_back(&grid[cell.row][cell.col+2]);}
        if (cell.row+2 < ROW-1) {cell.neighbors.push_back(&grid[cell.row+2][cell.col]);}
        if (cell.col-2 > 0) {cell.neighbors.push_back(&grid[cell.row][cell.col-2]);}
      }
      //cout << "row : " << cell.row << " col : " << cell.col << " taille voisin : " << cell.neighbors.size() << endl;
    }
  }
  // entree 
  grid[1][0].valeur = 0;
  grid[0][0].valeur = 0;
  grid[0][1].valeur = 0;
  grid[1][1].valeur = 0;


  // sortie
  grid[ROW-2][COL-1].valeur = 0;
}

void Labyrinth::printGrid(vector<float>& WALL, vector<unsigned int>& indices){

  for (int r=0; r<ROW; r++) {
    for (int c=0; c<COL; c++){
      // si c'est un mur, on le dessine
      if (grid[r][c].valeur == 1) {
        // on check combien d'indices sont présents
        unsigned int totalVertices = WALL.size() / 5;
        WALL.insert(WALL.end(),
          {
            static_cast<float>(c * COL_SIZE_GOOD),  static_cast<float>(r * ROW_SIZE_GOOD),  0.0f,             0.0f, 0.0f, 
            static_cast<float>((c+1) * COL_SIZE_GOOD),  static_cast<float>(r * ROW_SIZE_GOOD),  0.0f,         1.0f, 0.0f, 
            static_cast<float>((c+1) * COL_SIZE_GOOD),  static_cast<float>((r+1) * ROW_SIZE_GOOD),  0.0f,     1.0f, 1.0f, 
            static_cast<float>(c * COL_SIZE_GOOD),  static_cast<float>((r+1) * ROW_SIZE_GOOD), 0.0f,          0.0f, 1.0f, 
            
            static_cast<float>(c * COL_SIZE_GOOD),  static_cast<float>(r * ROW_SIZE_GOOD),  -10.0f,             0.0f, 0.0f, 
            static_cast<float>((c+1) * COL_SIZE_GOOD),  static_cast<float>(r * ROW_SIZE_GOOD),  -10.0f,         1.0f, 0.0f, 
            static_cast<float>((c+1) * COL_SIZE_GOOD),  static_cast<float>((r+1) * ROW_SIZE_GOOD),  -10.0f,     1.0f, 1.0f, 
            static_cast<float>(c * COL_SIZE_GOOD),  static_cast<float>((r+1) * ROW_SIZE_GOOD), -10.0f,          0.0f, 1.0f 

          });  
        indices.insert(indices.end(),
        {
          0 + totalVertices,
          1 + totalVertices,
          2 + totalVertices,
          0 + totalVertices,
          3 + totalVertices,
          2 + totalVertices,

          4 + totalVertices,
          5 + totalVertices,
          6 + totalVertices,
          4 + totalVertices,
          7 + totalVertices,
          6 + totalVertices,

          1 + totalVertices,
          5 + totalVertices,
          6 + totalVertices,
          1 + totalVertices,
          2 + totalVertices,
          6 + totalVertices,

          0 + totalVertices,
          4 + totalVertices,
          7 + totalVertices,
          0 + totalVertices,
          3 + totalVertices,
          7 + totalVertices,

          0 + totalVertices,
          4 + totalVertices,
          5 + totalVertices,
          0 + totalVertices,
          1 + totalVertices,
          5 + totalVertices,

          3 + totalVertices,
          7 + totalVertices,
          6 + totalVertices,
          3 + totalVertices,
          2 + totalVertices,
          6 + totalVertices
        });
      }
    }
  }
}

// algo du backtracking recrusif 
// idee  : pour chaque cellule, on check si un de ses voisins n'est pas visité et n'est pas null (contour).
// si on en trouve un ou plusieurs, on en choisis un au hasard, on casse le mur entre les deux, on se place dans le voisin et on recommence. 
// quand on est bloqué (tous les voisins nuls ou deja visités), on reviens au voisins d'avant et on regarde, etc, jusqu'a revenir a la cell du tout depart
void Labyrinth::generateLabyrinth(Cell& c) {
  if (!c.isVisited) {c.isVisited = true;}
  random_device rd;
  mt19937 gen(rd());
  //cout << "taille de la liste voisins : " << c.neighbors.size() << endl;
  while (true) {
    vector<Cell*> notVisitedNeighbors;
    for (int i=0; i<c.neighbors.size(); i++) {
      if (!c.neighbors[i]->isVisited) {
        notVisitedNeighbors.push_back(c.neighbors[i]);
      }
      else {
        continue;
      }
    }
    if (notVisitedNeighbors.empty()){
      return;
    }
    else {
      // on choisit un voisin au hasard
      uniform_int_distribution<std::size_t> dist(0, notVisitedNeighbors.size() - 1);
      Cell* randomNeigh = notVisitedNeighbors[dist(gen)];

      // on determine quel est ce voisin et on casse le mur correspondant
      if (randomNeigh->row == c.row-2) {grid[c.row-1][c.col].valeur = 0;}
      if (randomNeigh->col == c.col+2) {grid[c.row][c.col+1].valeur = 0;}
      if (randomNeigh->row == c.row+2) {grid[c.row+1][c.col].valeur = 0;}
      if (randomNeigh->col == c.col-2) {grid[c.row][c.col-1].valeur = 0;}

      // on passe au voisin suivant
      //cout << "row : " << randomNeigh->row << endl;
      //cout << "col : " << randomNeigh->col << endl;
      generateLabyrinth(*randomNeigh);
    }
  }
}
