#include "F:/projet_le_noel_sanglant/Neural2D/Network/entites/include/Road.h"

namespace nkentseu::renderer
{
    Road::Road()
        : mScrollOffset(0.0f),
          mCurrentSpeed(NORMAL_SPEED)
    {
    }

    // MET A JOUR LE DEFILEMENT DE LA ROUTE
    void Road::Update(float deltaTime, bool accelerate)
    {
        float targetSpeed = accelerate ? MAX_SPEED : NORMAL_SPEED;

        // AUGMENTER OU DIMINUER PROGRESSIVEMENT LA VITESSE
        if (mCurrentSpeed < targetSpeed)
        {
            mCurrentSpeed += ACCELERATION * deltaTime;

            if (mCurrentSpeed > targetSpeed)
                mCurrentSpeed = targetSpeed;
        }
        else if (mCurrentSpeed > targetSpeed)
        {
            mCurrentSpeed -= ACCELERATION * deltaTime;

            if (mCurrentSpeed < targetSpeed)
                mCurrentSpeed = targetSpeed;
        }

        // FAIRE DEFILER LES MARQUAGES
        mScrollOffset += mCurrentSpeed * deltaTime;

        // RECOMMENCER LE CYCLE
        if (mScrollOffset >= LINE_SPACING)
            mScrollOffset -= LINE_SPACING;
    }

    // DESSINER LA ROUTE
    void Road::Draw(NkRenderer2D& renderer)
    {
        // ASPHALTE
        renderer.DrawFilledRect(
            { ROAD_X, 0.0f, ROAD_WIDTH, ROAD_HEIGHT },
            NkColor2D{ 65, 65, 65, 255 }
        );

        // BORDURE GAUCHE
        renderer.DrawLine(
            { ROAD_X, 0.0f },
            { ROAD_X, ROAD_HEIGHT },
            NkColor2D::White,
            2.0f
        );

        // BORDURE DROITE
        renderer.DrawLine(
            { ROAD_X + ROAD_WIDTH, 0.0f },
            { ROAD_X + ROAD_WIDTH, ROAD_HEIGHT },
            NkColor2D::White,
            2.0f
        );

        // MARQUAGES CENTRAUX
        const float center = ROAD_X + ROAD_WIDTH / 2.0f;

        for (float y = -LINE_HEIGHT + mScrollOffset;
             y < ROAD_HEIGHT;
             y += LINE_SPACING)
        {
            renderer.DrawFilledRect(
                {
                    center - LINE_WIDTH / 2.0f,
                    y,
                    LINE_WIDTH,
                    LINE_HEIGHT
                },
                NkColor2D::White
            );
        }
    }
}