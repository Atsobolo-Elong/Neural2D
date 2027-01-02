#include "NKWindow/NKMain.h"
#include "NKWindow/NKWindow.h"

#include "NKEvent/NkEventSystem.h"
#include "NKEvent/NkWindowEvent.h"
#include "NKEvent/NkKeyboardEvent.h"
#include "NKGui/NKGui.h"
#include "NKCanvas/UI/NkGuiCanvasBackend.h"
#include "NKTime/NkClock.h"

#include "NKCanvas/Core/NkContextDesc.h"
#include "NKCanvas/Core/NkGraphicsApi.h"
#include "NKCanvas/Renderer/Targets/NkRenderWindow.h"
#include "NKCanvas/Renderer/Core/NkRenderer2D.h"

// header reseau
#include "NKNetwork/Transport/NkSocket.h"
#include "NKNetwork/Protocol/NkBitStream.h"
#include "NKNetwork/Protocol/NkConnection.h"
#include "NKLogger/NkLog.h"
#include "F:/projet_le_noel_sanglant/Neural2D/Network/include/protocole.h"

#include "F:/projet_le_noel_sanglant/Neural2D/entites/include/Road.h"
#include "F:/projet_le_noel_sanglant/Neural2D/UI/include/Utilisateur.h"                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                  

#include <chrono>

using namespace nkentseu;
using namespace nkentseu::net;
using namespace nkentseu::renderer;
using namespace nkentseu::nkgui;


int nkmain(const NkEntryState& state)
{
     // ── [1] Réseau : initialisé UNE fois, ici, pour les deux rôles. ─────────
    if (NkSocket::PlatformInit() != NkNetResult::NK_NET_OK) {
        logger.Error("[MENU] PlatformInit a echoue");
        return 1;
    }

    // CREATION DE LA FENETRE
    NkWindow window;

    NkWindowConfig cfg;
    cfg.title = "Neural2D";
    cfg.width = 1200;
    cfg.height = 800;

    if (!window.Create(cfg))
        return -1;

    // INITIALISATION DU RENDERER
    NkContextDesc desc;
    desc.api = NkGraphicsApi::NK_GFX_API_DX11;

    NkRenderWindow target(window, desc);

    if (!target.IsValid())
        return -1;

    // Initialiser l'interface et le réseau
    Utilisateur utilisateur;

    if (!utilisateur.initialiser(target, 900, 400))
    {
        return 1;
    }

    // CREATION DE LA ROUTE
    Road road;

    // ETAT DE LA TOUCHE W
    bool accelerate = false;

    // HORLOGE POUR LE DELTA TIME
    auto previousTime = std::chrono::steady_clock::now();

    // BOUCLE PRINCIPALE

    const float dt = 1.0f/ 60.0f;
    while (window.IsOpen())
    {
        // CALCUL DU TEMPS ECOULE
        auto currentTime = std::chrono::steady_clock::now();

        float deltaTime =
            std::chrono::duration<float>(currentTime - previousTime).count();

        previousTime = currentTime;

        // LIMITER LES GRANDES VARIATIONS DE TEMPS
        if (deltaTime > 0.05f)
           deltaTime = 0.05f;

        // GESTION DES EVENEMENTS
        while (NkEvent* ev = NkEvents().PollEvent())
        {
            if (ev->Is<NkWindowCloseEvent>())
            {
                window.Close();
            }
            // TOUCHE ENFONCEE
            else if (auto* kp = ev->As<NkKeyPressEvent>())
            {
                if (kp->GetKey() == NkKey::NK_W)
                    accelerate = true;

                if (kp->GetKey() == NkKey::NK_ESCAPE)
                    window.Close();
            }

            // TOUCHE RELACHEE
            else if (auto* kr = ev->As<NkKeyReleaseEvent>())
            {
                if (kr->GetKey() == NkKey::NK_W)
                    accelerate = false;
            }

            utilisateur.gererEvenement(ev);
        }

        // MISE A JOUR DE LA ROUTE
        const Scene scene = utilisateur.getScene();
        if (scene == Scene::Jeu){
            road.Update(dt, accelerate);
        }

        // EFFACER L'ECRAN
        target.Clear(NkColor2D{ 30, 30, 30, 255 });

        NkRenderer2D& renderer = target.GetRenderer2D();

        // DESSINER LA ROUTE
        if (scene == Scene::Jeu){
            road.Draw(renderer);
        }

        // Mettre à jour, puis afficher l'interface
        utilisateur.mettreAJour(deltaTime);
        utilisateur.afficher();

        // TA VOITURE POURRA ETRE DESSINEE ICI
        // Exemple : DessinerVoiture(renderer);

        // AFFICHER LE RESULTAT
        target.Display();
    }

    // Fermer l'interface avant de détruire la cible
        utilisateur.fermer();
         NkSocket::PlatformShutdown();

    return 0;
}