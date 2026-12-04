#include "stdafx.h"
#include "Particle/ParticleSystem.h"

#include "GameObject/Vehicle/VehicleManager.h"
#include "Particle/AfficheurParticule.h"
#include "Particle/ParticleType.h"
#include "Utils/Constantes.h"

#include <PxPhysicsAPI.h>

#include <algorithm>
#include <cstdlib>
#include <memory>
#include <string>

using namespace DirectX;
using namespace physx;

namespace PM3D
{
    ParticleSystem::ParticleSystem() noexcept = default;

    ParticleSystem::~ParticleSystem() = default;

    bool ParticleSystem::Initialize(ID3D11Device* device, ID3D11DeviceContext* /*deviceContext*/, std::string textureFilename, XMFLOAT3 posSpawn, float size)
    {
        bool result;
        m_posSpawn = posSpawn;
        m_particleSize = size;
        m_Texture = textureFilename;
        mesh = std::make_unique<AfficheurParticule>();
        // Initialize the particle system.
        result = InitializeParticleSystem();
        if (!result)
        {
            return false;
        }

        // Create the buffers that will be used to render the particles with.
        result = InitializeBuffers(device);
        if (!result)
        {
            return false;
        }

        return true;
    }

    void ParticleSystem::Shutdown() noexcept
    {
        // Release the buffers.
        ShutdownBuffers();

        // Release the particle system.
        ShutdownParticleSystem();

        return;
    }

    bool ParticleSystem::Frame(float frameTime, ID3D11DeviceContext* deviceContext)
    {
        bool result;
        const PxTransform vehicleTransform = VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose();
        m_posSpawn = XMFLOAT3(-vehicleTransform.p.x,
            vehicleTransform.p.y,
            vehicleTransform.p.z);
        m_posSpawn.x += vehicleTransform.q.getBasisVector2().x;
        m_posSpawn.y += -vehicleTransform.q.getBasisVector2().y;
        m_posSpawn.z += -vehicleTransform.q.getBasisVector2().z;
        const float speed = VehicleManager::GetInstance().GetVehicle()->GetCurrentSpeed();
        if (VehicleManager::GetInstance().GetVehicle()->GetVehiclePX()->mEngineDriveState.engineState.rotationSpeed<=0) {
            m_particlesPerFrame = 0;
        }
        else {
            m_particlesPerFrame = (std::min)(static_cast<int>(speed / 2.0f + 1.0f), 40);
        }

        m_particleDeviationX = -vehicleTransform.q.getBasisVector0().x * 1.5f +
                               -vehicleTransform.q.getBasisVector1().x / 3.0f;
        m_particleDeviationY = vehicleTransform.q.getBasisVector0().y * 1.5f +
                               vehicleTransform.q.getBasisVector1().y / 3.0f;
        m_particleDeviationZ = vehicleTransform.q.getBasisVector0().z * 1.5f +
                               vehicleTransform.q.getBasisVector1().z / 3.0f;
        m_particleDeviation0 = XMFLOAT3(-vehicleTransform.q.getBasisVector0().x,
            vehicleTransform.q.getBasisVector0().y, 
            vehicleTransform.q.getBasisVector0().z);
        m_particleDeviation1 = XMFLOAT3(-vehicleTransform.q.getBasisVector1().x,
            vehicleTransform.q.getBasisVector1().y,
            vehicleTransform.q.getBasisVector1().z);
        // Release old particles.
        KillParticles();

        // Emit new particles.
        EmitParticles(frameTime);

        // Update the position of the particles.
        UpdateParticles(frameTime);

        // Update the dynamic vertex buffer with the new position of each particle.
        result = UpdateBuffers(deviceContext);
        if (!result)
        {
            return false;
        }

        return true;
    }

    void ParticleSystem::Render(ID3D11DeviceContext* deviceContext)
    {
        // Put the vertex and index buffers on the graphics pipeline to prepare them for drawing.
        RenderBuffers(deviceContext);

        return;
    }

    bool ParticleSystem::InitializeParticleSystem()
    {
        // Set the random deviation of where the particles can be located when emitted.
        m_particleDeviationX = m_particleSize*2;
        m_particleDeviationY = m_particleSize /5;
        m_particleDeviationZ = m_particleSize * 2;

        // Set the speed and speed variation of particles.
        m_particleVelocity = 0.0f;
        m_particleVelocityVariation = 0.0f;

        // Set the physical size of the particles.
        //m_particleSize = 0.2f;

        // Set the number of particles to emit per second.
        m_particlesPerSecond = 120.0f;

        // Set the number of particles to emit per frame.
        m_particlesPerFrame = 2;

        // Create the particle list (value-initialized: every particle starts inactive).
        m_particleList.assign(MAX_PARTICLES, ParticleType{});
        // Initialize the current particle count to zero since none are emitted yet.
        m_currentParticleCount = 0;

        // Clear the initial accumulated time for the particle per second emission rate.
        m_accumulatedTime = 0.0f;

        return true;
    }

