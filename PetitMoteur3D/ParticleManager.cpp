#include "stdafx.h"
#include "ParticleManager.h"
#include "MoteurWindows.h"


void ParticleManager::Init() {
	auto particleSystem = new ParticleSystem;
	particleSystem->Initialize(MoteurWindows::GetInstance().GetDispositif()->GetD3DDevice(), MoteurWindows::GetInstance().GetDispositif()->GetImmediateContext(), L"Textures/UneTexture.dds", XMFLOAT3(20.0f, RADIUS_PLANET + 1, 0.0f), 10);
	systems.push_back(particleSystem);
}
void ParticleManager::Update() {
	if (MoteurWindows::GetInstance().GetGameState() != GAME) return;
	for (auto& system : systems) {
		system->Frame(0.016, MoteurWindows::GetInstance().GetDispositif()->GetImmediateContext());
	}
}
void ParticleManager::Render() {
	if (MoteurWindows::GetInstance().GetGameState() != GAME) return;
	for (auto& system : systems) {
		system->Render(MoteurWindows::GetInstance().GetDispositif()->GetImmediateContext());
	}
}