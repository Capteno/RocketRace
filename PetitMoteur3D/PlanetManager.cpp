#include "stdafx.h"
#include "PlanetManager.h"

#include "DispositifD3D11.h"
#include "MoteurWindows.h"

#include <memory>

void PlanetManager::InitAllObjects() {
	InitCenterGravity();
	InitSphere();
	InitTunnels();
	//InitBiomes();
}

void PlanetManager::InitCenterGravity() {

	// Création du mesh
	std::unique_ptr<Objet3D> pMeshCentreGravite = std::make_unique<Box>(SIZE_GRAVITY_CENTER, SIZE_GRAVITY_CENTER, SIZE_GRAVITY_CENTER, MoteurWindows::GetInstance().GetDispositif());

	// Création de l'objet PhysX
	PxRigidDynamic* pPhysXGravityCenter = PhysXManager::GetInstance().CreateBoxRigidDynamic(INIT_TRANSFORM_PLANET, SIZE_GRAVITY_CENTER, SIZE_GRAVITY_CENTER, SIZE_GRAVITY_CENTER, STypeObject::eGravityCenter);
	if (pPhysXGravityCenter != nullptr) {
		pPhysXGravityCenter->setMass(MASS_GRAVITY_CENTER);
		PhysXManager::GetInstance().GetScene()->addActor(*pPhysXGravityCenter);

		// Création du GameObject
		DynamicMeshObject* pGravityCenterObject = new DynamicMeshObject(std::move(pMeshCentreGravite), pPhysXGravityCenter);
		MoteurWindows::GetInstance().GetPlanet()->SetGravityCenter(pGravityCenterObject);
	}
}

void PlanetManager::InitSphere() {

	// Création de l'objet physx
	PxRigidStatic* pPlanetPX = PhysXManager::GetInstance().CreateSphereRigidStatic(INIT_TRANSFORM_PLANET, RADIUS_PLANET, STypeObject::ePlanet);
	PhysXManager::GetInstance().GetScene()->addActor(*pPlanetPX);

	// Création du mesh
	ChargeurOBJ chargeurPlanet;
	chargeurPlanet.Chargement(ParametresChargement{ "planet.obj", ".\\modeles\\" });

	std::unique_ptr<ObjetMesh> pPlanetDX = std::make_unique<ObjetMesh>(chargeurPlanet, MoteurWindows::GetInstance().GetDispositif());
	pPlanetDX->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f));

	// Création du StaticMeshObject
	MoteurWindows::GetInstance().GetPlanet()->SetSphere(new StaticMeshObject(std::move(pPlanetDX), pPlanetPX));
}

void PlanetManager::InitTunnelAB() {

	// Load le .obj du tunnel
	ChargeurOBJ chargeurTunnel;
	chargeurTunnel.Chargement(ParametresChargement{ "tunnel.obj", ".\\modeles\\" , false, false });

	//Create the PhysX rigid static object with mesh geometry
	PxRigidStatic* pPhysXTunnel = PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_TUNNEL, "tunnel.obj", ".\\modeles\\", STypeObject::eHardObject);
	if (pPhysXTunnel != nullptr) { PhysXManager::GetInstance().GetScene()->addActor(*pPhysXTunnel); }

	// Création du mesh
	std::unique_ptr<ObjetMesh> pTunnelDX = std::make_unique<ObjetMesh>(chargeurTunnel, MoteurWindows::GetInstance().GetDispositif());
	pTunnelDX->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f));

	// Création du StaticMeshObject
	MoteurWindows::GetInstance().GetPlanet()->SetTunnelAB(new StaticMeshObject(std::move(pTunnelDX), pPhysXTunnel));
}

void PlanetManager::InitTunnelBA() {

}

void PlanetManager::InitTunnels() {
	InitTunnelAB();
	InitTunnelBA();
}