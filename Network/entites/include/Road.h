#pragma once

#include "NKCanvas/Renderer/Core/NkRenderer2D.h"

namespace nkentseu::renderer
{
    class Road
    {
    public:
        Road();

        void Update(float deltaTime, bool accelerate);
        void Draw(NkRenderer2D& renderer);

    private:
        float mScrollOffset;
        float mCurrentSpeed;

        static constexpr float ROAD_X = 200.0f;
        static constexpr float ROAD_WIDTH = 400.0f;
        static constexpr float ROAD_HEIGHT = 600.0f;

        static constexpr float LINE_WIDTH = 6.0f;
        static constexpr float LINE_HEIGHT = 30.0f;
        static constexpr float LINE_SPACING = 60.0f;

        static constexpr float NORMAL_SPEED = 70.0f;
        static constexpr float MAX_SPEED = 450.0f;
        static constexpr float ACCELERATION = 350.0f;
    };
}