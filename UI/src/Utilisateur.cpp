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
#include <cstdio>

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

// Port utilise par le serveur et les clients.
static constexpr uint16 PORT_JEU = 7777;

/*/ ── Contrat réseau (inchangé) ────────────────────────────────────────────────
static constexpr uint16 PORT_JEU     = 7777;
static constexpr float  MONDE_MIN    = -500.f;
static constexpr float  MONDE_MAX    =  500.f;
static constexpr float  PRECISION_CM = 0.01f;
const float dt = 1.0f/60.0f;
bool entreeValidee = false;*/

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

    // Etat reseau conserve dans l'objet Utilisateur.
    NkConnectionManager serveur, client;
    bool serveurActif = false, connecte = false, testLocal = false;
    bool gauche = false, droite = false, acceleration = false;
    int pas = 0;
    char ipHote[16] = "127.0.0.1";
    Snapshot snap{};
    Entrees mesEntrees{0.f, 0.f, 0.f};
};

Utilisateur::Utilisateur() : d(std::make_unique<Donnees>()) {}
Utilisateur::~Utilisateur() { fermer(); }

/*/ ── État application ─────────────────────────────────────────────────────
    NkConnectionManager serveur, client;
    bool serveurActif = false, connecte = false, testLocal = false;
    char ipHote[16] = "127.0.0.1";                  // tampon du champ InputText
    Snapshot snap{};
    Entrees  mesEntrees{0.f, 1.f};
    bool gauche = false, droite = false;
    int  pas = 0;
    char ligneEtat[128] = "Choisissez un role.";    // bandeau d'état du menu*/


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
    } else if (auto* kp = ev->As<NkKeyPressEvent>()) {
        switch (kp->GetKey()) {
            case NkKey::NK_LEFT:  ui.input.SetKey(NkGuiKey::Left, true);  d->gauche = true; break;
            case NkKey::NK_RIGHT: ui.input.SetKey(NkGuiKey::Right, true); d->droite = true; break;
            case NkKey::NK_BACK: ui.input.SetKey(NkGuiKey::Backspace, true); break;
            case NkKey::NK_DELETE: ui.input.SetKey(NkGuiKey::Delete, true); break;
            case NkKey::NK_ENTER: ui.input.SetKey(NkGuiKey::Enter, true); break;
            case NkKey::NK_ESCAPE: ui.input.SetKey(NkGuiKey::Escape, true); break;
            case NkKey::NK_HOME: ui.input.SetKey(NkGuiKey::Home, true); break;
            case NkKey::NK_END: ui.input.SetKey(NkGuiKey::End, true); break;
            case NkKey::NK_UP: ui.input.SetKey(NkGuiKey::Up, true); break;
            case NkKey::NK_DOWN: ui.input.SetKey(NkGuiKey::Down, true); break;
            case NkKey::NK_W: d->acceleration = true; break;
            default: break;
        }
    } else if (auto* kr = ev->As<NkKeyReleaseEvent>()) {
        switch (kr->GetKey()) {
            case NkKey::NK_LEFT:  ui.input.SetKey(NkGuiKey::Left, false);  d->gauche = false; break;
            case NkKey::NK_RIGHT: ui.input.SetKey(NkGuiKey::Right, false); d->droite = false; break;
            case NkKey::NK_BACK: ui.input.SetKey(NkGuiKey::Backspace, false); break;
            case NkKey::NK_DELETE: ui.input.SetKey(NkGuiKey::Delete, false); break;
            case NkKey::NK_ENTER: ui.input.SetKey(NkGuiKey::Enter, false); break;
            case NkKey::NK_ESCAPE: ui.input.SetKey(NkGuiKey::Escape, false); break;
            case NkKey::NK_HOME: ui.input.SetKey(NkGuiKey::Home, false); break;
            case NkKey::NK_END: ui.input.SetKey(NkGuiKey::End, false); break;
            case NkKey::NK_UP: ui.input.SetKey(NkGuiKey::Up, false); break;
            case NkKey::NK_DOWN: ui.input.SetKey(NkGuiKey::Down, false); break;
            case NkKey::NK_W: d->acceleration = false; break;
            default: break;
        }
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
            NkNetResult r = d->serveur.StartServer(PORT_JEU, 1);
            if (r == NkNetResult::NK_NET_OK) {
                d->serveurActif = true;
                d->testLocal = false;
                d->scene = Scene::Jeu;
                logger.Info("[SERVEUR] ecoute sur le port {0}", (uint32)PORT_JEU);
            } else {
                logger.Error("[SERVEUR] StartServer: {0}", NkNetResultStr(r));
                std::snprintf(d->ligneEtat, sizeof(d->ligneEtat),
                              "Erreur serveur : %s", NkNetResultStr(r));
            }

        }
        if (Button(ui, "Rejoindre une partie##btn-join")) {
            scene = Scene::Rejoindre;
        }
       if (Button(ui, "Test local (serveur + client dans ce programme)")) {
    NkNetResult rs = d->serveur.StartServer(PORT_JEU, 1);

    if (rs == NkNetResult::NK_NET_OK) {
        d->client.onPeerConnected = [this](NkPeerId) {
            d->connecte = true;
        };

        NkNetResult rc = d->client.Connect(NkAddress::Loopback(PORT_JEU));

        if (rc == NkNetResult::NK_NET_OK) {
            d->serveurActif = true;
            d->testLocal = true;
            d->scene = Scene::Jeu;
        } else {
            logger.Error("[CLIENT] Connect local: {0}", NkNetResultStr(rc));
            d->serveur.DisconnectAll("Echec du test local");
            d->serveur.Shutdown();
        }
    } else {
        logger.Error("[SERVEUR] StartServer local: {0}", NkNetResultStr(rs));
    }
}
        Spacer(ui, 0.f, 16.f);
        Text(ui, d->ligneEtat);
    } else if (scene == Scene::Rejoindre) {
        ui.BeginLayout(NkRect{350.f, 250.f, 500.f, 300.f});
        Text(ui, "REJOINDRE — adresse de l'hote");

         bool entreeValidee = InputText(ui, "IP de l'hote", d->ipHote,
                                       (int32)sizeof(d->ipHote));
        Spacer(ui, 0.f, 12.f);
        
        if (Button(ui, "Connexion##btn-connect") || entreeValidee) {
            d->client.onPeerConnected = [this](NkPeerId) { d->connecte = true; };
            NkNetResult r = d->client.Connect(NkAddress(d->ipHote, PORT_JEU));
            if (r == NkNetResult::NK_NET_OK) {
                d->testLocal = false;
                d->serveurActif = false;
                d->scene = Scene::Jeu;
                std::snprintf(d->ligneEtat, sizeof(d->ligneEtat),
                              "Connexion a %s en cours...", d->ipHote);
                logger.Info("[CLIENT] connexion a {0}:{1} en cours...",
                            d->ipHote, (uint32)PORT_JEU);
            } else {
                logger.Error("[CLIENT] Connect: {0}", NkNetResultStr(r));
                std::snprintf(d->ligneEtat, sizeof(d->ligneEtat),
                              "Echec de connexion : %s", NkNetResultStr(r));
            }
        
    }

            if (Button(ui, "Retour au menu##btn-back")) {
                d->scene = Scene::Menu;
            }

            } else if (scene == Scene::Jeu) {
                ui.BeginLayout(NkRect{20.f, 20.f, 600.f, 200.f});

                Text(ui, d->testLocal ? "TEST LOCAL — serveur et client dans ce programme"
                                    : (d->serveurActif ? "HOTE — la simulation tourne chez vous"
                                                        : "CLIENT — telecommande + ecran"));

                Text(ui, d->connecte ? "Connexion etablie" :
                                    (d->serveurActif ? "En attente d'un client" : "Connexion en cours..."));

                Text(ui, "Fleches gauche/droite : direction | W : acceleration");
            }
    ui.EndFrame();

    if (d->scene == Scene::Jeu) {
        d->mesEntrees.volant = (d->gauche ? -1.f : 0.f) +
                               (d->droite ? 1.f : 0.f);
        d->mesEntrees.accelerateur = d->acceleration ? 1.f : 0.f;

        if (d->serveurActif) {
            NkVector<NkReceiveMsg> recus;
            d->serveur.DrainAll(recus);
            for (const NkReceiveMsg& m : recus) {
                Entrees e{};
                if (LireEntrees(m.data, m.size, e)) {
                    d->snap.x2 += e.volant * 5.f * d->dt;
                    d->snap.angle2 = 270.f + e.volant * 10.f;
                    d->snap.vitesse2 = 5.f * e.accelerateur;
                }
            }

            d->snap.tempsCourse += d->dt;
            d->snap.x1 += 10.f * d->dt;
            d->snap.angle1 += 3.f * d->dt;
            if (d->snap.angle1 >= 360.f) d->snap.angle1 -= 360.f;
            d->snap.vitesse1 = 10.f;

            uint8 buf[kNkMaxPacketSize];
            uint32 taille = EcrireSnapshot(buf, sizeof(buf), d->snap);
            if (taille > 0)
                (void)d->serveur.Broadcast(buf, taille,
                    NkNetChannel::NK_NET_CHANNEL_UNRELIABLE);
        }

        if (d->connecte) {
            uint8 buf[16];
            uint32 taille = EcrireEntrees(buf, sizeof(buf), d->mesEntrees);
            if (taille > 0)
                (void)d->client.SendTo(NkPeerId::Server(), buf, taille,
                    NkNetChannel::NK_NET_CHANNEL_UNRELIABLE);

            NkVector<NkReceiveMsg> recus;
            d->client.DrainAll(recus);
            for (const NkReceiveMsg& m : recus) {
                Snapshot s{};
                if (LireSnapshot(m.data, m.size, s)) {
                    d->snap = s;
                    if (d->pas % 60 == 0) {
                        NkConnectionStats st;
                        if (d->client.GetConnectionStats(NkPeerId::Server(), st))
                            logger.Info("[CLIENT] x1={0} x2={1} | RTT={2} ms",
                                        s.x1, s.x2, (uint32)st.rttMs);
                    }
                }
            }
        }
        ++d->pas;
    }

    //
    // Windows.cpp gere Clear(), la route et Display().
    uiBackend.Submit(ui.dl, d->largeur, d->hauteur);
    uiBackend.Submit(ui.dlOverlay, d->largeur, d->hauteur);
}

Scene Utilisateur::getScene() const { return d->scene; }

void Utilisateur::fermer() {
    if (!d->actif) return;
    d->client.Shutdown();
    d->serveur.DisconnectAll("Fermeture");
    d->serveur.Shutdown();
    d->ui.Shutdown();
    d->actif = false;
    d->cible = nullptr;
}
