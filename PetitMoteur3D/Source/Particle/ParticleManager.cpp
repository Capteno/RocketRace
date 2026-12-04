#include "stdafx.h"
#include "Particle/ParticleManager.h"

#include "Core/Moteur.h"
#include "Core/MoteurWindows.h"
#include "Particle/ParticleSystem.h"
#include "Utils/Constantes.h"

#include <memory>

using namespace DirectX;

namespace PM3D
{
	void ParticleManager::Init() {
		auto particleSystem = std::make_unique<ParticleSystem>();
		particleSystem->Initialize(MoteurWindows::GetInstance().GetDispositif()->GetD3DDevice(), MoteurWindows::GetInstance().GetDispositif()->GetImmediateContext(), "Textures/Fumee2.dds", XMFLOAT3(-20.0f, RADIUS_PLANET + 1, 0.0f), 0.5);
		systems.push_back(std::move(particleSystem));
	}
	void ParticleManager::Update() {
		if (MoteurWindows::GetInstance().GetGameState() != GAME) return;
		for (auto& system : systems) {
			system->Frame(0.016f, MoteurWindows::GetInstance().GetDispositif()->GetImmediateContext());
		}
	}
	void ParticleManager::Render() {
		if (MoteurWindows::GetInstance().GetGameState() != GAME && MoteurWindows::GetInstance().GetGameState() != PAUSE) return;
		for (auto& system : systems) {
			system->Render(MoteurWindows::GetInstance().GetDispositif()->GetImmediateContext());
		}
	}
} // namespace PM3D
