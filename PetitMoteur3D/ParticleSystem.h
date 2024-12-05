#pragma once
#include "AfficheurParticule.h"
#include "GameObject/DirectXMeshObject.h"
#include "ParticleType.h"
#include <string>
using namespace PM3D;


class ParticleSystem /*: public DirectXMeshObject*/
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
    std::unique_ptr<AfficheurParticule> mesh;

    bool InitializeParticleSystem();
    void ShutdownParticleSystem();

    bool InitializeBuffers(ID3D11Device*);
    void ShutdownBuffers();
    void RenderBuffers(ID3D11DeviceContext*);

    void EmitParticles(float);
    void UpdateParticles(float);
    void KillParticles();
    bool UpdateBuffers(ID3D11DeviceContext*);
public:
    ParticleSystem();
    ParticleSystem(const ParticleSystem&);
    ~ParticleSystem();
    bool Initialize(ID3D11Device*, ID3D11DeviceContext*, std::string, XMFLOAT3, float);
    void Shutdown();
    bool Frame(float, ID3D11DeviceContext*);
    void Render(ID3D11DeviceContext*);

    int GetIndexCount();
};


