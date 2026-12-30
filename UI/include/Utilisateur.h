#pragma once

#include "NKEvent/NkEventSystem.h"
#include "NKCanvas/Renderer/Targets/NkRenderWindow.h"
#include <memory>

enum class Scene { Menu, Heberger, Rejoindre, Jeu, game };

class Utilisateur {
public:
    Utilisateur();
    ~Utilisateur();
    bool initialiser(nkentseu::renderer::NkRenderWindow& cible, int largeur, int hauteur);
    void gererEvenement(nkentseu::NkEvent* evenement);
    void mettreAJour(float dt);
    void afficher();
    void fermer();
    Scene getScene() const;
private:
    struct Donnees;
    std::unique_ptr<Donnees> d;
};
