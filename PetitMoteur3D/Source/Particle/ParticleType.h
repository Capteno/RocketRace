#pragma once

namespace PM3D
{
    struct ParticleType
    {
        float positionX, positionY, positionZ;
        float red, green, blue;
        float velocity;
        bool active;
        int frameCount;
    };
} // namespace PM3D
