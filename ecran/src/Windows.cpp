#include "NKWindow/NKMain.h"
#include "NKWindow/NKWindow.h"

#include "NKEvent/NkEventSystem.h"
#include "NKEvent/NkWindowEvent.h"
#include "NKEvent/NkKeyboardEvent.h"

#include "NKCanvas/Core/NkContextDesc.h"
#include "NKCanvas/Core/NkGraphicsApi.h"
#include "NKCanvas/Renderer/Targets/NkRenderWindow.h"
#include "NKCanvas/Renderer/Core/NkRenderer2D.h"

#include "F:/projet_le_noel_sanglant/Neural2D/Network/entites/include/Road.h"

#include <chrono>

using namespace nkentseu;
using namespace nkentseu::renderer;

int nkmain(const NkEntryState& state)
{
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
    desc.api = NkGraphicsApi::NK_GFX_API_OPENGL;

    NkRenderWindow target(window, desc);

    if (!target.IsValid())
        return -1;

    // CREATION DE LA ROUTE
    Road road;

    // ETAT DE LA TOUCHE W
    bool accelerate = false;

    // HORLOGE POUR LE DELTA TIME
    auto previousTime = std::chrono::steady_clock::now();

    // BOUCLE PRINCIPALE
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
        }

        // MISE A JOUR DE LA ROUTE
        road.Update(deltaTime, accelerate);

        // EFFACER L'ECRAN
        target.Clear(NkColor2D{ 30, 30, 30, 255 });

        NkRenderer2D& renderer = target.GetRenderer2D();

        // DESSINER LA ROUTE
        road.Draw(renderer);

        // TA VOITURE POURRA ETRE DESSINEE ICI
        // Exemple : DessinerVoiture(renderer);

        // AFFICHER LE RESULTAT
        target.Display();
    }

    return 0;
}