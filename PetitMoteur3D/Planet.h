#pragma once

#include "StaticMeshObject.h"
#include "DynamicMeshObject.h"

class Planet
{
private :
	StaticMeshObject* pTunnelAB;
	StaticMeshObject* pTunnelBA;
	StaticMeshObject* pSphere;
	DynamicMeshObject* pGravityCenter;
	//Biome* pBiomeWarm; // Biome A
	//Biome* pBiomeCold; // Biome B

public:
	Planet();
	~Planet();

	// Getters
	StaticMeshObject* GetTunnelAB() { return pTunnelAB; }
	StaticMeshObject* GetTunnelBA() { return pTunnelBA; }
	StaticMeshObject* GetSphere() { return pSphere; }
	DynamicMeshObject* GetGravityCenter() { return pGravityCenter; }
	// Biome* GetBiomeWarm() { return pBiomeWarm; }
	// Biome* GetBiomeCold() { return pBiomeCold; }

	// Setters
	void SetTunnelAB(StaticMeshObject* _pTunnel) { pTunnelAB = _pTunnel; }
	void SetTunnelBA(StaticMeshObject* _pTunnel) { pTunnelBA = _pTunnel; }
	void SetSphere(StaticMeshObject* _pSphere) { pSphere = _pSphere; }
	void SetGravityCenter(DynamicMeshObject* _pGravityCenter) { pGravityCenter = _pGravityCenter; }
	//void SetBiomeWarm(Biome* _pBiome) { pBiomeWarm = _pBiome; }
	//void SetBiomeCold(Biome* _pBiome) { pBiomeCold = _pBiome; }
};

