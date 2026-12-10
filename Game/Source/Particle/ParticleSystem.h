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
		float particleDeviationX = 0.0f, particleDeviationY = 0.0f, particleDeviationZ = 0.0f;
		DirectX::XMFLOAT3 particleDeviation0{}, particleDeviation1{};
		float particleVelocity = 0.0f, particleVelocityVariation = 0.0f;
		float particleSize = 0.0f, particlesPerSecond = 0.0f;
		int currentParticleCount = 0;
		float accumulatedTime = 0.0f;
		int particlesPerFrame = 0;
		DirectX::XMFLOAT3 posSpawn{};

		std::unique_ptr<ParticleRenderer> mesh;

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
} // namespace RocketRace