    void ParticleSystem::ShutdownParticleSystem() noexcept
    {
        m_particleList.clear();
    }

    bool ParticleSystem::InitializeBuffers(ID3D11Device* /*device*/) noexcept
    {
        //unsigned long* indices;
        //int i;
        //D3D11_BUFFER_DESC vertexBufferDesc, indexBufferDesc;
        //D3D11_SUBRESOURCE_DATA vertexData, indexData;
        //HRESULT result;

        //// Set the maximum number of vertices in the vertex array.
        //m_vertexCount = m_maxParticles * 6;

        //// Set the maximum number of indices in the index array.
        //m_indexCount = m_vertexCount;

        //// Create the vertex array for the particles that will be rendered.
        //m_vertices = new VertexType[m_vertexCount];

        //// Create the index array.
        //indices = new unsigned long[m_indexCount];

        //// Initialize vertex array to zeros at first.
        //memset(m_vertices, 0, (sizeof(VertexType) * m_vertexCount));

        //// Initialize the index array.
        //for (i = 0; i < m_indexCount; i++)
        //{
        //    indices[i] = i;
        //}
        //// Set up the description of the dynamic vertex buffer.
        //vertexBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
        //vertexBufferDesc.ByteWidth = sizeof(VertexType) * m_vertexCount;
        //vertexBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        //vertexBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        //vertexBufferDesc.MiscFlags = 0;
        //vertexBufferDesc.StructureByteStride = 0;

        //// Give the subresource structure a pointer to the vertex data.
        //vertexData.pSysMem = m_vertices;
        //vertexData.SysMemPitch = 0;
        //vertexData.SysMemSlicePitch = 0;

        //// Now finally create the vertex buffer.
        //result = device->CreateBuffer(&vertexBufferDesc, &vertexData, &m_vertexBuffer);
        //if (FAILED(result))
        //{
        //    return false;
        //}
        //// Set up the description of the static index buffer.
        //indexBufferDesc.Usage = D3D11_USAGE_DEFAULT;
        //indexBufferDesc.ByteWidth = sizeof(unsigned long) * m_indexCount;
        //indexBufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
        //indexBufferDesc.CPUAccessFlags = 0;
        //indexBufferDesc.MiscFlags = 0;
        //indexBufferDesc.StructureByteStride = 0;

        //// Give the subresource structure a pointer to the index data.
        //indexData.pSysMem = indices;
        //indexData.SysMemPitch = 0;
        //indexData.SysMemSlicePitch = 0;

        //// Create the index buffer.
        //result = device->CreateBuffer(&indexBufferDesc, &indexData, &m_indexBuffer);
        //if (FAILED(result))
        //{
        //    return false;
        //}

        //// Release just the index array since it is no longer needed.
        //delete[] indices;
        //indices = 0;

        return true;
    }

    void ParticleSystem::ShutdownBuffers() noexcept
    {
        //// Release the index buffer.
        //if (m_indexBuffer)
        //{
        //    m_indexBuffer->Release();
        //    m_indexBuffer = 0;
        //}

        //// Release the vertex buffer.
        //if (m_vertexBuffer)
        //{
        //    m_vertexBuffer->Release();
        //    m_vertexBuffer = 0;
        //}

        //// Release the vertices.
        /*if (m_vertices)
        {
            delete[] m_vertices;
            m_vertices = 0;
        }*/

        return;
    }

    void ParticleSystem::RenderBuffers(ID3D11DeviceContext* /*deviceContext*/)
    {
        //unsigned int stride;
        //unsigned int offset;

        //// Set vertex buffer stride and offset.
        //stride = sizeof(VertexType);
        //offset = 0;

        //// Set the vertex buffer to active in the input assembler so it can be rendered.
        //deviceContext->IASetVertexBuffers(0, 1, &m_vertexBuffer, &stride, &offset);

        //// Set the index buffer to active in the input assembler so it can be rendered.
        //deviceContext->IASetIndexBuffer(m_indexBuffer, DXGI_FORMAT_R32_UINT, 0);

        //// Set the type of primitive that should be rendered from this vertex buffer.
        //deviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        //mesh->UpdateBuffers(m_particleList, m_currentParticleCount, m_particleSize);
        mesh->Draw();
        return;
    }

