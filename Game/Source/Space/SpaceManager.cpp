#include "stdafx.h"
#include "Space/SpaceManager.h"

#include "Audio/AudioManager.h"
#include "Camera/CameraManager.h"
#include "GameObject/ObjectType.h"
#include "Light/LightId.h"
#include "MeshObject/Skybox.h"
#include "MeshObject/StormMesh.h"
#include "PhysX/PhysXManager.h"
#include "Render/Texture/TextureManager.h"
#include "Space/PlanetManager.h"
#include "Utils/Chronometer.h"
#include "Utils/Constants.h"
#include "Utils/Paths.h"

#include <PxPhysicsAPI.h>

#include <cmath>
#include <memory>

using namespace DirectX;
using namespace physx;

namespace RocketRace
{
	// ==================================================================================================================================================== //
	// =================================================================== CYCLE DE VIE =================================================================== //
	// ==================================================================================================================================================== //

	void SpaceManager::Init() {
		InitSkybox();
		InitStorm();

		PlanetManager::GetInstance().InitAllObjects();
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

	void SpaceManager::RestartGame() {
		// ===== Véhicule =====
		VehicleManager::GetInstance().GetVehicle()->Cleanup();
		VehicleManager::GetInstance().GetVehicle()->Init();
		VehicleManager::GetInstance().GetVehicle()->SetInTunnel(false);
		CameraManager::GetInstance().BindVehicle();

		// ===== Tempête =====
		storm->GetActor()->setGlobalPose(INIT_TRANSFORM_STORM);
		RestartLevel();

		// ===== Retour au biome chaud =====
		if (PlanetManager::GetInstance().GetCurrentBiome() == PlanetManager::GetInstance().GetBiomeCold()) {
			PlanetManager::GetInstance().SetChangingBiome(true);
		}

		// ===== Animaux =====
		if (PlanetManager::GetInstance().GetBiomeWarm()->GetAnimals().size() > 0) {
			PlanetManager::GetInstance().GetBiomeWarm()->ReplaceAnimals();
		}
		if (PlanetManager::GetInstance().GetBiomeCold()->GetAnimals().size() > 0) {
			PlanetManager::GetInstance().GetBiomeCold()->ReplaceAnimals();
		}

		// ===== Bonus / malus =====
		PlanetManager::GetInstance().GetBiomeWarm()->InitBoostsAndMysteryBoxes();
		PlanetManager::GetInstance().GetBiomeCold()->InitBoostsAndMysteryBoxes();

		// ===== Chrono =====
		Chronometer::GetInstance().Stop();
		Chronometer::GetInstance().Start();

		// ===== Radio =====
		AudioManager::GetInstance().TurnOffRadio();
	}

	// ==================================================================================================================================================== //
	// ====================================================================== RENDU ======================================================================= //
	// ==================================================================================================================================================== //

	void SpaceManager::Draw() {
		VehicleManager::GetInstance().GetVehicle()->GetDrawable()->Draw();
		PlanetManager::GetInstance().Draw();
		objectSkybox->Draw();
	}

	void SpaceManager::DrawTransparent() {
		storm->GetDrawable()->Draw();
	}

	void SpaceManager::DrawShadowMap(LightId lightId) {
		VehicleManager::GetInstance().GetVehicle()->GetDrawable()->DrawShadowMap(lightId);
		PlanetManager::GetInstance().DrawShadowMap(lightId);
	}

	// ==================================================================================================================================================== //
	// ==================================================================== ACCESSEURS ==================================================================== //
	// ==================================================================================================================================================== //

	float SpaceManager::GetPercent() {
		const PxTransform transform = storm->GetActor()->getGlobalPose();
		float angleStorm = atan2(transform.p.y, transform.p.z);

		const PxTransform transformVeh = VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose();
		const float angleVehicle = atan2(transformVeh.p.y, transformVeh.p.z);

		if (angleStorm > angleVehicle) {
			angleStorm -= 2 * PxPi;
		}

		const float percent = (angleVehicle - angleStorm) / (2 * PxPi);

		return 1 - percent;
	}

	// ==================================================================================================================================================== //
	// ====================================================================== PRIVÉ ======================================================================= //
	// ==================================================================================================================================================== //

	void SpaceManager::InitSkybox() {
		auto skybox = std::make_unique<Skybox>();
		skybox->SetTexture(TextureManager::GetInstance().Get(DataPath(L"Textures/skyboxChaud.dds"), true), TextureManager::GetInstance().Get(DataPath(L"Textures/skyboxFroid.dds"), true));

		objectSkybox = std::move(skybox);
	}

	void SpaceManager::InitStorm() {
		PhysicsBody physicsBody = PhysXManager::GetInstance().CreateBoxRigidStatic(INIT_TRANSFORM_STORM, PxVec3(SIZE_X_STORM, SIZE_Y_STORM, SIZE_Z_STORM), true, ObjectType::Storm);
		if (physicsBody.Actor()) {
			PhysXManager::GetInstance().GetScene()->addActor(*physicsBody.Actor());

			auto meshStorm = std::make_unique<StormMesh>(SIZE_X_STORM, SIZE_Y_STORM, SIZE_Z_STORM);
			meshStorm->SetTexture(TextureManager::GetInstance().Get(DataPath(L"Textures/storm.dds")));

			storm = std::make_unique<GameObject>(std::move(meshStorm), std::move(physicsBody));
			storm->GetDrawable()->UpdateMatRotationTranslation(XMMatrixIdentity(), XMMatrixIdentity());
			storm->GetDrawable()->UpdateMatScaling(XMMatrixIdentity());
		}
	}

	float SpaceManager::GetStormSpeed() const noexcept {
		// MIN_SPEED_STORM au niveau 1, puis tend vers MAX_SPEED_STORM à mesure que le niveau augmente
		return MAX_SPEED_STORM - (MAX_SPEED_STORM - MIN_SPEED_STORM) * std::exp(-LAMBDA * static_cast<float>(level - 1));
	}

	void SpaceManager::MoveStorm() {
		const PxQuat rotation(-GetStormSpeed(), PxVec3(1, 0, 0));

		const PxTransform currentTransform = storm->GetActor()->getGlobalPose();
		const PxVec3 newPosition = rotation.rotate(currentTransform.p);
		const PxQuat newRotation = currentTransform.q * rotation;
		storm->GetActor()->setGlobalPose(PxTransform(newPosition, newRotation));

		const XMVECTOR stormRotationQuaternion = XMVectorSet(newRotation.x, newRotation.y, newRotation.z, newRotation.w);
		storm->GetDrawable()->UpdateMatRotation(XMMatrixRotationQuaternion(stormRotationQuaternion));

		// Changement d'hémisphère : le niveau augmente, donc la vitesse aussi
		if (isStormHemisphereTop && newPosition.y < 0) {
			level++;
			isStormHemisphereTop = false;
		}
		else if (!isStormHemisphereTop && newPosition.y > 0) {
			level++;
			isStormHemisphereTop = true;
		}
	}
} // namespace RocketRace
