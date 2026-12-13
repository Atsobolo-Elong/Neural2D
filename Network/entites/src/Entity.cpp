#include "F:/projet_le_noel_sanglant/Neural2D/Network/entites/include/Entity.h"

#include "F:/projet_le_noel_sanglant/Neural2D/Network/entites/include/utils.h"

// CONSTRUCTEUR
voiture::voiture()
    : name("pilote"),
      position{200.0f, 200.0f},
      size{300.0f, 300.0f},
      tex()
{
}

// DESTRUCTEUR
voiture::~voiture() = default;

// GETTERS
std::string voiture::getName() const {
    return name;
}

Vector2D voiture::getPosition() const {
    return position;
}

Vector2D voiture::getSize() const {
    return size;
}

// SETTERS
void voiture::setName(const std::string& newName) {
    name = newName;
}

void voiture::setPosition(Vector2D newPosition) {
    position = newPosition;
}

void voiture::setSize(Vector2D newSize) {
    size = newSize;
}