#include "stdafx.h"
#include "Particle/ParticleManager.h"

#include "Core/WindowsEngine.h"
#include "Particle/ParticleSystem.h"
#include "Utils/Constants.h"
#include "Utils/util.h"

#include <memory>

using namespace DirectX;

namespace RocketRace
{
	void ParticleManager::Init() {
		auto particleSystem = std::make_unique<ParticleSystem>();
		particleSystem->Initialize(WindowsEngine::GetInstance().GetDevice()->GetD3DDevice(), WindowsEngine::GetInstance().GetDevice()->GetImmediateContext(), DataPath("Textures/Fumee2.dds"), XMFLOAT3(-20.0f, RADIUS_PLANET + 1, 0.0f), 0.5);
		systems.push_back(std::move(particleSystem));
	}
	void ParticleManager::Update() {
		if (WindowsEngine::GetInstance().GetGameState() != GameState::Game) return;
		for (auto& system : systems) {
			system->Frame(0.016f, WindowsEngine::GetInstance().GetDevice()->GetImmediateContext());
		}
	}
	void ParticleManager::Render() {
		if (WindowsEngine::GetInstance().GetGameState() != GameState::Game && WindowsEngine::GetInstance().GetGameState() != GameState::Pause) return;
		for (auto& system : systems) {
			system->Render(WindowsEngine::GetInstance().GetDevice()->GetImmediateContext());
		}
	}
} // namespace RocketRace
