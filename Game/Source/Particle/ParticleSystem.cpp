#include "stdafx.h"
#include "Particle/ParticleSystem.h"

#include "GameObject/Vehicle/VehicleManager.h"
#include "Particle/ParticleRenderer.h"
#include "Particle/ParticleType.h"
#include "Render/Texture/TextureManager.h"
#include "Utils/Constants.h"
#include "Utils/Random.h"

#include <PxPhysicsAPI.h>

#include <algorithm>
#include <memory>
#include <string>

using namespace DirectX;
using namespace physx;

namespace RocketRace
{
	// ==================================================================================================================================================== //
	// =================================================================== CYCLE DE VIE =================================================================== //
	// ==================================================================================================================================================== //

	ParticleSystem::ParticleSystem() noexcept = default;

	ParticleSystem::~ParticleSystem() = default;

	void ParticleSystem::Initialize(std::string textureFilename, XMFLOAT3 spawnPosition, float size)
	{
		posSpawn = spawnPosition;
		particleSize = size;
		// Résolue une fois : chaque image recrée un panneau par particule
		texture = TextureManager::GetInstance().Get(std::wstring(textureFilename.begin(), textureFilename.end()))->GetD3DTexture();
		mesh = std::make_unique<ParticleRenderer>();

		particleVelocity = 0.0f;
		particlesPerSecond = 120.0f;
		particlesPerFrame = 2;

		particleList.assign(MAX_PARTICLES, ParticleType{});	// toutes les particules démarrent inactives
		currentParticleCount = 0;
		accumulatedTime = 0.0f;
	}

	// ==================================================================================================================================================== //
	// =============================================================== MISE À JOUR ET RENDU =============================================================== //
	// ==================================================================================================================================================== //

	void ParticleSystem::Frame(float frameTime)
	{
		// ===== Point d'émission derrière le véhicule =====
		const PxTransform vehicleTransform = VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose();
		posSpawn = XMFLOAT3(-vehicleTransform.p.x, vehicleTransform.p.y, vehicleTransform.p.z);
		posSpawn.x += vehicleTransform.q.getBasisVector2().x;
		posSpawn.y += -vehicleTransform.q.getBasisVector2().y;
		posSpawn.z += -vehicleTransform.q.getBasisVector2().z;

		// ===== Débit selon la vitesse =====
		const float speed = VehicleManager::GetInstance().GetVehicle()->GetCurrentSpeed();
		if (VehicleManager::GetInstance().GetVehicle()->GetVehiclePX()->mEngineDriveState.engineState.rotationSpeed <= 0)
		{
			particlesPerFrame = 0;
		}
		else
		{
			particlesPerFrame = (std::min)(static_cast<int>(speed / 2.0f + 1.0f), 40);
		}

		// ===== Axes de dispersion =====
		particleDeviation0 = XMFLOAT3(-vehicleTransform.q.getBasisVector0().x, vehicleTransform.q.getBasisVector0().y, vehicleTransform.q.getBasisVector0().z);
		particleDeviation1 = XMFLOAT3(-vehicleTransform.q.getBasisVector1().x, vehicleTransform.q.getBasisVector1().y, vehicleTransform.q.getBasisVector1().z);

		// ===== Cycle des particules =====
		KillParticles();
		EmitParticles(frameTime);
		UpdateParticles(frameTime);
	}

	void ParticleSystem::Render()
	{
		mesh->Draw();
	}

	// ==================================================================================================================================================== //
	// ============================================================== GESTION DES PARTICULES ============================================================== //
	// ==================================================================================================================================================== //