    void ParticleSystem::EmitParticles(float frameTime)
    {
        bool emitParticle, found;
        float positionX, positionY, positionZ, velocity, red, green, blue;
        int index, i, j;

        // Increment the frame time.
        m_accumulatedTime += frameTime;

        // Set emit particle to false for now.
        emitParticle = false;

        // Check if it is time to emit a new particle or not.
        if (m_accumulatedTime > (1.0f / m_particlesPerSecond))
        {
            m_accumulatedTime = 0.0f;
            emitParticle = true;
        }
        int n = 0;
        // If there are particles to emit then emit one per frame.
        while ((emitParticle == true) && (m_currentParticleCount < (MAX_PARTICLES - 1)) && n< m_particlesPerFrame)
        {
            m_currentParticleCount++;
            n++;

            const float deviation0 = (static_cast<float>(rand()) / RAND_MAX - 0.5f) ;
            const float deviation1 = (static_cast<float>(rand()) / RAND_MAX - 0.5f) / 3.0f;

            positionX = m_posSpawn.x + deviation0 * m_particleDeviation0.x + deviation1 * m_particleDeviation1.x;
            positionY = m_posSpawn.y + deviation0 * m_particleDeviation0.y + deviation1 * m_particleDeviation1.y;
            positionZ = m_posSpawn.z + deviation0 * m_particleDeviation0.z + deviation1 * m_particleDeviation1.z;

            // Now generate the randomized particle properties.
            //positionX = m_posSpawn.x+ (((float)rand() - (float)rand()) / RAND_MAX) * m_particleDeviationX;
            //positionY = m_posSpawn.y + (((float)rand() - (float)rand()) / RAND_MAX) * m_particleDeviationY;
            //positionZ = m_posSpawn.z + (((float)rand() - (float)rand()) / RAND_MAX) * m_particleDeviationZ;

            velocity = m_particleVelocity ;

            red = 0;
            green =0;
            blue = 0;

            // Now since the particles need to be rendered from back to front for blending we have to sort the particle array.
            // We will sort using Z depth so we need to find where in the list the particle should be inserted.
            index = 0;
            found = false;
            while (!found)
            {
                if ((m_particleList[index].active == false) || (m_particleList[index].positionZ < positionZ))
                {
                    found = true;
                }
                else
                {
                    index++;
                }
            }

            // Now that we know the location to insert into we need to copy the array over by one position from the index to make room for the new particle.
            i = m_currentParticleCount;
            j = i - 1;

            while (i != index)
            {
                m_particleList[i].positionX = m_particleList[j].positionX;
                m_particleList[i].positionY = m_particleList[j].positionY;
                m_particleList[i].positionZ = m_particleList[j].positionZ;
                m_particleList[i].red = m_particleList[j].red;
                m_particleList[i].green = m_particleList[j].green;
                m_particleList[i].blue = m_particleList[j].blue;
                m_particleList[i].velocity = m_particleList[j].velocity;
                m_particleList[i].active = m_particleList[j].active;
                m_particleList[i].frameCount = m_particleList[j].frameCount;
                i--;
                j--;
            }

            // Now insert it into the particle array in the correct depth order.
            m_particleList[index].positionX = positionX;
            m_particleList[index].positionY = positionY;
            m_particleList[index].positionZ = positionZ;
            m_particleList[index].red = red;
            m_particleList[index].green = green;
            m_particleList[index].blue = blue;
            m_particleList[index].velocity = velocity;
            m_particleList[index].active = true;
            m_particleList[index].frameCount = 0;
        }
        mesh->ClearSprites();
        for (int k = 0; k < m_currentParticleCount; k++) {
            if(m_particleList[k].active)
                mesh->AjouterPanneau(m_Texture, XMFLOAT3(m_particleList[k].positionX, m_particleList[k].positionY, m_particleList[k].positionZ), m_particleSize, m_particleSize);
        }
        return;
    }
    void ParticleSystem::UpdateParticles(float frameTime) noexcept
    {
        int i;

        // Each frame we update all the particles by making them move downwards using their position, velocity, and the frame time.
        for (i = 0; i < m_currentParticleCount; i++)
        {
            m_particleList[i].positionY = m_particleList[i].positionY - (m_particleList[i].velocity * frameTime);
        }

        return;
    }
    void ParticleSystem::KillParticles() noexcept
    {
        int i, j;

        // Kill all the particles that have gone below a certain height range.
        for (i = 0; i < MAX_PARTICLES; i++)
        {
            m_particleList[i].frameCount++;
            if ((m_particleList[i].active == true) && 
                (m_particleList[i].frameCount >=30 || 
                    XMVectorGetX(XMVector3Length(XMVectorSet(m_particleList[i].positionX, m_particleList[i].positionY, m_particleList[i].positionZ, 1) - XMLoadFloat3(&m_posSpawn))) > 1))
            {
                m_particleList[i].active = false;
                m_currentParticleCount--;

                // Now shift all the live particles back up the array to erase the destroyed particle and keep the array sorted correctly.
                for (j = i; j < MAX_PARTICLES - 1; j++)
                {
                    m_particleList[j].positionX = m_particleList[j + 1].positionX;
                    m_particleList[j].positionY = m_particleList[j + 1].positionY;
                    m_particleList[j].positionZ = m_particleList[j + 1].positionZ;
                    m_particleList[j].red = m_particleList[j + 1].red;
                    m_particleList[j].green = m_particleList[j + 1].green;
                    m_particleList[j].blue = m_particleList[j + 1].blue;
                    m_particleList[j].velocity = m_particleList[j + 1].velocity;
                    m_particleList[j].active = m_particleList[j + 1].active;
                }
            }
        }

        return;
    }

