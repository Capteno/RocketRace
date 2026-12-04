#pragma once
#include "Particle/AfficheurParticule.h"
#include "Particle/ParticleType.h"

#include <memory>
#include <string>
#include <vector>

namespace PM3D
{
    class ParticleSystem
    {
    private:

        std::vector<ParticleType> m_particleList;
        std::string m_Texture;
        float m_particleDeviationX = 0.0f, m_particleDeviationY = 0.0f, m_particleDeviationZ = 0.0f;
        DirectX::XMFLOAT3 m_particleDeviation0{}, m_particleDeviation1{};
        float m_particleVelocity = 0.0f, m_particleVelocityVariation = 0.0f;
        float m_particleSize = 0.0f, m_particlesPerSecond = 0.0f;
        int m_currentParticleCount = 0;
        float m_accumulatedTime = 0.0f;
        int m_particlesPerFrame = 0;
        DirectX::XMFLOAT3 m_posSpawn{};

        std::unique_ptr<AfficheurParticule> mesh;

        bool InitializeParticleSystem();
        void ShutdownParticleSystem() noexcept;

        bool InitializeBuffers(ID3D11Device*) noexcept;
        void ShutdownBuffers() noexcept;
        void RenderBuffers(ID3D11DeviceContext*);

        void EmitParticles(float);
        void UpdateParticles(float) noexcept;
        void KillParticles() noexcept;
        bool UpdateBuffers(ID3D11DeviceContext*) noexcept;
    public:
        ParticleSystem() noexcept;
        ~ParticleSystem();
        ParticleSystem(const ParticleSystem&) = delete;
        ParticleSystem& operator=(const ParticleSystem&) = delete;

        bool Initialize(ID3D11Device*, ID3D11DeviceContext*, std::string, DirectX::XMFLOAT3, float);
        void Shutdown() noexcept;
        bool Frame(float, ID3D11DeviceContext*);
        void Render(ID3D11DeviceContext*);

        int GetIndexCount();
    };
} // namespace PM3D
