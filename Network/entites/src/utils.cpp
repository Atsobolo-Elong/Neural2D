#include <math.h>
#include "F:/projet_le_noel_sanglant/Neural2D/Network/entites/include/utils.h"


float Vector2D::distance(const Vector2D &other) const {
    float dx = other.x - x;
    float dy = other.y - y;
    return sqrt(dx*dx + dy*dy);
}

Vector2D  Vector2D::scalar(float facteur) const {
    float dx = facteur*x;
    float dy = facteur*y;
    return {dx, dy};
}

Vector2D Vector2D::add(const Vector2D &other) const {
    float dx = other.x + x;
    float dy = other.y + y;
    return {dx, dy};
}

Vector2D Vector2D::soustract(const Vector2D &other) const {
    float dx = x - other.x;
    float dy = y - other.y;
    return {dx, dy};
}