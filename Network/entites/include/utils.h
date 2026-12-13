# pragma once // inclus le header une seule fois, permet d'eviter les definitions multiples

// brique principale et essentiel, sur laquelle reposera la mecanique du jeu
struct Vector2D {
 float x;
 float y;

float distance(const Vector2D &other) const;
Vector2D scalar(float facteur) const;
Vector2D add(const Vector2D &other ) const;
Vector2D soustract(const Vector2D &other) const;


};