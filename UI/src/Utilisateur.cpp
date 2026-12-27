// ============================================================================
//  MENU RÉSEAU AVEC NKGUIDE — « Héberger une partie » / « Rejoindre une partie »
//  (NKGui + NKCanvas : interface immédiate et rendu 2D)
//
//  Machine à états : Menu → (Héberger | Rejoindre | TestLocal) → Jeu
//    - Héberger  : StartServer(7777) puis boucle hôte (simulation + snapshots)
//    - Rejoindre : saisie de l'IP (InputText) puis Connect() puis boucle client
//    - TestLocal : serveur + client dans ce processus (127.0.0.1), comme avant
//
//  BACKEND : Init() prend un NkIRenderer2D* et Submit() prend un
//  NkGuiDrawList. Les deux couches (principale et overlay) sont soumises
//  séparément après EndFrame().
//
//  Build inchangé :
//    jenga build --project Network --config Debug --toolchain msys2-clang64
//  Dans le .jenga du projet, ajoutez "NKGui" (le kit Canvas le porte déjà) :
//    nkentseudependson(["NKNetwork", "NKWindow", "NKEvent", "NKGui",
//                       "NKCanvas", "NKLogger", "NKTime"], extra_includes=["src"])
// ============================================================================

#include "NKWindow/NKWindow.h"
#include "NKEvent/NkEventSystem.h"
#include "NKEvent/NkKeyboardEvent.h"
#include "NKEvent/NkMouseEvent.h"
#include "NKEvent/NkWindowEvent.h"
#include "NKNetwork/Transport/NkSocket.h"
#include "NKNetwork/Protocol/NkBitStream.h"
#include "NKNetwork/Protocol/NkConnection.h"
#include "NKLogger/NkLog.h"

#include "NKCanvas/Renderer/Targets/NkRenderWindow.h"
#include "NKCanvas/Core/NkContextDesc.h"
#include "NKCanvas/Core/NkGraphicsApi.h"

#include "NKGui/NKGui.h"                      // ← LE framework UI du kit
#include "NKCanvas/UI/NkGuiCanvasBackend.h"   // ⚠️BACKEND : chemin à confirmer

using namespace nkentseu;
using namespace nkentseu::net;
using namespace nkentseu::nkgui;
using namespace nkentseu::renderer;


#include "C:/Users/dell/Desktop/Neural2D/UI/include/Utilisateur.h"
#include <iostream>
#include <sstream>
#include <string>

// Journal simple : remplace les appels logger du fichier initial.
namespace {
class Journal {
public:
    template<class... Args>
    void Info(const char* message, const Args&... args) { ecrire(message, args...); }
    template<class... Args>
    void Error(const char* message, const Args&... args) { ecrire(message, args...); }
private:
    template<class... Args>
    void ecrire(const char* message, const Args&... args) {
        std::string texte(message);
        unsigned index = 0;
        auto remplacer = [&](const auto& valeur) {
            std::string repere = "{" + std::to_string(index++) + "}";
            std::ostringstream flux;
            flux << valeur;
            auto position = texte.find(repere);
            if (position != std::string::npos)
                texte.replace(position, repere.size(), flux.str());
        };
        (remplacer(args), ...);
        std::cout << texte << '\n';
    }
};
Journal logger;
}

// Sérialisation des messages réseau
uint32 EcrireEntrees(uint8* b, uint32 t, const Entrees& e) {
    NkBitWriter w(b, t);
    w.WriteF32Q(e.volant, -1.f, 1.f, 0.01f);
    w.WriteF32Q(e.accelerateur, 0.f, 1.f, 0.01f);
    return w.IsOverflowed() ? 0 : w.BytesWritten();
}

bool LireEntrees(const uint8* d, uint32 t, Entrees& e) {
    NkBitReader r(d, t);
    e.volant = r.ReadF32Q(-1.f, 1.f, 0.01f);
    e.accelerateur = r.ReadF32Q(0.f, 1.f, 0.01f);
    return !r.IsOverflowed();
}

