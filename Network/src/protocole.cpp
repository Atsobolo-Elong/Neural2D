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
inline uint32 EcrireSnapshot(uint8* buffer, uint32 taille, const Snapshot& s) {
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