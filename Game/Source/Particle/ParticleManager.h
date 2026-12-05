#pragma once

#include "Particle/ParticleSystem.h"
#include "Utils/Singleton.h"

#include <memory>
#include <vector>

namespace RocketRace
{
	class ParticleManager : public Singleton<ParticleManager>
	{
		std::vector<std::unique_ptr<ParticleSystem>> systems;
	public :
		void Init();
		void Update();
		void Render();
	};
} // namespace RocketRace