uint32 EcrireSnapshot(uint8* b, uint32 t, const Snapshot& s) {
    NkBitWriter w(b, t);
    w.WriteF32(s.tempsCourse);
    w.WriteF32Q(s.x1, MONDE_MIN, MONDE_MAX, PRECISION_CM);
    w.WriteF32Q(s.y1, MONDE_MIN, MONDE_MAX, PRECISION_CM);
    w.WriteF32Q(s.angle1, 0.f, 360.f, 0.5f);
    w.WriteF32Q(s.vitesse1, 0.f, 80.f, 0.1f);
    w.WriteF32Q(s.x2, MONDE_MIN, MONDE_MAX, PRECISION_CM);
    w.WriteF32Q(s.y2, MONDE_MIN, MONDE_MAX, PRECISION_CM);
    w.WriteF32Q(s.angle2, 0.f, 360.f, 0.5f);
    w.WriteF32Q(s.vitesse2, 0.f, 80.f, 0.1f);
    return w.IsOverflowed() ? 0 : w.BytesWritten();
}

bool LireSnapshot(const uint8* d, uint32 t, Snapshot& s) {
    NkBitReader r(d, t);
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


// ── NKGui veut des NkGuiKey ; on traduit depuis NkKey (position QWERTY).
//    Table volontairement courte : les touches d'édition utiles au menu.
static bool TraduireTouche(NkKey k, NkGuiKey& out) {
    switch (k) {
        case NkKey::NK_LEFT:      out = NkGuiKey::Left;      return true;
        case NkKey::NK_RIGHT:     out = NkGuiKey::Right;     return true;
        case NkKey::NK_UP:        out = NkGuiKey::Up;        return true;
        case NkKey::NK_DOWN:      out = NkGuiKey::Down;      return true;
        case NkKey::NK_HOME:      out = NkGuiKey::Home;      return true;
        case NkKey::NK_END:       out = NkGuiKey::End;       return true;
        case NkKey::NK_BACK:      out = NkGuiKey::Backspace; return true;
        case NkKey::NK_DELETE:    out = NkGuiKey::Delete;    return true;
        case NkKey::NK_ENTER:     out = NkGuiKey::Enter;     return true;
        case NkKey::NK_ESCAPE:    out = NkGuiKey::Escape;    return true;
        default:                                             return false;
    }
}


// Les ressources restent vivantes entre deux images.
struct Utilisateur::Donnees {
    NkGuiContext ui;
    NkGuiFont uiFont;
    NkGuiCanvasBackend uiBackend;
    NkRenderWindow* cible = nullptr; // La fenêtre appartient au programme principal.
    int largeur = 0, hauteur = 0;
    bool actif = false;
    Scene scene = Scene::Menu;
    NkConnectionManager serveur, client;
    bool serveurActif = false, connecte = false, testLocal = false;
    char ipHote[16] = "127.0.0.1";
    Snapshot snap{};
    Entrees mesEntrees{0.f, 1.f};
    bool gauche = false, droite = false;
    int pas = 0;
    float dt = 1.0f / 60.0f;
    char ligneEtat[128] = "Choisissez un role.";
};

Utilisateur::Utilisateur() : d(std::make_unique<Donnees>()) {}
Utilisateur::~Utilisateur() { fermer(); }

bool Utilisateur::initialiser(NkRenderWindow& cible, int largeur, int hauteur) {
    if (d->actif) return false;
    if (NkSocket::PlatformInit() != NkNetResult::NK_NET_OK) return false;
    auto& ui = d->ui;
    auto& uiFont = d->uiFont;
    auto& uiBackend = d->uiBackend;
    // ── NKGui : contexte, police, backend ────────────────────────────────────
    NkGuiContext ui;
    if (!ui.Init(largeur, hauteur)) {          // taille de la surface !
        logger.Error("[MENU] NKGui Init a echoue");
        NkSocket::PlatformShutdown();
        return false;
    }
    NkGuiFont uiFont;
    // La police doit être chargée AVANT le premier BeginFrame().
    // NkGuiFont expose son atlas alpha8 (pixels + dimensions + texId).
    if (!uiFont.LoadEmbedded(NkEmbeddedFontId::DroidSans, 18.f)) {
        logger.Error("[MENU] impossible de charger la police DroidSans");
        ui.Shutdown();
        NkSocket::PlatformShutdown();
        return false;
    }

    // Contrôle explicite : sans atlas valide, NKGui peut produire les commandes
    // de texte, mais le backend ne peut pas dessiner les glyphes.
    if (!uiFont.Valid() || !uiFont.pixels ||
        uiFont.atlasW <= 0 || uiFont.atlasH <= 0) {
        logger.Error("[MENU] atlas de police invalide (face/pixels/dimensions)");
        ui.Shutdown();
        NkSocket::PlatformShutdown();
        return false;
    }

    ui.font = &uiFont; // NKGui utilise cette face pour mesurer et dessiner le texte.

    // Le backend NKGui -> NKCanvas ne découvre pas automatiquement les polices.
    // Il faut lui transférer l'atlas alpha8. UploadFontGray8 le convertit en
    // texture RGBA blanche dont l'alpha correspond à la couverture des glyphes.
    if (!uiBackend.Init(cible.GetRenderer())) {
        logger.Error("[MENU] backend NKGui -> NKCanvas invalide");
        ui.Shutdown();
        NkSocket::PlatformShutdown();
        return false;
    }

    if (!uiBackend.UploadFontGray8(
            uiFont.TexId(), uiFont.pixels, uiFont.atlasW, uiFont.atlasH)) {
        logger.Error("[MENU] echec du transfert de l'atlas de police vers NKCanvas");
        ui.Shutdown();
        NkSocket::PlatformShutdown();
        return false;
    }
    uiFont.dirty = false; // atlas envoyé : aucun ré-upload nécessaire pour l'instant.


    d->cible = &cible;
    d->largeur = largeur;
    d->hauteur = hauteur;
    d->actif = true;
    d->client.onPeerConnected = [this](NkPeerId) { d->connecte = true; };
    return true;
}

void Utilisateur::gererEvenement(NkEvent* ev) {
    if (!d->actif || !ev) return;
    auto& ui = d->ui;
    auto& scene = d->scene;
    auto& serveur = d->serveur;
    auto& client = d->client;
    auto& serveurActif = d->serveurActif;
    auto& connecte = d->connecte;
    auto& testLocal = d->testLocal;
    auto& ipHote = d->ipHote;
    auto& snap = d->snap;
    auto& mesEntrees = d->mesEntrees;
    auto& gauche = d->gauche;
    auto& droite = d->droite;
    auto& pas = d->pas;
    auto& ligneEtat = d->ligneEtat;
            if (ev->Is<NkWindowCloseEvent>()) { return; }
            else if (auto* mv = ev->As<NkMouseMoveEvent>()) {
                ui.input.mousePos = NkVec2{ (float)mv->GetX(), (float)mv->GetY() };
            }
            else if (auto* mp = ev->As<NkMouseButtonPressEvent>()) {
                if (mp->GetButton() == NkMouseButton::NK_MB_LEFT)  ui.input.mouseDown[0] = true;
                if (mp->GetButton() == NkMouseButton::NK_MB_RIGHT) ui.input.mouseDown[1] = true;
            }
            else if (auto* mr = ev->As<NkMouseButtonReleaseEvent>()) {
                if (mr->GetButton() == NkMouseButton::NK_MB_LEFT)  ui.input.mouseDown[0] = false;
                if (mr->GetButton() == NkMouseButton::NK_MB_RIGHT) ui.input.mouseDown[1] = false;
            }
            else if (auto* kp = ev->As<NkKeyPressEvent>()) {
                NkGuiKey gk;
                if (TraduireTouche(kp->GetKey(), gk)) ui.input.SetKey(gk, true);
                if (kp->GetKey() == NkKey::NK_LEFT)  gauche = true;
                if (kp->GetKey() == NkKey::NK_RIGHT) droite = true;
            }
            else if (auto* kr = ev->As<NkKeyReleaseEvent>()) {
                NkGuiKey gk;
                if (TraduireTouche(kr->GetKey(), gk)) ui.input.SetKey(gk, false);
                if (kr->GetKey() == NkKey::NK_LEFT)  gauche = false;
                if (kr->GetKey() == NkKey::NK_RIGHT) droite = false;
            }
            else if (auto* txt = ev->As<NkTextInputEvent>()) {
                if (txt->IsPrintable()) ui.input.PushChar(txt->GetCodepoint());
            }
        
}

void Utilisateur::mettreAJour(float dt) {
    if (!d->actif) return;
    d->dt = dt;
    auto& ui = d->ui;
    auto& scene = d->scene;
    auto& serveur = d->serveur;
    auto& client = d->client;
    auto& serveurActif = d->serveurActif;
    auto& connecte = d->connecte;
    auto& testLocal = d->testLocal;
    auto& ipHote = d->ipHote;
    auto& snap = d->snap;
    auto& mesEntrees = d->mesEntrees;
    auto& gauche = d->gauche;
    auto& droite = d->droite;
    auto& pas = d->pas;
    auto& ligneEtat = d->ligneEtat;
    mesEntrees.volant = (gauche ? -1.f : 0.f) + (droite ? 1.f : 0.f);
        // D) RÉSEAU — selon le rôle choisi au menu ──────────────────────────
        if (scene == Scene::Jeu) {
            if (serveurActif) {                    // RÔLE HÔTE
                NkVector<NkReceiveMsg> recus;
                serveur.DrainAll(recus);
                for (const NkReceiveMsg& m : recus) {
                    Entrees e{};
                    if (LireEntrees(m.data, m.size, e)) {
                        snap.x2 += e.volant * 5.f * dt;
                        snap.angle2 = 270.f + e.volant * 10.f;
                        snap.vitesse2 = 5.f;
                    }
                }
                if (testLocal) {                   // en test local, on joue AUSSI le client
                    // Le callback est enregistré à l'initialisation.
                }
                snap.tempsCourse += dt;
                snap.x1 += 10.f * dt;
                snap.angle1 += 3.f; if (snap.angle1 >= 360.f) snap.angle1 -= 360.f;
                snap.vitesse1 = 10.f;
                uint8 buf[kNkMaxPacketSize];
                uint32 t = EcrireSnapshot(buf, sizeof(buf), snap);
                if (t > 0) (void)serveur.Broadcast(buf, t,
                            NkNetChannel::NK_NET_CHANNEL_UNRELIABLE);
            }
            if (connecte || testLocal) {           // RÔLE CLIENT
                uint8 buf[16];
                uint32 t = EcrireEntrees(buf, sizeof(buf), mesEntrees);
                (void)client.SendTo(NkPeerId::Server(), buf, t,
                                    NkNetChannel::NK_NET_CHANNEL_UNRELIABLE);
                NkVector<NkReceiveMsg> recus;
                client.DrainAll(recus);
                for (const NkReceiveMsg& m : recus) {
                    Snapshot s{};
                    if (LireSnapshot(m.data, m.size, s)) {
                        // Vrai jeu : on AFFICHE l'état reçu (interpolation à venir).
                        snap = s;
                        if (pas % 60 == 0) {
                            NkConnectionStats st;
                            if (client.GetConnectionStats(NkPeerId::Server(), st))
                                logger.Info("[CLIENT] x1={0} x2={1} | RTT={2} ms",
                                            s.x1, s.x2, (uint32)st.rttMs);
                        }
                    }
                }
            }
            // Connexion client confirmée (callback posée une fois) :
            // en mode hébergeur seul, connecte reste false : pas de client.
        }
        ++pas;


}

void Utilisateur::afficher() {
    if (!d->actif) return;
    auto& uiBackend = d->uiBackend;
    auto& ui = d->ui;
    auto& scene = d->scene;
    auto& serveur = d->serveur;
    auto& client = d->client;
    auto& serveurActif = d->serveurActif;
    auto& connecte = d->connecte;
    auto& testLocal = d->testLocal;
    auto& ipHote = d->ipHote;
    auto& snap = d->snap;
    auto& mesEntrees = d->mesEntrees;
    auto& gauche = d->gauche;
    auto& droite = d->droite;
    auto& pas = d->pas;
    auto& ligneEtat = d->ligneEtat;
    const float dt = d->dt;
        // B) UI : BeginFrame APRÈS avoir posé l'input (règle du guide NKGui).
        ui.BeginFrame(dt);

        // C) DÉCRIRE L'INTERFACE (mode immédiat : tout, chaque frame)
        if (scene == Scene::Menu) {
            // Région centrée : on pose la zone de layout, les widgets s'y
            // empilent tout seuls (auto-layout, largeur = 500 px).
            ui.BeginLayout(NkRect{ 350.f, 200.f, 500.f, 400.f });
            Text(ui, "NEURAL2D — COURSE RESEAU");
            Spacer(ui, 0.f, 20.f);
            if (Button(ui, "Heberger une partie##btn-host")) {
                NkNetResult r = serveur.StartServer(PORT_JEU, 1);
                if (r == NkNetResult::NK_NET_OK) {
                    serveurActif = true; testLocal = false;
                    scene = Scene::Jeu;
                    logger.Info("[SERVEUR] ecoute sur le port {0}", (uint32)PORT_JEU);
                } else {
                    logger.Error("[SERVEUR] StartServer: {0}", NkNetResultStr(r));
                }
            }
            if (Button(ui, "Rejoindre une partie##btn-join")) {
                scene = Scene::Rejoindre;
            }
            if (Button(ui, "Test local (serveur + client dans ce programme)")) {
                NkNetResult rs = serveur.StartServer(PORT_JEU, 1);
                NkNetResult rc = client.Connect(NkAddress::Loopback(PORT_JEU));
                if (rs == NkNetResult::NK_NET_OK && rc == NkNetResult::NK_NET_OK) {
                    serveurActif = true; testLocal = true;
                    scene = Scene::Jeu;
                }
            }
            Spacer(ui, 0.f, 16.f);
            Text(ui, ligneEtat);
            // NB : BeginLayout n'a PAS de End — la région reste posée jusqu'au
            // prochain BeginLayout (source : NkGuiContext.h, § Layout).
        }
        else if (scene == Scene::Rejoindre) {
            ui.BeginLayout(NkRect{ 350.f, 250.f, 500.f, 300.f });
            Text(ui, "REJOINDRE — adresse de l'hote");
            Spacer(ui, 0.f, 12.f);
            // InputText : le widget édite directement le tampon. Retour true
            // = la touche Entrée a été pressée dans le champ.
            bool entreeValidee = InputText(ui, "IP de l'hote", ipHote, sizeof(ipHote));
            Spacer(ui, 0.f, 12.f);
            if (Button(ui, "Connexion##btn-connect") || entreeValidee) {
                NkNetResult r = client.Connect(NkAddress(ipHote, PORT_JEU));
                if (r == NkNetResult::NK_NET_OK) {
                    testLocal = false;
                    scene = Scene::Jeu;
                    logger.Info("[CLIENT] connexion a {0}:{1} en cours...", ipHote, (uint32)PORT_JEU);
                } else {
                    logger.Error("[CLIENT] Connect: {0}", NkNetResultStr(r));
                }
            }
            if (Button(ui, "Retour au menu##btn-back")) scene = Scene::Menu;
        }
        else if (scene == Scene::Jeu) {
            ui.BeginLayout(NkRect{ 20.f, 20.f, 600.f, 200.f });
            Text(ui, testLocal ? "TEST LOCAL — serveur et client dans ce programme"
                               : (serveurActif ? "HOTE — la simulation tourne chez vous"
                                               : "CLIENT — telecommande + ecran"));
        }

        ui.EndFrame();   // finalise la draw list (+ infobulle, z-order)

    auto& cible = *d->cible;
        // E) RENDU : Clear → draw list principale → overlay → Display.
        // Les commandes géométriques et texturées de NKGui sont converties par
        // le backend en DrawVertices() sur le renderer NKCanvas.
        cible.Clear(NkColor2D{ 30, 30, 30, 255 });
        uiBackend.Submit(ui.dl, d->largeur, d->hauteur);
        uiBackend.Submit(ui.dlOverlay, d->largeur, d->hauteur);
        cible.Display();

}

Scene Utilisateur::getScene() const { return d->scene; }

void Utilisateur::fermer() {
    if (!d->actif) return;
    d->client.Shutdown();
    d->serveur.DisconnectAll("Fermeture");
    d->serveur.Shutdown();
    d->ui.Shutdown();
    NkSocket::PlatformShutdown();
    d->actif = false;
    d->cible = nullptr;
}
