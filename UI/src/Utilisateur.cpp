#include "C:/Users/dell/Desktop/Neural2D/UI/include/Utilisateur.h"
#include "NKEvent/NkMouseEvent.h"
#include "NKEvent/NkKeyboardEvent.h"
#include "NKEvent/NkWindowEvent.h"
#include "NKGui/NKGui.h"
#include "NKCanvas/UI/NkGuiCanvasBackend.h"
#include "NKCanvas/Core/NkContextDesc.h"
#include "NKCanvas/Renderer/Targets/NkRenderWindow.h"
#include "NKCanvas/Renderer/Core/NkRenderer2D.h"
#include <iostream>

using namespace nkentseu;
using namespace nkentseu::nkgui;
using namespace nkentseu::renderer;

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
        Button(ui, "Heberger une partie##btn-host");
        if (Button(ui, "Rejoindre une partie##btn-join")) {
            scene = Scene::Rejoindre;
        }
        Button(ui, "Test local (serveur + client dans ce programme)");
        if(Button(ui, "Entrainement##btn-join")){
            scene = Scene::Jeu;
        }
        Spacer(ui, 0.f, 16.f);
        Text(ui, d->ligneEtat);
    } else if (scene == Scene::Rejoindre) {
        ui.BeginLayout(NkRect{350.f, 250.f, 500.f, 300.f});
        Text(ui, "REJOINDRE — adresse de l'hote");
        Spacer(ui, 0.f, 12.f);
        if (Button(ui, "Retour au menu##btn-back")){
            scene = Scene::Menu;
        }
    }
    ui.EndFrame();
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
