#include "stdafx.h"

#include "PlanetManager.h"
#include "MoteurWindows.h"
#include "SpaceManager.h"

// ==================================================================================================================================================== //
// ================================================================== INITIALISATION ================================================================== //
// ==================================================================================================================================================== //


void SpaceManager::Init() {
	InitSkybox();
	InitStorm();

	PlanetManager::GetInstance().InitAllObjects();
}

void SpaceManager::InitSkybox() {

	// Création du mesh
	auto pSkybox = std::make_unique<Skybox>(20.0f, 20.0f, 20.0f, MoteurWindows::GetInstance().GetDispositif());
	pSkybox->SetTexture(TextureManager::GetInstance().GetNewTextureCubeMap(L"Textures/skymap2.dds", MoteurWindows::GetInstance().GetDispositif()));

	// Création de l'objet DirectXMeshObject
	pObjectSkybox = new DirectXMeshObject(std::move(pSkybox));
}

void SpaceManager::InitStorm() {
	PxRigidStatic* pPhysXStorm = PhysXManager::GetInstance().CreateBoxRigidStaticTrigger(INIT_TRANSFORM_STORM, SIZE_X_STORM, SIZE_Y_STORM, SIZE_Z_STORM, STypeObject::eTriggerStorm);
	if (pPhysXStorm != nullptr) {

		PhysXManager::GetInstance().GetScene()->addActor(*pPhysXStorm);

		// ========= A METTRE DANS UNE METHODE ========= //
		const PxU32 shapeCount = pPhysXStorm->getNbShapes();
		std::vector<PxShape*> shapes(shapeCount);
		pPhysXStorm->getShapes(shapes.data(), shapeCount);

		// Création du mesh
		std::unique_ptr<Objet3D> pMeshStorm = std::make_unique<StormMesh>(SIZE_X_STORM, SIZE_Y_STORM, SIZE_Z_STORM, MoteurWindows::GetInstance().GetDispositif());
		pMeshStorm->SetTexture(TextureManager::GetInstance().GetNewTexture(L"Textures/Lignearrivee.dds", MoteurWindows::GetInstance().GetDispositif()));

		StaticMeshObject* pObjectMur = new StaticMeshObject(std::move(pMeshStorm), pPhysXStorm);
		pStorm = pObjectMur;
	}
}

// ==================================================================================================================================================== //
// ====================================================================== RUNNING ===================================================================== //
// ==================================================================================================================================================== //

void SpaceManager::SimulateGravity() {

	PxShape* pShape = nullptr;
	pStorm->GetRigidStatic()->getShapes(&pShape, 1);
	if (pShape->getFlags().isSet(PxShapeFlag::eTRIGGER_SHAPE)) {
		int a = 0;
	}

	VehicleManager::GetInstance().GetVehicle()->SimulateGravity();
	PlanetManager::GetInstance().SimulateGravity();

	pShape = nullptr;
	pStorm->GetRigidStatic()->getShapes(&pShape, 1);
	if (pShape->getFlags().isSet(PxShapeFlag::eTRIGGER_SHAPE)) {
		int a = 0;
	}
}

void SpaceManager::Update() {
	VehicleManager::GetInstance().GetVehicle()->Update();
	PlanetManager::GetInstance().Update();
	//pStorm->Update();
	//MoveStorm();
}

void SpaceManager::UpdateActorsPhysX() {
	PlanetManager::GetInstance().UpdateActorsPhysX();
}

void SpaceManager::MoveStorm() {

	float angle = PxPi / 1800 * level/3;													// < === A AJUSTER PLUS TARD
	PxQuat rotation(angle, PxVec3(1, 0, 0));

	PxTransform currentTransform = pStorm->GetRigidStatic()->getGlobalPose();
	PxVec3 newPosition = rotation.rotate(currentTransform.p);
	PxQuat newRotation = currentTransform.q * rotation;

	pStorm->GetRigidStatic()->setGlobalPose(PxTransform(newPosition, newRotation));

	// Actualisation de la vitesse de rotation
	if (isStormHemisphereTop && newPosition.y < 0) {
		level++;
		isStormHemisphereTop = false;
	}
	else if(!isStormHemisphereTop && newPosition.y > 0){
		level++;
		isStormHemisphereTop = true;
	}

	// =============== NECESSAIRE CAR LE CONTACT DANS LE FILTER EST BUG ET TROUVÉ TROP LOIN =========================== //
	//PxVec3 posVehicule = VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().p;
	//PxVec3 vecDirStorm = SpaceManager::GetInstance().GetStorm()->GetRigidDynamic()->getGlobalPose().p.getNormalized();

	//PxVec3 vecStormOnPlanet = vecDirStorm * RADIUS_PLANET;

	//if (isStormHemisphereTop && (PlanetManager::GetInstance().GetCurrentBiome() == PlanetManager::GetInstance().GetBiomeWarm()) ) {
	//	if (posVehicule.z < vecStormOnPlanet.z) {
	//		MoteurWindows::GetInstance().SetGameState(ENDSCREEN);
	//		Chronometer::GetInstance().Pause();
	//	}
	//}

	//else if(!isStormHemisphereTop && (PlanetManager::GetInstance().GetCurrentBiome() == PlanetManager::GetInstance().GetBiomeCold()) ){
	//	if (posVehicule.z > vecStormOnPlanet.z) {
	//		MoteurWindows::GetInstance().SetGameState(ENDSCREEN);
	//		Chronometer::GetInstance().Pause();
	//	}
	//}
}

void SpaceManager::Anime(float tempsEcoule) {
	PlanetManager::GetInstance().Anime(tempsEcoule);
}

void SpaceManager::Draw() {
	pObjectSkybox->GetMesh()->Draw();
	pStorm->GetMesh()->Draw();
	PlanetManager::GetInstance().Draw();
	VehicleManager::GetInstance().GetVehicle()->GetMesh()->Draw();
}

void SpaceManager::RestartGame() {
	VehicleManager::GetInstance().GetVehicle()->cleanupVehicle();
	VehicleManager::GetInstance().GetVehicle()->initVehicle();
	VehicleManager::GetInstance().GetVehicle()->GetVehiclePX()->mEngineDriveState.gearboxState.currentGear	= 1; 	// On repart en vitesse 1
	VehicleManager::GetInstance().GetVehicle()->GetVehiclePX()->mEngineDriveState.gearboxState.targetGear	= 1;

	pStorm->GetRigidStatic()->setGlobalPose(INIT_TRANSFORM_STORM);

	Chronometer::GetInstance().Stop();
	Chronometer::GetInstance().Start();

	PlanetManager::GetInstance().RestartBiomes();
	RestartLevel();
}

void SpaceManager::DrawShadowMap() {
	VehicleManager::GetInstance().GetVehicle()->GetMesh()->DrawShadowMap();
	PlanetManager::GetInstance().DrawShadowMap();
}

// ==================================================================================================================================================== //
// ====================================================================== CLEANUP ===================================================================== //
// ==================================================================================================================================================== //

void SpaceManager::Cleanup() {
	PlanetManager::GetInstance().Cleanup();
	
	if (pObjectSkybox) {
		delete pObjectSkybox;
		pObjectSkybox = nullptr;
	}
	if (pStorm) {
		delete pStorm;
		pStorm = nullptr;
	}
}