    bool ParticleSystem::UpdateBuffers(ID3D11DeviceContext* /*deviceContext*/) noexcept
    {
        //int index, i;
        //HRESULT result;
        //D3D11_MAPPED_SUBRESOURCE mappedResource;
        //VertexType* verticesPtr;

        //// Initialize vertex array to zeros at first.
        //memset(m_vertices, 0, (sizeof(VertexType) * m_vertexCount));

        //// Now build the vertex array from the particle list array.  Each particle is a quad made out of two triangles.
        //index = 0;

        //for (i = 0; i < m_currentParticleCount; i++)
        //{
        //    // Bottom left.
        //    m_vertices[index].position = XMFLOAT3(m_particleList[i].positionX - m_particleSize, m_particleList[i].positionY - m_particleSize, m_particleList[i].positionZ);
        //    m_vertices[index].texture = XMFLOAT2(0.0f, 1.0f);
        //    m_vertices[index].color = XMFLOAT4(m_particleList[i].red, m_particleList[i].green, m_particleList[i].blue, 1.0f);
        //    index++;

        //    // Top left.
        //    m_vertices[index].position = XMFLOAT3(m_particleList[i].positionX - m_particleSize, m_particleList[i].positionY + m_particleSize, m_particleList[i].positionZ);
        //    m_vertices[index].texture = XMFLOAT2(0.0f, 0.0f);
        //    m_vertices[index].color = XMFLOAT4(m_particleList[i].red, m_particleList[i].green, m_particleList[i].blue, 1.0f);
        //    index++;

        //    // Bottom right.
        //    m_vertices[index].position = XMFLOAT3(m_particleList[i].positionX + m_particleSize, m_particleList[i].positionY - m_particleSize, m_particleList[i].positionZ);
        //    m_vertices[index].texture = XMFLOAT2(1.0f, 1.0f);
        //    m_vertices[index].color = XMFLOAT4(m_particleList[i].red, m_particleList[i].green, m_particleList[i].blue, 1.0f);
        //    index++;

        //    // Bottom right.
        //    m_vertices[index].position = XMFLOAT3(m_particleList[i].positionX + m_particleSize, m_particleList[i].positionY - m_particleSize, m_particleList[i].positionZ);
        //    m_vertices[index].texture = XMFLOAT2(1.0f, 1.0f);
        //    m_vertices[index].color = XMFLOAT4(m_particleList[i].red, m_particleList[i].green, m_particleList[i].blue, 1.0f);
        //    index++;

        //    // Top left.
        //    m_vertices[index].position = XMFLOAT3(m_particleList[i].positionX - m_particleSize, m_particleList[i].positionY + m_particleSize, m_particleList[i].positionZ);
        //    m_vertices[index].texture = XMFLOAT2(0.0f, 0.0f);
        //    m_vertices[index].color = XMFLOAT4(m_particleList[i].red, m_particleList[i].green, m_particleList[i].blue, 1.0f);
        //    index++;

        //    // Top right.
        //    m_vertices[index].position = XMFLOAT3(m_particleList[i].positionX + m_particleSize, m_particleList[i].positionY + m_particleSize, m_particleList[i].positionZ);
        //    m_vertices[index].texture = XMFLOAT2(1.0f, 0.0f);
        //    m_vertices[index].color = XMFLOAT4(m_particleList[i].red, m_particleList[i].green, m_particleList[i].blue, 1.0f);
        //    index++;
        //}

        //// Lock the vertex buffer.
        //result = deviceContext->Map(m_vertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
        //if (FAILED(result))
        //{
        //    return false;
        //}

        //// Get a pointer to the data in the vertex buffer.
        //verticesPtr = (VertexType*)mappedResource.pData;

        //// Copy the data into the vertex buffer.
        //memcpy(verticesPtr, (void*)m_vertices, (sizeof(VertexType) * m_vertexCount));

        //// Unlock the vertex buffer.
        //deviceContext->Unmap(m_vertexBuffer, 0);

        return true;
    }
} // namespace PM3D
