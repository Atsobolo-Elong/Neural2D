#pragma once
#include "NKCanvas/Renderer/Resources/NkTexture.h"
#include "NKCanvas/Renderer/Resources/NkSprite.h"
#include "F:/projet_le_noel_sanglant/Neural2D/Network/entites/include/utils.h"
#include <string>

/*
enum class entityType {
    voiture,
    obstacle
};
*/

class voiture {
 private:
    std::string name;
    Vector2D position;
    Vector2D size;
    nkentseu::renderer::NkTexture tex;

 public :
    voiture(); // constructeur par defau
    ~voiture(); // destructeur

    //getters
    Vector2D getPosition() const;
    Vector2D getSize() const;
    std::string getName() const;

    //setters
    void setPosition(Vector2D newPosition) ;
    void setSize(Vector2D newSize) ;
    void setName(const std::string &newName) ;

};