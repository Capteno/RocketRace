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

		std::vector<ParticleType> particleList;
		std::string texture;
		DirectX::XMFLOAT3 particleDeviation0{}, particleDeviation1{};
		float particleVelocity = 0.0f;
		float particleSize = 0.0f, particlesPerSecond = 0.0f;
		int currentParticleCount = 0;
		float accumulatedTime = 0.0f;
		int particlesPerFrame = 0;
		DirectX::XMFLOAT3 posSpawn{};

		std::unique_ptr<ParticleRenderer> mesh;

		void EmitParticles(float);
		void UpdateParticles(float) noexcept;
		void KillParticles() noexcept;
	public:
		ParticleSystem() noexcept;
		~ParticleSystem();
		ParticleSystem(const ParticleSystem&) = delete;
		ParticleSystem& operator=(const ParticleSystem&) = delete;

		void Initialize(std::string textureFilename, DirectX::XMFLOAT3 spawnPosition, float size);
		void Frame(float frameTime);
		void Render();
	};
} // namespace RocketRace