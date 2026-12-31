#include "F:/projet_le_noel_sanglant/Neural2D/UI/include/Utilisateur.h"
#include "NKEvent/NkMouseEvent.h"
#include "NKEvent/NkKeyboardEvent.h"
#include "NKEvent/NkWindowEvent.h"
#include "NKGui/NKGui.h"
#include "NKCanvas/UI/NkGuiCanvasBackend.h"
#include "NKCanvas/Core/NkContextDesc.h"
#include "NKCanvas/Renderer/Targets/NkRenderWindow.h"
#include "NKCanvas/Renderer/Core/NkRenderer2D.h"
#include <iostream>

// header reseau
#include "NKNetwork/Transport/NkSocket.h"
#include "NKNetwork/Protocol/NkBitStream.h"
#include "NKNetwork/Protocol/NkConnection.h"
#include "NKLogger/NkLog.h"
#include "F:/projet_le_noel_sanglant/Neural2D/Network/include/protocole.h"

using namespace nkentseu;
using namespace nkentseu::net;
using namespace nkentseu::nkgui;
using namespace nkentseu::renderer;

// ── Contrat réseau (inchangé) ────────────────────────────────────────────────
static constexpr uint16 PORT_JEU     = 7777;
static constexpr float  MONDE_MIN    = -500.f;
static constexpr float  MONDE_MAX    =  500.f;
static constexpr float  PRECISION_CM = 0.01f;
const float dt = 1.0f/60.0f;
bool entreeValidee = false;

struct Utilisateur::Donnees {
    NkGuiContext ui;
    NkGuiFont uiFont;
    NkGuiCanvasBackend uiBackend;
    NkRenderWindow* cible = nullptr;
    int largeur = 0, hauteur = 0;
    bool actif = false;
    Scene scene = Scene::Menu;
    char ligneEtat[128] = "Choisissez un role.";
    float dt = 1.0f / 60.0f;
};

Utilisateur::Utilisateur() : d(std::make_unique<Donnees>()) {}
Utilisateur::~Utilisateur() { fermer(); }

// ── État application ─────────────────────────────────────────────────────
    NkConnectionManager serveur, client;
    bool serveurActif = false, connecte = false, testLocal = false;
    char ipHote[16] = "127.0.0.1";                  // tampon du champ InputText
    Snapshot snap{};
    Entrees  mesEntrees{0.f, 1.f};
    bool gauche = false, droite = false;
    int  pas = 0;
    char ligneEtat[128] = "Choisissez un role.";    // bandeau d'état du menu


bool Utilisateur::initialiser(NkRenderWindow& cible, int largeur, int hauteur) {
    if (d->actif) return false;
    auto& ui = d->ui;
    auto& uiFont = d->uiFont;
    auto& uiBackend = d->uiBackend;
    if (!ui.Init(largeur, hauteur)) return false;
    if (!uiFont.LoadEmbedded(NkEmbeddedFontId::DroidSans, 18.f)) {
        ui.Shutdown();
        return false;
    }
    if (!uiFont.Valid() || !uiFont.pixels || uiFont.atlasW <= 0 || uiFont.atlasH <= 0) {
        ui.Shutdown();
        return false;
    }
    ui.font = &uiFont;
    if (!uiBackend.Init(cible.GetRenderer())) {
        ui.Shutdown();
        return false;
    }
    if (!uiBackend.UploadFontGray8(uiFont.TexId(), uiFont.pixels, uiFont.atlasW, uiFont.atlasH)) {
        ui.Shutdown();
        return false;
    }
    uiFont.dirty = false;
    d->cible = &cible;
    d->largeur = largeur;
    d->hauteur = hauteur;
    d->actif = true;
    return true;
}

void Utilisateur::gererEvenement(NkEvent* ev) {
    if (!d->actif || !ev) return;
    auto& ui = d->ui;
    if (ev->Is<NkWindowCloseEvent>()) return;
    else if (auto* mv = ev->As<NkMouseMoveEvent>()) {
        ui.input.mousePos = NkVec2{(float)mv->GetX(), (float)mv->GetY()};
    } else if (auto* mp = ev->As<NkMouseButtonPressEvent>()) {
        if (mp->GetButton() == NkMouseButton::NK_MB_LEFT) ui.input.mouseDown[0] = true;
        if (mp->GetButton() == NkMouseButton::NK_MB_RIGHT) ui.input.mouseDown[1] = true;
    } else if (auto* mr = ev->As<NkMouseButtonReleaseEvent>()) {
        if (mr->GetButton() == NkMouseButton::NK_MB_LEFT) ui.input.mouseDown[0] = false;
        if (mr->GetButton() == NkMouseButton::NK_MB_RIGHT) ui.input.mouseDown[1] = false;
    } else if (auto* txt = ev->As<NkTextInputEvent>()) {
        if (txt->IsPrintable()) ui.input.PushChar(txt->GetCodepoint());
    }
}

void Utilisateur::mettreAJour(float dt) {
    if (!d->actif) return;
    d->dt = dt;
}

void Utilisateur::afficher() {
    if (!d->actif) return;
    auto& ui = d->ui;
    auto& uiBackend = d->uiBackend;
    auto& scene = d->scene;
    ui.BeginFrame(d->dt);
    if (scene == Scene::Menu) {
        ui.BeginLayout(NkRect{350.f, 200.f, 500.f, 400.f});
        Text(ui, "NEURAL2D — COURSE RESEAU");
        Spacer(ui, 0.f, 20.f);
        if(Button(ui, "Heberger une partie##btn-host")) {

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
        Button(ui, "Test local (serveur + client dans ce programme)");
        if(Button(ui, "Entrainement##btn-join")){
            NkNetResult rs = serveur.StartServer(PORT_JEU, 1);
                NkNetResult rc = client.Connect(NkAddress::Loopback(PORT_JEU));
                if (rs == NkNetResult::NK_NET_OK && rc == NkNetResult::NK_NET_OK) {
                    serveurActif = true; testLocal = true;
                    scene = Scene::Jeu;
                }
            scene = Scene::Jeu;
        }
        Spacer(ui, 0.f, 16.f);
        Text(ui, d->ligneEtat);
    } else if (scene == Scene::Rejoindre) {
        ui.BeginLayout(NkRect{350.f, 250.f, 500.f, 300.f});
        Text(ui, "REJOINDRE — adresse de l'hote");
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
        if (Button(ui, "Retour au menu##btn-back")){
            scene = Scene::Menu;
        }

        else if (scene == Scene::Jeu) {
            ui.BeginLayout(NkRect{ 20.f, 20.f, 600.f, 200.f });
            Text(ui, testLocal ? "TEST LOCAL — serveur et client dans ce programme"
                               : (serveurActif ? "HOTE — la simulation tourne chez vous"
                                               : "CLIENT — telecommande + ecran"));
        }
    }
    ui.EndFrame();

    // reseau-selon la fonctionnalite choisi sur la scene menu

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
                    client.onPeerConnected = [&](NkPeerId) { connecte = true; };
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

    //
    auto& cible = *d->cible;
    cible.Clear(NkColor2D{30, 30, 30, 255});
    uiBackend.Submit(ui.dl, d->largeur, d->hauteur);
    uiBackend.Submit(ui.dlOverlay, d->largeur, d->hauteur);
    cible.Display();
}

Scene Utilisateur::getScene() const { return d->scene; }

void Utilisateur::fermer() {
    if (!d->actif) return;
    d->ui.Shutdown();
    d->actif = false;
    d->cible = nullptr;
}