	void ParticleSystem::EmitParticles(float frameTime)
	{
		bool isEmitting, isFound;
		float positionX, positionY, positionZ, velocity, red, green, blue;
		int index, i, j;

		accumulatedTime += frameTime;

		isEmitting = false;

		if (accumulatedTime > (1.0f / particlesPerSecond))
		{
			accumulatedTime = 0.0f;
			isEmitting = true;
		}

		int n = 0;
		while ((isEmitting == true) && (currentParticleCount < (MAX_PARTICLES - 1)) && n < particlesPerFrame)
		{
			currentParticleCount++;
			n++;

			const float deviation0 = Random::Float(-0.5f, 0.5f);
			const float deviation1 = Random::Float(-0.5f, 0.5f) / 3.0f;

			positionX = posSpawn.x + deviation0 * particleDeviation0.x + deviation1 * particleDeviation1.x;
			positionY = posSpawn.y + deviation0 * particleDeviation0.y + deviation1 * particleDeviation1.y;
			positionZ = posSpawn.z + deviation0 * particleDeviation0.z + deviation1 * particleDeviation1.z;

			velocity = particleVelocity;

			red = 0;
			green = 0;
			blue = 0;

			// Le tableau reste trié par profondeur Z (rendu de l'arrière vers l'avant pour la transparence) : chercher l'emplacement d'insertion
			index = 0;
			isFound = false;
			while (!isFound)
			{
				if ((particleList[index].isActive == false) || (particleList[index].positionZ < positionZ))
				{
					isFound = true;
				}
				else
				{
					index++;
				}
			}

			// Décaler d'une case les particules suivantes pour libérer l'emplacement
			i = currentParticleCount;
			j = i - 1;

			while (i != index)
			{
				particleList[i].positionX = particleList[j].positionX;
				particleList[i].positionY = particleList[j].positionY;
				particleList[i].positionZ = particleList[j].positionZ;
				particleList[i].red = particleList[j].red;
				particleList[i].green = particleList[j].green;
				particleList[i].blue = particleList[j].blue;
				particleList[i].velocity = particleList[j].velocity;
				particleList[i].isActive = particleList[j].isActive;
				particleList[i].frameCount = particleList[j].frameCount;
				i--;
				j--;
			}

			particleList[index].positionX = positionX;
			particleList[index].positionY = positionY;
			particleList[index].positionZ = positionZ;
			particleList[index].red = red;
			particleList[index].green = green;
			particleList[index].blue = blue;
			particleList[index].velocity = velocity;
			particleList[index].isActive = true;
			particleList[index].frameCount = 0;
		}

		mesh->ClearSprites();
		for (int k = 0; k < currentParticleCount; k++)
		{
			if (particleList[k].isActive)
			{
				mesh->AddPanel(texture, XMFLOAT3(particleList[k].positionX, particleList[k].positionY, particleList[k].positionZ), particleSize, particleSize);
			}
		}
		return;
	}

	void ParticleSystem::UpdateParticles(float frameTime) noexcept
	{
		int i;

		for (i = 0; i < currentParticleCount; i++)
		{
			particleList[i].positionY = particleList[i].positionY - (particleList[i].velocity * frameTime);
		}

		return;
	}

	void ParticleSystem::KillParticles() noexcept
	{
		int i, j;

		// Tuer les particules trop vieilles (30 frames) ou trop éloignées du point d'émission
		for (i = 0; i < MAX_PARTICLES; i++)
		{
			particleList[i].frameCount++;
			if ((particleList[i].isActive == true) && (particleList[i].frameCount >= 30 || XMVectorGetX(XMVector3Length(XMVectorSet(particleList[i].positionX, particleList[i].positionY, particleList[i].positionZ, 1) - XMLoadFloat3(&posSpawn))) > 1))
			{
				particleList[i].isActive = false;
				currentParticleCount--;

				// Remonter les particules suivantes d'une case pour garder le tableau trié
				for (j = i; j < MAX_PARTICLES - 1; j++)
				{
					particleList[j].positionX = particleList[j + 1].positionX;
					particleList[j].positionY = particleList[j + 1].positionY;
					particleList[j].positionZ = particleList[j + 1].positionZ;
					particleList[j].red = particleList[j + 1].red;
					particleList[j].green = particleList[j + 1].green;
					particleList[j].blue = particleList[j + 1].blue;
					particleList[j].velocity = particleList[j + 1].velocity;
					particleList[j].isActive = particleList[j + 1].isActive;
				}
				particleList[MAX_PARTICLES - 1].isActive = false;	// la dernière case a été recopiée vers le bas : sinon elle existe deux fois
			}
		}

		return;
	}
} // namespace RocketRace