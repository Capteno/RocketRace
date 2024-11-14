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
	std::unique_ptr<Objet3D> pMeshCentreGravite = std::make_unique<Bloc>(SIZE_GRAVITY_CENTER, SIZE_GRAVITY_CENTER, SIZE_GRAVITY_CENTER, MoteurWindows::GetInstance().GetDispositif());

	// Création de l'objet PhysX
	PxRigidDynamic* pPhysXGravityCenter = PhysXManager::GetInstance().GetPhysics()->createRigidDynamic(INIT_TRANSFORM_PLANET);
	if (pPhysXGravityCenter) {
		pPhysXGravityCenter->setMass(MASS_GRAVITY_CENTER);
		PxShape* pShapeCentreGravite = PhysXManager::GetInstance().GetPhysics()->createShape(PxBoxGeometry(PxVec3(SIZE_GRAVITY_CENTER, SIZE_GRAVITY_CENTER, SIZE_GRAVITY_CENTER)), *PhysXManager::GetInstance().GetMaterial());
		if (pShapeCentreGravite) {
			PxFilterData gravityCenterFilterData;
			gravityCenterFilterData.word0 = STypeObject::eGravityCenter;
			pShapeCentreGravite->setSimulationFilterData(gravityCenterFilterData);
			pPhysXGravityCenter->attachShape(*pShapeCentreGravite);
			pShapeCentreGravite->release();
		}
		PhysXManager::GetInstance().GetScene()->addActor(*pPhysXGravityCenter);
	}

	// Création du GameObject
	DynamicMeshObject* pGravityCenterObject = new DynamicMeshObject(std::move(pMeshCentreGravite), pPhysXGravityCenter);
	MoteurWindows::GetInstance().GetPlanet()->SetGravityCenter(pGravityCenterObject);
}

void PlanetManager::InitSphere() {

	// Création de l'objet physx
	PxRigidStatic* pPlanetPX = PhysXManager::GetInstance().GetPhysics()->createRigidStatic(INIT_TRANSFORM_PLANET);
	PxShape* pShapePlanet = PhysXManager::GetInstance().GetPhysics()->createShape(PxSphereGeometry(RADIUS_PLANET), *PhysXManager::GetInstance().GetMaterial());
	if (pShapePlanet) {
		PxFilterData planetFilterData;
		planetFilterData.word0 = STypeObject::ePlanet;
		pShapePlanet->setSimulationFilterData(planetFilterData);
		pPlanetPX->attachShape(*pShapePlanet);
		pShapePlanet->release();
	}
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
	PxRigidStatic* pPhysXTunnel = PhysXManager::GetInstance().GetPhysics()->createRigidStatic(INIT_TRANSFORM_TUNNEL);
	PxMeshScale scaleObjPhysX(PxVec3(RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f), PxQuat(PxIdentity));
	PxTriangleMesh* triangleMesh = PhysXManager::GetInstance().CookMeshToShape(chargeurTunnel);
	PxTriangleMeshGeometry geom(triangleMesh, scaleObjPhysX);
	PxShape* pShapeTunnel = PhysXManager::GetInstance().GetPhysics()->createShape(geom, *PhysXManager::GetInstance().GetMaterial());

	if (pShapeTunnel) {
		PxFilterData tunnelFilterData;
		tunnelFilterData.word0 = STypeObject::eHardObject;
		pShapeTunnel->setSimulationFilterData(tunnelFilterData);
		pPhysXTunnel->attachShape(*pShapeTunnel);
		pShapeTunnel->release();
	}

	// Add the PhysX actor to the scene
	PhysXManager::GetInstance().GetScene()->addActor(*pPhysXTunnel);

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