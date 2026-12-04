#pragma once

#include "Particle/ParticleSystem.h"

#include <memory>
#include <vector>

namespace PM3D
{
    class ParticleManager
    {
        ParticleManager() = default;
        ParticleManager(const ParticleManager&) = delete;
        ParticleManager& operator=(const ParticleManager&) = delete;
        std::vector<std::unique_ptr<ParticleSystem>> systems;
    public :
        static ParticleManager& GetInstance() noexcept {
            static ParticleManager instance;
            return instance;
        }
        void Init();
        void Update();
        void Render();
        ~ParticleManager() = default;
    };
} // namespace PM3D
