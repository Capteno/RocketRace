#pragma once

#include <map>
#include <string>
#include "Particle/ParticleSystem.h"
#include "Render/RenderManager.h"
using namespace PM3D;
class ParticleManager
{
    ParticleManager() = default;
    ParticleManager(const ParticleManager&) = delete;
    ParticleManager& operator=(const ParticleManager&) = delete;
    std::vector<ParticleSystem*> systems;
public :
    static ParticleManager& GetInstance() noexcept {
        static ParticleManager instance;
        return instance;
    }
    void Init();
    void Update();
    void Render();
    ~ParticleManager() {
        for (auto& syst : systems) {
            syst->~ParticleSystem();
        }
    }
};

