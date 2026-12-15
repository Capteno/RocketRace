#pragma once
#include "Particle/ParticleRenderer.h"
#include "Particle/ParticleType.h"

#include <memory>
#include <string>
#include <vector>

namespace RocketRace
{
	class ParticleSystem
	{
	private:
		// Ressources (l'ordre fixe la construction et la destruction)
		std::vector<ParticleType> particleList;
		ID3D11ShaderResourceView* texture = nullptr;	// possédée par TextureManager
		std::unique_ptr<ParticleRenderer> mesh;

		// Émission
		DirectX::XMFLOAT3 posSpawn{};
		DirectX::XMFLOAT3 particleDeviation0{}, particleDeviation1{};
		float particleVelocity = 0.0f;
		float particleSize = 0.0f, particlesPerSecond = 0.0f;
		int particlesPerFrame = 0;

		// États
		int currentParticleCount = 0;
		float accumulatedTime = 0.0f;

		void EmitParticles(float);
		void UpdateParticles(float) noexcept;
		void KillParticles() noexcept;

	public:
		// ===== Cycle de vie =====
		ParticleSystem() noexcept;
		~ParticleSystem();
		ParticleSystem(const ParticleSystem&) = delete;
		ParticleSystem& operator=(const ParticleSystem&) = delete;

		void Initialize(std::string textureFilename, DirectX::XMFLOAT3 spawnPosition, float size);

		// ===== Mise à jour et rendu =====
		void Frame(float frameTime);
		void Render();
	};
} // namespace RocketRace