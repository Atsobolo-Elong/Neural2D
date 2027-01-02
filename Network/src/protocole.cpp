#include "F:/projet_le_noel_sanglant/Neural2D/Network/include/protocole.h"
#include "NKNetwork/Protocol/NkBitStream.h"
#include "NKNetwork/Protocol/NkConnection.h"
#include "NKLogger/NkLog.h"

using namespace nkentseu;
using namespace nkentseu::net;



static constexpr uint16 PORT_JEU     = 7777;   // port de la partie
static constexpr float  MONDE_MIN    = -500.f; // bornes du monde en mètres
static constexpr float  MONDE_MAX    =  500.f;
static constexpr float  PRECISION_CM = 0.01f;  // précision : 1 cm

// --- Écrire un snapshot dans un paquet (octets) ---
uint32 EcrireSnapshot(uint8* buffer, uint32 taille, const Snapshot& s) {
    NkBitWriter w(buffer, taille);
    w.WriteF32(s.tempsCourse);
    w.WriteF32Q(s.x1,      MONDE_MIN, MONDE_MAX, PRECISION_CM);
    w.WriteF32Q(s.y1,      MONDE_MIN, MONDE_MAX, PRECISION_CM);
    w.WriteF32Q(s.angle1,  0.f, 360.f, 0.5f);   // un demi-degré suffit
    w.WriteF32Q(s.vitesse1, 0.f, 80.f, 0.1f);   // une vitesse au dixième
    w.WriteF32Q(s.x2,      MONDE_MIN, MONDE_MAX, PRECISION_CM);
    w.WriteF32Q(s.y2,      MONDE_MIN, MONDE_MAX, PRECISION_CM);
    w.WriteF32Q(s.angle2,  0.f, 360.f, 0.5f);
    w.WriteF32Q(s.vitesse2, 0.f, 80.f, 0.1f);
    return w.IsOverflowed() ? 0 : w.BytesWritten();
}
// Lire un snapshot depuis un paquet (même ordre, mêmes bornes)
bool LireSnapshot(const uint8* data, uint32 taille, Snapshot& s) {
    NkBitReader r(data, taille);
    s.tempsCourse = r.ReadF32();
    s.x1 = r.ReadF32Q(MONDE_MIN, MONDE_MAX, PRECISION_CM);
    s.y1 = r.ReadF32Q(MONDE_MIN, MONDE_MAX, PRECISION_CM);
    s.angle1 = r.ReadF32Q(0.f, 360.f, 0.5f);
    s.vitesse1 = r.ReadF32Q(0.f, 80.f, 0.1f);
    s.x2 = r.ReadF32Q(MONDE_MIN, MONDE_MAX, PRECISION_CM);
    s.y2 = r.ReadF32Q(MONDE_MIN, MONDE_MAX, PRECISION_CM);
    s.angle2 = r.ReadF32Q(0.f, 360.f, 0.5f);
    s.vitesse2 = r.ReadF32Q(0.f, 80.f, 0.1f);
    return !r.IsOverflowed();
}

// Écrire entrées (3 quantifiés ≈ 3+3+2 = 8 bits au total)
uint32 EcrireEntrees(uint8* buffer, uint32 taille, const Entrees& e) {
    NkBitWriter w(buffer, taille);
    w.WriteF32Q(e.volant, -1.f, 1.f, 0.01f);
    w.WriteF32Q(e.accelerateur, 0.f, 1.f, 0.01f);
    w.WriteF32Q(e.frein,       0.f, 1.f, 0.01f);
    return w.IsOverflowed() ? 0 : w.BytesWritten();
}

//  lire les entrées (3 quantifiés ≈ 3+3+2 = 8 bits au total)
bool LireEntrees(const uint8* data, uint32 taille, Entrees& e) {
    NkBitReader r(data, taille);
    e.volant = r.ReadF32Q(-1.f, 1.f, 0.01f);
    e.accelerateur = r.ReadF32Q(0.f, 1.f, 0.01f);
    e.frein        = r.ReadF32Q(0.f, 1.f, 0.01f);
    return !r.IsOverflowed();
    return !r.IsOverflowed();
}