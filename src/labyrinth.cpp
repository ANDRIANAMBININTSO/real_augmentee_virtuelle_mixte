#include "labyrinth.hpp"
#include <GLFW/glfw3.h>
#include <iostream>
#include <opencv2/calib3d.hpp>
#include <algorithm>

#include "detection.hpp"
#include "video.hpp"
#include "labyrinth.hpp"

#include <random>

using namespace cv;
using namespace std;



int NUMBER_OF_MOVING_WALLS = 10;


Cell& Labyrinth::getFirstCell() {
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
  // sortie
  grid[ROW-2][COL-1].valeur = 0;
}

void Labyrinth::printGrid(vector<float>& WALL, vector<float>& MOVING_WALL, vector<unsigned int>& indices){
    for (int r=0; r<ROW; r++) {
      for (int c=0; c<COL; c++){
        // si c'est un mur qui bouge, pas la peine de le dessiner !
        if (grid[r][c].isMoving){
          MOVING_WALL.insert(MOVING_WALL.end(),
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
        }
        else {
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

bool Labyrinth::isNeighbor(Cell& c1, Cell& c2){
  bool isNeighbor = false;
  for (int i=0; i<c1.neighbors.size(); i++) {
    if (c1.neighbors[i] == &c2){
      isNeighbor = true;
      break;
    } 
  }
  return isNeighbor;
}



bool Labyrinth::isAValidWall(Cell& c, movingWall& mw) {
  bool valid = false;

  // si c'est un mur mais pas un contour et que au moins un de ses voisins peut bouger (--> valeur = 0)
  if (c.valeur == 1 && c.row<ROW-1 && c.col<COL-1 && c.row>0 && c.col>0) {
      if (grid[c.row-1][c.col].valeur == 0) {
        mw.end_row = c.row-1;
        mw.end_col = c.col;
        valid = true;
      } 
      else if (grid[c.row][c.col+1].valeur == 0) {
        mw.end_row = c.row;
        mw.end_col = c.col+1; 
        valid = true; 
      } 
      else if (grid[c.row+1][c.col].valeur == 0) {
        mw.end_row = c.row+1;
        mw.end_col = c.col;  
        valid = true;
      } 
      else if(grid[c.row][c.col-1].valeur == 0){
        mw.end_row = c.row;
        mw.end_col = c.col-1; 
        valid = true; 
      }
      mw.start_row = c.row;
      mw.start_col = c.col;  
      valid = true;
  }
  return valid;
}


vector<float> Labyrinth::calculatePixelPos(float r, float c){
  float y = r*ROW_SIZE_GOOD;
  float x = c*COL_SIZE_GOOD;
  return {x,y};

}

const vector<movingWall>& Labyrinth::getMovingWalls() {
  return movingWalls;
}


void Labyrinth::determineMovingWalls() {
  vector<movingWall> validWalls;
  vector<movingWall> finalWalls;
  random_device rd;
  mt19937 gen(rd());
  movingWall mw;

  // on met dans une liste les murs valides (qui peuvent bouger)
  for (int r=0; r<ROW; r++) {
    for (int c=0; c<COL; c++){
      if(isAValidWall(grid[r][c], mw)) {
        validWalls.push_back(mw);
      }
    }
  }

  if (validWalls.empty()) {
    cout << "ERROR : la liste de murs valides est vide" << endl;
    return;
  }
  // on en choisit quelques uns aleatoirement
  // tirage sans remise
  int N = min<int>(NUMBER_OF_MOVING_WALLS, validWalls.size());
  // on melange
  shuffle(validWalls.begin(), validWalls.end(), gen);
  for (int i=0; i<N; i++) { 
    finalWalls.push_back(validWalls[i]);
  }
  // maintenant on veut la position en PIXEL
  // est ce qu'on verifie que 2 randomWall ne sont pas voisins ? 

  //pour chaque moving wall, on calcule le psotion de depart et d'arrivee en pixel
  for (int i=0; i<finalWalls.size(); i++) {
    grid[finalWalls[i].start_row][finalWalls[i].start_col].isMoving = true;
    movingWall wall = finalWalls[i];
    wall.startPos = calculatePixelPos(wall.start_row, wall.start_col);
    wall.endPos = calculatePixelPos(wall.end_row, wall.end_col);

    //on ajoute au vector de movingWall (struct)
    movingWalls.push_back(wall);
  }
  
}

