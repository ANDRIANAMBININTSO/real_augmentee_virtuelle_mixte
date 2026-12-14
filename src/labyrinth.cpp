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
































/*
Labyrinth::Labyrinth(int rows, int columns, std::vector<Cell> grid) :  10, 5, {
  if (!Labyrinthe)
    cout << "Impossible de créer le labyrinthe" << endl;
}
*/

/*
void Labyrinth::createPolygon(const Mat& frame, const Mat& rvec, const Mat& tvec, const Mat& cameraMatrix, const Mat& distCoeffs, vector<Point3f> virtualPoints, Scalar color) {

    vector<Point2f> pixel;
    // application de la formule P_cam = R · P_obj + t avec correction de distorsion et conversion en pixels
    projectPoints(virtualPoints, rvec, tvec, cameraMatrix, distCoeffs, pixel);
    // on récupère une liste de coordonnées 2D, une par points 3D
    // il nous reste plus qu'a les dessiner
    vector<Point> pts(pixel.begin(), pixel.end());
    // on sépare en 6 face pour remplir avec fillConvexPoly correctement
    vector<vector<Point>> faces = {
        {pts[0], pts[1], pts[2], pts[3]}, // Face du fond
        {pts[4], pts[5], pts[6], pts[7]}, // Face du dessus 
        {pts[0], pts[1], pts[5], pts[4]}, // Face latérale haute 
        {pts[1], pts[2], pts[6], pts[5]}, // Face latérale droite
        {pts[2], pts[3], pts[7], pts[6]}, // Face latérale basse 
        {pts[3], pts[0], pts[4], pts[7]}  // Face latérale gauche
    };
    for (int i = 0; i < faces.size(); ++i) {
        fillConvexPoly(frame, faces[i], color);                          
    } 
}

void Labyrinth::createGrid(){
    // rows et cols sont choisis manuellement
    // on ajoute les cellules à la grille 
    for (int i=0; i<grid.size(); i++) {
      for (int j=0; j<grid[i].size(); j++) {
        
        Cell c;
        c.row = i;
        c.col = j;
        grid[i][j] = c;
      }
    }
}


std::vector<cv::Point3f> Labyrinth::drawGrid(Labyrinth lab){
  // calcul de la taille des cellules pour pouvoir les dessiner
  float colSize = lab.longueurF / cols; 
  float rowSize = lab.largeurF / rows;
  std::vector<cv::Point3f> cellWalls;

  for(const auto& c : lab.grid) {
    // pour le moment on dessine les 4 murs sans vérifier
    // mur du haut
    cellWalls.push_back({-148.5f, 106.f, 10.f});
    cellWalls.push_back({-148.5f + colSize, 106.f, 10.f});
    cellWalls.push_back({-148.5f + colSize, 100.f, 10.f});
    cellWalls.push_back({-148.5f, 100.f, 10.f});
  }
  return cellWalls;
}


void Labyrinth::drawOutline(cv::Mat virtualFrame, cv::Mat rvec, cv::Mat tvec, cv::Mat cameraMatrix, cv::Mat distCoeffs) {
  for(vector<cv::Point3f> w : outline) {
    createPolygon(virtualFrame, rvec, tvec, cameraMatrix, distCoeffs, w, cv::Scalar(255,0,0));
  }
}

void Labyrinth::drawCells(cv::Mat virtualFrame, cv::Mat rvec, cv::Mat tvec, cv::Mat cameraMatrix, cv::Mat distCoeffs){
  for(int r=0; r<grid.size(); r++) {
    for(int c=0; c<grid[r].size(); c++){
      // si les 2 murs sont true --> on doit dessiner les deux murs
      // wall 1 : droite, wall 2 : bas
      grid[r][c].walls[0] = 1;
      grid[r][c].walls[1] = 1;
      //cout << grid[r][c].walls[0] << endl;
      //cout<< grid[r][c].walls[1] << endl;
      if (grid[r][c].walls[0] && grid[r][c].walls[1]){
        vector<vector<Point3f>> listePoints {
          // mur droite
          {{ ((c+1)*colSize) - 2.5f, r*rowSize, 0.f}, 
          { ((c+1)*colSize) + 2.5f, r*rowSize, 0.f},   
          { ((c+1)*colSize) + 2.5f, (r+1)*rowSize + 2.5f, 0.f},   
          { ((c+1)*colSize) - 2.5f, (r+1)*rowSize, 0.f},

          {((c+1)*colSize) - 2.5f, r*rowSize, 10.f}, 
          {((c+1)*colSize) + 2.5f, r*rowSize, 10.f},   
          {((c+1)*colSize) + 2.5f, (r+1)*rowSize, 10.f},
          {((c+1)*colSize) - 2.5f, (r+1)*rowSize, 10.f}},

          // mur du bas        
          { {((c+1)*colSize) - 2.5f, (r+1)*rowSize - 2.5f, 0.f},   
          {((c+1)*colSize) + 2.5f, (r+1)*rowSize + 2.5f, 0.f},     
          {(c*colSize) - 2.5f, (r+1)*rowSize + 2.5f, 0.f},  
          {(c*colSize) - 2.5f, (r+1)*rowSize - 2.5f, 0.f},  

          {((c+1)*colSize) - 2.5f, (r+1)*rowSize - 2.5f, 10.f},   
          {((c+1)*colSize) + 2.5f, (r+1)*rowSize + 2.5f, 10.f},     
          {(c*colSize) - 2.5f, (r+1)*rowSize + 2.5f, 10.f},
          {(c*colSize) - 2.5f, (r+1)*rowSize - 2.5f, 10.f}}
        };
        for (vector<cv::Point3f> p : listePoints) {
          createPolygon(virtualFrame, rvec, tvec, cameraMatrix, distCoeffs, p, cv::Scalar(255,0,0));
        }
      }
    }
  }
}

vector<bool> Labyrinth::isThereAWall (Cell c) {
  vector<bool> sharedWalls;
  for (int n=0; n<c.neighbors.size(); n++){
    // si le voisin n'existe pas on skip
    if (c.neighbors[n].isNull)
      sharedWalls.push_back(-1);
    else {
      switch(n){
        case 0:
          sharedWalls.push_back(c.neighbors[n].walls[1]);
        case 1:
          sharedWalls.push_back(c.walls[0]);
        case 2:
          sharedWalls.push_back(c.walls[1]);
        case 3:
          sharedWalls.push_back(c.neighbors[n].walls[0]);
      }
      return sharedWalls;
    }
  }
}


void Labyrinth::generateLabyrinth(Cell c) {
  // ordre des voisins : haut, droite, bas, gauche
  vector<bool> sharedWalls = isThereAWall(c);
  for (int n=0; n<sharedWalls.size(); n++){ 
    // si le mur traité n'est pas cassé
    if (sharedWalls[n]) {
      // aucun murs n'est cassé, on casse le premier
      if (n==3)
        sharedWalls[0] = 0;
      else {
        generateLabyrinth(c.neighbors[n+1]);
      }
    }
    // si le mur traité est cassé, un chemin existe entre les deux cellules donc on change de neighbor
    else {
      break;
    }
  }
}
*/