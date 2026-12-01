#pragma once
#include "Particle/AfficheurParticule.h"
#include "GameObject/DirectXMeshObject.h"
#include "Particle/ParticleType.h"
#include <string>
using namespace PM3D;


class ParticleSystem : public DirectXMeshObject
{
private:

    ParticleType* m_particleList;
    std::string m_Texture;
    float m_particleDeviationX, m_particleDeviationY, m_particleDeviationZ;
    XMFLOAT3 m_particleDeviation0, m_particleDeviation1;
    float m_particleVelocity, m_particleVelocityVariation;
    float m_particleSize, m_particlesPerSecond;
    int m_currentParticleCount;
    float m_accumulatedTime;
    int m_particlesPerFrame;
    XMFLOAT3 m_posSpawn;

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
    ParticleSystem(const ParticleSystem&) noexcept;
    ~ParticleSystem();
    bool Initialize(ID3D11Device*, ID3D11DeviceContext*, std::string, XMFLOAT3, float);
    void Shutdown() noexcept;
    bool Frame(float, ID3D11DeviceContext*);
    void Render(ID3D11DeviceContext*);

    int GetIndexCount();
};


