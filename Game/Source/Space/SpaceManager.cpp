#include "stdafx.h"
#include "Space/SpaceManager.h"

#include "Audio/AudioManager.h"
#include "GameObject/DirectXMeshObject.h"
#include "GameObject/StaticMeshObject.h"
#include "GameObject/TypeObject.h"
#include "Light/TypeLight.h"
#include "MeshObject/Skybox.h"
#include "MeshObject/StormMesh.h"
#include "PhysX/PhysXManager.h"
#include "Render/Texture/TextureManager.h"
#include "Space/PlanetManager.h"
#include "Utils/Chronometer.h"
#include "Utils/Constants.h"
#include "Utils/util.h"

#include <PxPhysicsAPI.h>

#include <cmath>
#include <memory>

using namespace DirectX;
using namespace physx;

namespace RocketRace
{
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
		pSkybox->SetTexture(TextureManager::GetInstance().GetNewTextureCubeMap(DataPath(L"Textures/skyboxChaud.dds")),
							TextureManager::GetInstance().GetNewTextureCubeMap(DataPath(L"Textures/skyboxFroid.dds")));

		// Création de l'objet DirectXMeshObject
		pObjectSkybox = std::make_unique<DirectXMeshObject>(std::move(pSkybox));
	}

	void SpaceManager::InitStorm() {
		PxRigidStatic* pPhysXStorm = PhysXManager::GetInstance().CreateBoxRigidStatic(INIT_TRANSFORM_STORM, PxVec3(SIZE_X_STORM, SIZE_Y_STORM, SIZE_Z_STORM), true, STypeObject::eTriggerStorm);
		if (pPhysXStorm != nullptr) {

			PhysXManager::GetInstance().GetScene()->addActor(*pPhysXStorm);

			auto pMeshStorm = std::make_unique<StormMesh>(SIZE_X_STORM, SIZE_Y_STORM, SIZE_Z_STORM);
			pMeshStorm->SetTexture(TextureManager::GetInstance().GetNewTexture(DataPath(L"Textures/storm.dds")));

			pStorm = std::make_unique<StaticMeshObject>(std::move(pMeshStorm), pPhysXStorm);
			pStorm->GetMesh()->UpdateMatRotation(XMMatrixIdentity());
			pStorm->GetMesh()->UpdateMatTranslation(XMMatrixIdentity());
			pStorm->GetMesh()->UpdateMatScaling(XMMatrixIdentity());
		}
	}

	// ==================================================================================================================================================== //
	// ====================================================================== RUNNING ===================================================================== //
	// ==================================================================================================================================================== //

	float SpaceManager::GetPercent() {
		const  PxTransform transform = pStorm->GetRigidStatic()->getGlobalPose();
		float angleStorm = atan2(transform.p.y, transform.p.z);

		const PxTransform transformVeh = VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose();
		const float angleVehicle = atan2(transformVeh.p.y, transformVeh.p.z);

		if (angleStorm > angleVehicle) { angleStorm -= 2 * PxPi; }

		const float percent = (angleVehicle - angleStorm) / (2 * PxPi);

		return 1-percent;
	}

	void SpaceManager::SimulateGravity() {
		VehicleManager::GetInstance().GetVehicle()->SimulateGravity();
		PlanetManager::GetInstance().SimulateGravity();
	}

	void SpaceManager::Update() {
		VehicleManager::GetInstance().GetVehicle()->Update();
		PlanetManager::GetInstance().Update();
		MoveStorm();
	}

	void SpaceManager::MoveStorm() {

		const float angle = (1 - std::expf((1 - (int)level) * LAMBDA)) * (MAX_SPEED_STORM - MIN_SPEED_STORM) + MIN_SPEED_STORM;

		const PxQuat rotation(-angle, PxVec3(1, 0, 0));

		const PxTransform currentTransform = pStorm->GetRigidStatic()->getGlobalPose();
		const PxVec3 newPosition = rotation.rotate(currentTransform.p);
		const PxQuat newRotation = currentTransform.q * rotation;
		pStorm->GetRigidStatic()->setGlobalPose(PxTransform(newPosition, newRotation));

		const XMVECTOR stormRotationQuaternion = XMVectorSet(newRotation.x, newRotation.y, newRotation.z, newRotation.w);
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
		pObjectSkybox.reset();
		pStorm.reset();
	}
} // namespace RocketRace
