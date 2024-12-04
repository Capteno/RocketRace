#pragma once
#include "AfficheurParticule.h"
#include "GameObject/DirectXMeshObject.h"
#include <chrono>
using namespace PM3D;

class ParticleSystem : public DirectXMeshObject
{
private:
    struct VertexType
    {
        XMFLOAT3 position;
        XMFLOAT2 texture;
        XMFLOAT4 color;
    };
    struct ParticleType
    {
        float positionX, positionY, positionZ;
        float red, green, blue;
        float velocity;
        bool active;
        int frameCount;
    };

    ParticleType* m_particleList;
    Texture* m_Texture;
    VertexType* m_vertices;
    ID3D11Buffer* m_vertexBuffer, * m_indexBuffer;
    int m_vertexCount, m_indexCount;
    float m_particleDeviationX, m_particleDeviationY, m_particleDeviationZ;
    float m_particleVelocity, m_particleVelocityVariation;
    float m_particleSize, m_particlesPerSecond;
    int m_maxParticles;
    int m_currentParticleCount;
    float m_accumulatedTime;
    XMFLOAT3 m_posSpawn;

    bool LoadTexture(ID3D11Device*, ID3D11DeviceContext*, std::wstring);
    void ReleaseTexture();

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
    bool Initialize(ID3D11Device*, ID3D11DeviceContext*, std::wstring, XMFLOAT3, int);
    void Shutdown();
    bool Frame(float, ID3D11DeviceContext*);
    void Render(ID3D11DeviceContext*);

    ID3D11ShaderResourceView* GetTexture();
    int GetIndexCount();
};


