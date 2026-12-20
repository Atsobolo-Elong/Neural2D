#pragma once
#include "NKNetwork/Protocol/NkBitStream.h"
#include "NKNetwork/Protocol/NkConnection.h"
#include "NKLogger/NkLog.h"

using namespace nkentseu;
using namespace nkentseu::net;



// Les entrées d'un joueur : 3 nombres (volant, accélérateur, frein)
struct Entrees {
    float volant;        
    float accelerateur;  
    float frein;         
};

// Le snapshot : l'état de la course à un instant donné.
struct Snapshot {
    float tempsCourse;                  // secondes écoulées
    float x1, y1, angle1, vitesse1;     // voiture de l'hôte
    float x2, y2, angle2, vitesse2;     // voiture du client
};

// Écrire un snapshot dans un paquet (octets)
inline uint32 EcrireSnapshot(uint8* buffer, uint32 taille, const Snapshot& s);

// Lire un snapshot depuis un paquet (même ordre, mêmes bornes)
inline bool LireSnapshot(const uint8* data, uint32 taille, Snapshot& s);

// Écrire / lire les entrées (3 quantifiés ≈ 3+3+2 = 8 bits au total)
inline uint32 EcrireEntrees(uint8* buffer, uint32 taille, const Entrees& e);

inline bool LireEntrees(const uint8* data, uint32 taille, Entrees& e);