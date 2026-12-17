#ifndef SPHERE_HPP
#define SPHERE_HPP
#include <cmath>
#include <algorithm>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class sphere
{
public:
    float radius;
    glm::vec2 pos{0.0f, 0.0f};
    glm::vec2 vel{0.0f, 0.0f};

    sphere(float r, int stacks, int slices, std::vector<float>& vert, std::vector<unsigned>& idx);
    void bouger(const glm::mat4& paperModel, float dt, std::vector<float>& vert, const std::vector<float>& mazeVert, const std::vector<float>& movingWall, const unsigned int& VBO2);
    void collisionsMurs(const std::vector<float>& mazeVert);
    bool checkarrivee();
    void setPosInit(std::vector<float>& vert, unsigned int VBO2){
        glm::vec2 delta{-pos.x, -pos.y};            // déplacement réel de cette frame
        for (size_t i = 0; i < vert.size(); i += 5) {
            vert[i]     += delta.x;
            vert[i + 1] += delta.y;             // z, u, v ne changent pas
        }
        pos.x = 0.0f;
        pos.y = 0.0f;
        glBindBuffer(GL_ARRAY_BUFFER, VBO2);
        glBufferSubData(GL_ARRAY_BUFFER, 0, vert.size() * sizeof(float), vert.data());
    };
};

sphere::sphere(float r, int stacks, int slices, std::vector<float>& vert, std::vector<unsigned>& idx)
{
    radius = r;
    for (int i = 0; i <= stacks; ++i) {
        float phi = glm::pi<float>() * i / stacks;           // 0 → π
        for (int j = 0; j <= slices; ++j) {
            float th = 2.0f * glm::pi<float>() * j / slices; // 0 → 2π
            vert.push_back(r * sin(phi) * cos(th));          // x
            vert.push_back(r * sin(phi) * sin(th));          // y
            vert.push_back(r * cos(phi));                    // z
            vert.push_back((float)j / slices);               // u
            vert.push_back((float)i / stacks);               // v
        }
    }
    for (int i = 0; i < stacks; ++i)
        for (int j = 0; j < slices; ++j) {
            unsigned a = i * (slices + 1) + j, b = a + slices + 1;
            idx.insert(idx.end(), {a, b, a + 1,  a + 1, b, b + 1});
        }
}

void sphere::bouger(const glm::mat4& paperModel, float dt, std::vector<float>& vert, const std::vector<float>& mazeVert, const std::vector<float>& movingWall, const unsigned int& VBO2)
{
    glm::vec2 old = pos;
    const float GRAVITY  = 9810.0f/3.0f;  // mm/s², à réduire si la balle va trop vite (essaie 3000)
    const float FRICTION = 1.0f;
    // 1. Axes de la feuille, exprimés dans le monde (colonnes 0 et 1 de la rotation)
    glm::vec3 u = glm::vec3(paperModel[0]);
    glm::vec3 w = glm::vec3(paperModel[1]);

    // 2. Gravité dans le monde (après le flip, y est vers le haut)
    glm::vec3 g(0.0f, 0.0f, -GRAVITY);

    // 3. Accélération dans la feuille : projection de g sur ses deux axes
    glm::vec2 a(glm::dot(g, u), glm::dot(g, w));

    // 4. Intégration (Euler semi-implicite) + un peu de frottement
    vel += a * dt;
    vel *= (1.0f - FRICTION * dt);
    pos += vel * dt;

    // 5. Rester sur la feuille : on rebondit sur les bords
    const float e = 0.4f;   // rebond : 0 = mou, 1 = parfait
    if (pos.x < radius)                { pos.x = radius;                vel.x = -vel.x * e; }
    if (pos.x > PAPER_WIDTH  - radius) { pos.x = PAPER_WIDTH  - radius; vel.x = -vel.x * e; }
    if (pos.y < radius)                { pos.y = radius;                vel.y = -vel.y * e; }
    if (pos.y > PAPER_HEIGHT - radius) { pos.y = PAPER_HEIGHT - radius; vel.y = -vel.y * e; }

    collisionsMurs(mazeVert);
    //collisionsMurs(movingWall);

    glm::vec2 delta = pos - old;            // déplacement réel de cette frame
    for (size_t i = 0; i < vert.size(); i += 5) {
        vert[i]     += delta.x;
        vert[i + 1] += delta.y;             // z, u, v ne changent pas
    }

    glBindBuffer(GL_ARRAY_BUFFER, VBO2);
    glBufferSubData(GL_ARRAY_BUFFER, 0, vert.size() * sizeof(float), vert.data());
}

bool sphere::checkarrivee() {
    const float cellWidth = 297.0f / 25.0f;
    const float cellHeight = 210.0f / 17.0f;

    const int arrivalRow = 15;
    const int arrivalCol = 24;

    float minX = arrivalCol * cellWidth;
    float maxX = (arrivalCol + 1) * cellWidth;

    float minY = arrivalRow * cellHeight;
    float maxY = (arrivalRow + 1) * cellHeight;

    float x = pos.x;
    float y = pos.y;

    return (x >= minX && x < maxX &&
            y >= minY && y < maxY);
}

void sphere::collisionsMurs(const std::vector<float>& mazeVert)
{
    const float e = 0.4f;

    for (size_t k = 0; k + 40 <= mazeVert.size(); k += 40) {   // 1 mur = 40 floats
        float x0 = mazeVert[k],      y0 = mazeVert[k + 1];       // sommet 0 du dessus
        float x1 = mazeVert[k + 10], y1 = mazeVert[k + 11];      // sommet 2 du dessus

        glm::vec2 closest(glm::clamp(pos.x, x0, x1), glm::clamp(pos.y, y0, y1));
        glm::vec2 d = pos - closest;
        float dist2 = glm::dot(d, d);
        if (dist2 >= radius * radius) continue;                  // pas de contact

        glm::vec2 n;
        float pen;
        if (dist2 > 1e-8f) {                                     // cas normal : centre hors du mur
            float dist = std::sqrt(dist2);
            n   = d / dist;
            pen = radius - dist;
        } else {                                                 // centre dans le mur : sortir par le côté le plus proche
            float l = pos.x - x0, r = x1 - pos.x, b = pos.y - y0, t = y1 - pos.y;
            float m = std::min(std::min(l, r), std::min(b, t));
            if      (m == l) n = {-1.0f,  0.0f};
            else if (m == r) n = { 1.0f,  0.0f};
            else if (m == b) n = { 0.0f, -1.0f};
            else             n = { 0.0f,  1.0f};
            pen = m + radius;
        }

        pos += n * pen;                                          // sortir du mur
        float vn = glm::dot(vel, n);
        if (vn < 0.0f) vel -= (1.0f + e) * vn * n;               // rebond
    }
}
#endif