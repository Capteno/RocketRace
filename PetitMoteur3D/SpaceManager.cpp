#include "stdafx.h"

#include "PlanetManager.h"
#include "MoteurWindows.h"
#include "SpaceManager.h"
#include "Box.h"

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
	auto pSkybox = std::make_unique<Skybox>(20.0f, 20.0f, 20.0f);
	pSkybox->SetTexture(TextureManager::GetInstance().GetNewTextureCubeMap(L"Textures/skymap3.dds"),
						TextureManager::GetInstance().GetNewTextureCubeMap(L"Textures/skymap4.dds"));

	// Création de l'objet DirectXMeshObject
	pObjectSkybox = new DirectXMeshObject(std::move(pSkybox));
}

void SpaceManager::InitStorm() {
	PxRigidStatic* pPhysXStorm = PhysXManager::GetInstance().CreateBoxRigidStatic(INIT_TRANSFORM_STORM, PxVec3(SIZE_X_STORM, SIZE_Y_STORM, SIZE_Z_STORM), true, STypeObject::eTriggerStorm);
	if (pPhysXStorm != nullptr) {

		PhysXManager::GetInstance().GetScene()->addActor(*pPhysXStorm);

		std::unique_ptr<Objet3D> pMeshStorm = std::make_unique<StormMesh>(SIZE_X_STORM, SIZE_Y_STORM, SIZE_Z_STORM);
		pMeshStorm->SetTexture(TextureManager::GetInstance().GetNewTexture(L"Textures/storm.dds"));

		StaticMeshObject* pObjectMur = new StaticMeshObject(std::move(pMeshStorm), pPhysXStorm);
		pStorm = pObjectMur;
		pStorm->GetMesh()->UpdateMatRotation(XMMatrixIdentity());
		pStorm->GetMesh()->UpdateMatTranslation(XMMatrixIdentity());
		pStorm->GetMesh()->UpdateMatScaling(XMMatrixIdentity());
	}
}

// ==================================================================================================================================================== //
// ====================================================================== RUNNING ===================================================================== //
// ==================================================================================================================================================== //

float SpaceManager::GetPercent() {
	PxTransform transform = pStorm->GetRigidStatic()->getGlobalPose();
	float angleStorm = atan2(transform.p.y, transform.p.z)- atan(0.3f* PxPi /2);

	PxTransform transformVeh = VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose();
	float angleVehicle = atan2(transformVeh.p.y, transformVeh.p.z);

	if (angleStorm > angleVehicle) { angleStorm -= 2 * PxPi; }

	float percent = (angleVehicle - angleStorm) / (2 * PxPi);

	return 1-percent;
}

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
	AudioManager::GetInstance().Update();
	MoveStorm();
}

void SpaceManager::MoveStorm() {

	float angle = PxPi / 1800 * (level+2) / 8;	// < === A AJUSTER PLUS TARD
	angle = (1 - std::expf(1- (int)level)) * (MAX_SPEED_STORM - MIN_SPEED_STORM) + MIN_SPEED_STORM;/*
	level = 2;
	float a = std::exp(1);
	float b = std::pow(std::exp(1), 1 - (int)level);
	float test = (1 - std::expf(1-level));
	float test3 = (1 - std::expf(-1));
	float test2 = (1 - std::expf(-1)) * (MAX_SPEED_STORM - MIN_SPEED_STORM) + MIN_SPEED_STORM;*/
	PxQuat rotation(-angle, PxVec3(1, 0, 0));

	PxTransform currentTransform = pStorm->GetRigidStatic()->getGlobalPose();
	PxVec3 newPosition = rotation.rotate(currentTransform.p);
	PxQuat newRotation = currentTransform.q * rotation;
	pStorm->GetRigidStatic()->setGlobalPose(PxTransform(newPosition, newRotation));

	XMVECTOR stormRotationQuaternion = XMVectorSet(newRotation.x, newRotation.y, newRotation.z, newRotation.w);
	pStorm->GetMesh()->UpdateMatRotation(XMMatrixRotationQuaternion(stormRotationQuaternion));

	// Actualisation de la vitesse de rotation
	if (isStormHemisphereTop && newPosition.y < 0) {
		level++;
		isStormHemisphereTop = false;
	}
	else if(!isStormHemisphereTop && newPosition.y > 0){
		level++;
		isStormHemisphereTop = true;
	}
}

void SpaceManager::Anime(float tempsEcoule) {
	PlanetManager::GetInstance().Anime(tempsEcoule);
}

void SpaceManager::Draw() {
	
	//pStorm->GetMesh()->Draw();
	VehicleManager::GetInstance().GetVehicle()->GetMesh()->Draw();
	PlanetManager::GetInstance().Draw();
	pObjectSkybox->GetMesh()->Draw();
}

void SpaceManager::DrawTransparent() {
	pStorm->GetMesh()->Draw();
}

void SpaceManager::DrawShadowMap(STypeLight::Enum typeLight) {
	VehicleManager::GetInstance().GetVehicle()->GetMesh()->DrawShadowMap(typeLight);
	PlanetManager::GetInstance().DrawShadowMap(typeLight);
}

void SpaceManager::RestartGame() {

	// ===== RESTART VEHICULE ===== //
	VehicleManager::GetInstance().GetVehicle()->cleanupVehicle();
	VehicleManager::GetInstance().GetVehicle()->initVehicle();
	VehicleManager::GetInstance().GetVehicle()->SetIsInTunnel(false);

	// ===== RESTART STORM ===== //
	pStorm->GetRigidStatic()->setGlobalPose(INIT_TRANSFORM_STORM);
	RestartLevel();

	// ===== RESTART ELEMS BIOME CHAUD ===== //
	if (PlanetManager::GetInstance().GetCurrentBiome() == PlanetManager::GetInstance().GetBiomeCold()) { PlanetManager::GetInstance().SetIsChangingBiome(true); }

	// ===== REPLACE ANIMALS ===== //
	if (PlanetManager::GetInstance().GetBiomeWarm()->GetAnimals().size() > 0) { PlanetManager::GetInstance().GetBiomeWarm()->ReplaceAnimals(); }
	if (PlanetManager::GetInstance().GetBiomeCold()->GetAnimals().size() > 0) { PlanetManager::GetInstance().GetBiomeCold()->ReplaceAnimals(); }

	// ===== REPLACE BONUS - MALUS ===== //
	PlanetManager::GetInstance().GetBiomeWarm()->InitBoostsMysteries();
	PlanetManager::GetInstance().GetBiomeCold()->InitBoostsMysteries();

	// ===== RESTART CHRONO ===== //
	Chronometer::GetInstance().Stop();
	Chronometer::GetInstance().Start();

	// ===== RADIO ===== //
	AudioManager::GetInstance().TurnOffRadio();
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