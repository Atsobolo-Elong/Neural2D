#pragma once

#include "NKNetwork/Protocol/NkBitStream.h"
#include <memory>

// Paramètres du contrat réseau
constexpr nkentseu::uint16 PORT_JEU = 7777;
constexpr float MONDE_MIN = -500.f;
constexpr float MONDE_MAX = 500.f;
constexpr float PRECISION_CM = 0.01f;

// Commandes envoyées par un joueur
struct Entrees {
    float volant;
    float accelerateur;
};

// État de la course transmis par le serveur
struct Snapshot {
    float tempsCourse;
    float x1, y1, angle1, vitesse1;
    float x2, y2, angle2, vitesse2;
};

// Écrans de l'application
enum class Scene { Menu, Heberger, Rejoindre, Jeu };

// Sérialisation et lecture des messages
nkentseu::uint32 EcrireEntrees(nkentseu::uint8* b, nkentseu::uint32 t, const Entrees& e);
bool LireEntrees(const nkentseu::uint8* d, nkentseu::uint32 t, Entrees& e);
nkentseu::uint32 EcrireSnapshot(nkentseu::uint8* b, nkentseu::uint32 t, const Snapshot& s);
bool LireSnapshot(const nkentseu::uint8* d, nkentseu::uint32 t, Snapshot& s);

// Interface et session réseau : la fenêtre et la boucle restent dans le programme principal.
namespace nkentseu { class NkEvent; namespace renderer { class NkRenderWindow; } }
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
