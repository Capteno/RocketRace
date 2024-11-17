#pragma once

#include "GameObject/StaticMeshObject.h"
#include "GameObject/DynamicMeshObject.h"
#include "Biome.h"

class Planet
{
private :
	StaticMeshObject*	pTunnelAB = nullptr;
	StaticMeshObject*	pTunnelBA = nullptr;
	StaticMeshObject*	pSphere = nullptr;
	DynamicMeshObject*	pGravityCenter = nullptr;
	Biome* pBiomeWarm = new Biome(); // Biome A
	Biome* pBiomeCold = new Biome(); // Biome B

public:
	Planet() = default;
	~Planet() = default;

	// Getters
	StaticMeshObject*	GetTunnelAB() { return pTunnelAB; }
	StaticMeshObject*	GetTunnelBA() { return pTunnelBA; }
	StaticMeshObject*	GetSphere() { return pSphere; }
	DynamicMeshObject*	GetGravityCenter() { return pGravityCenter; }
	Biome* GetBiomeWarm() { return pBiomeWarm; }
	Biome* GetBiomeCold() { return pBiomeCold; }

	// Setters
	void SetTunnelAB(StaticMeshObject* _pTunnel) { if(_pTunnel != nullptr) pTunnelAB = _pTunnel; }
	void SetTunnelBA(StaticMeshObject* _pTunnel) { if (_pTunnel != nullptr) pTunnelBA = _pTunnel; }
	void SetSphere(StaticMeshObject* _pSphere) { if (_pSphere != nullptr) pSphere = _pSphere; }
	void SetGravityCenter(DynamicMeshObject* _pGravityCenter) { if (_pGravityCenter != nullptr) pGravityCenter = _pGravityCenter; }
	void SetBiomeWarm(Biome* _pBiome) { pBiomeWarm = _pBiome; }
	void SetBiomeCold(Biome* _pBiome) { pBiomeCold = _pBiome; }

	void Cleanup() {
		if (pTunnelAB) {
			delete pTunnelAB;
			pTunnelAB = nullptr;
		}
		if (pTunnelBA) {
			delete pTunnelBA;
			pTunnelBA = nullptr;
		}
		if (pSphere) {
			delete pSphere;
			pSphere = nullptr;
		}
		if (pGravityCenter) {
			delete pGravityCenter;
			pGravityCenter = nullptr;
		}
		if (pBiomeWarm) {
			pBiomeWarm->Cleanup();
			delete pBiomeWarm;
			pBiomeWarm = nullptr;
		}
		if (pBiomeCold) {
			pBiomeCold->Cleanup();
			delete pBiomeCold;
			pBiomeCold = nullptr;
		}
	}
};

