#include "stdafx.h"
#include "Camera/CameraManager.h"

#include "Camera/CameraType.h"
#include "Core/WindowsEngine.h"
#include "GameObject/ObjectType.h"
#include "GameObject/Vehicle/VehicleManager.h"
#include "Gameplay/GameState.h"
#include "Input/InputManager.h"
#include "Light/LightId.h"
#include "Light/LightManager.h"
#include "MeshObject/Drawable.h"
#include "PhysX/PhysXManager.h"
#include "UI/UIManager.h"
#include "Utils/Constants.h"
#include "Utils/Conversions.h"

#include <PxPhysicsAPI.h>

using namespace DirectX;
using namespace physx;

namespace
{
	using namespace RocketRace;

	// Rayon caméra → véhicule : les objets que la caméra peut traverser sont exclus avant le test,
	// pour que le premier impact rapporté soit le premier vrai obstacle
	class CameraObstacleFilter final : public PxQueryFilterCallback
	{
	public:
		PxQueryHitType::Enum preFilter(const PxFilterData&, const PxShape*, const PxRigidActor* actor, PxHitFlags&) override {
			// Type de l'acteur = filtre de sa première forme : seule celle du véhicule reçoit ObjectType::Vehicle (Vehicle::Init)
			PxShape* shape = nullptr;
			actor->getShapes(&shape, 1);

			const PxU32 word0 = shape->getSimulationFilterData().word0;
			const bool isIgnored =	word0 == ToIndex(ObjectType::Vehicle) || word0 == ToIndex(ObjectType::Planet) || word0 == ToIndex(ObjectType::GoalCow) ||
									word0 == ToIndex(ObjectType::ExitWall) || word0 == ToIndex(ObjectType::Cow) || word0 == ToIndex(ObjectType::PolarBear) ||
									word0 == ToIndex(ObjectType::Penguin);
			return isIgnored ? PxQueryHitType::eNONE : PxQueryHitType::eBLOCK;
		}

		PxQueryHitType::Enum postFilter(const PxFilterData&, const PxQueryHit&, const PxShape*, const PxRigidActor*) override {
			return PxQueryHitType::eBLOCK;	// jamais appelée : ePOSTFILTER n'est pas demandé
		}
	};
} // namespace

namespace RocketRace
{
	// ==================================================================================================================================================== //
	// =================================================================== CYCLE DE VIE =================================================================== //
	// ==================================================================================================================================================== //

	void CameraManager::Init() {
		// Taille réelle de la fenêtre (les membres valaient 1920x1080 par défaut jusqu'au premier redimensionnement)
		width = static_cast<float>(WindowsEngine::GetInstance().GetDevice()->GetWidth());
		height = static_cast<float>(WindowsEngine::GetInstance().GetDevice()->GetHeight());

		// 0 si DXGI n'a trouvé aucun écran : la fenêtre sert alors de référence
		const uint32_t deviceScreenHeight = WindowsEngine::GetInstance().GetDevice()->GetScreenHeight();
		screenHeight = (deviceScreenHeight > 0) ? static_cast<float>(deviceScreenHeight) : height;

		freeCamera.Init(	XMVectorSet(INIT_POS_X_FREE, INIT_POS_Y_FREE, INIT_POS_Z_FREE, INIT_POS_W_FREE),
							XMVectorSet(INIT_DIR_X_FREE, INIT_DIR_Y_FREE, INIT_DIR_Z_FREE, INIT_DIR_W_FREE),
							XMVectorSet(INIT_UP_X_FREE,  INIT_UP_Y_FREE,  INIT_UP_Z_FREE,  INIT_UP_W_FREE), width, height, screenHeight, CameraType::Free);

		BindVehicle();

		frustum.Extract(currentCamera->GetMatViewProj());

		currentVehicleCamera->SetStart();
	}

	void CameraManager::BindVehicle() {
		// Vehicle::Cleanup libère l'acteur PhysX : les caméras ne doivent pas garder l'ancien pointeur
		PxRigidBody* physXVehicle = VehicleManager::GetInstance().GetVehicle()->GetVehiclePX()->mPhysXState.physxActor.rigidBody;

		levelCamera.Init(width, height, screenHeight, CameraType::Level, physXVehicle);
		firstPersonCamera.Init(width, height, screenHeight, CameraType::FirstPerson, physXVehicle);
		thirdPersonCamera.Init(width, height, screenHeight, CameraType::ThirdPerson, physXVehicle);
		backCamera.Init(width, height, screenHeight, CameraType::Back, physXVehicle);
	}

	void CameraManager::HandleCameras(float elapsedTime) {
		HandleCameraChange();
		HandleContactsCamera();

		if (currentTypeCamera == CameraType::Free) {
			HandleMovementFreeCamera(elapsedTime);
			HandleRotationKeyboardFreeCamera(elapsedTime);
			HandleRotationMouseFreeCamera();
			freeCamera.Update();
			currentVehicleCamera->Update();
		}
		else {
			currentCamera->Update();
		}

		// Après les Update : l'élagage doit utiliser la caméra de cette image, celle du rendu
		if (isFrustumCullingVisible) {
			frustum.Extract(currentVehicleCamera->GetMatViewProj());
		}
		else {
			frustum.Extract(currentCamera->GetMatViewProj());
		}
	}

	void CameraManager::ResetToThirdPersonCamera() {
		currentTypeCamera = CameraType::ThirdPerson;
		currentCamera = &thirdPersonCamera;
		currentVehicleCamera = &thirdPersonCamera;

		currentVehicleCamera->SetStart();
	}

	void CameraManager::UpdateSize(int newWidth, int newHeight) {
		width = static_cast<float>(newWidth);	// pixels -> flottants pour la projection
		height = static_cast<float>(newHeight);
		UpdateSize();
	}

	// ==================================================================================================================================================== //
	// ==================================================================== ACCESSEURS ==================================================================== //
	// ==================================================================================================================================================== //

	XMMATRIX CameraManager::GetCurrentMatViewProj()
	{
		if (const LightId* lightId = std::get_if<LightId>(&debugView))
		{
			return LightManager::GetInstance().GetMatLightViewProj(*lightId);
		}
		if (const CameraType* cameraType = std::get_if<CameraType>(&debugView))
		{
			return GetCamera(*cameraType).GetMatViewProj();
		}
		if (std::holds_alternative<MiniMapView>(debugView))
		{
			return UIManager::GetInstance().GetMatViewProj();
		}
		return currentCamera->GetMatViewProj();
	}

	// ==================================================================================================================================================== //
	// ======================================================== CHANGEMENT DE CAMÉRA ET COLLISIONS ======================================================== //
	// ==================================================================================================================================================== //

	void CameraManager::HandleCameraChange() {
		if (WindowsEngine::GetInstance().GetGameState() != GameState::Game) return;

		if (InputManager::GetInstance().IsKeyPressed(DIK_L) && currentTypeCamera != CameraType::Level && LEVEL_CAMERA_ENABLED) {	// Passer à la caméra de niveau
			currentTypeCamera = CameraType::Level;
			currentCamera = &levelCamera;
			currentVehicleCamera = &levelCamera;
		}
		else if (InputManager::GetInstance().IsKeyPressed(DIK_F) && currentTypeCamera != CameraType::Free && FREE_CAMERA_ENABLED) {	// Passer à la caméra libre
			currentTypeCamera = CameraType::Free;
			currentCamera = &freeCamera;
		}
		else if (InputManager::GetInstance().IsKeyPressed(DIK_V)) {	// Basculer entre première et troisième personne
			if (currentTypeCamera == CameraType::Level || currentTypeCamera == CameraType::Free) {	// Troisième personne par défaut depuis la caméra de niveau ou libre
				currentTypeCamera = CameraType::ThirdPerson;
				currentCamera = &thirdPersonCamera;
				currentVehicleCamera = &thirdPersonCamera;
				currentVehicleCamera->Update(true);
				isVKeyPreviouslyPressed = true;
			}
			else {	// Passage de la 3e à la 1re personne ou inversement
				if (!isVKeyPreviouslyPressed) {
					if (currentTypeCamera == CameraType::FirstPerson) {
						currentTypeCamera = CameraType::ThirdPerson;
						currentCamera = &thirdPersonCamera;
						currentVehicleCamera = &thirdPersonCamera;
						currentVehicleCamera->Update(true);
					}
					else {
						currentTypeCamera = CameraType::FirstPerson;
						currentCamera = &firstPersonCamera;
						currentVehicleCamera = &firstPersonCamera;
					}
					isVKeyPreviouslyPressed = true;
				}
			}
		}
		else {
			isVKeyPreviouslyPressed = false;
		}

		if (InputManager::GetInstance().IsKeyPressed(DIK_B) && (currentTypeCamera == CameraType::FirstPerson || currentTypeCamera == CameraType::ThirdPerson)) {	// Passer à la caméra arrière
			lastCameraType = currentTypeCamera;
			currentTypeCamera = CameraType::Back;
			lastCamera = currentCamera;
			currentCamera = &backCamera;
			currentVehicleCamera = &backCamera;
			currentVehicleCamera->Update(true);
		}

		if (InputManager::GetInstance().IsKeyReleased(DIK_B) && currentTypeCamera == CameraType::Back) {
			currentTypeCamera = lastCameraType;
			currentCamera = lastCamera;
			currentVehicleCamera = dynamic_cast<VehicleCamera*>(currentCamera);
			currentVehicleCamera->Update(true);
		}
	}

	void CameraManager::HandleContactsCamera() {
		if (currentTypeCamera == CameraType::Back || currentTypeCamera == CameraType::ThirdPerson) {
			PxTransform originT = CameraManager::GetInstance().GetCurrentVehicleCamera()->GetTransformCamera();
			originT = CameraManager::GetInstance().GetCurrentVehicleCamera()->GetTransformCameraSmooth(originT);
			PxVec3 origin = originT.p;
			PxVec3 dest = VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().p;

			// ===== Décalage de la destination pour que le rayon ne touche pas le véhicule =====
			if (CameraManager::GetInstance().GetCurrentCameraType() == CameraType::Back) {
				dest += VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().q.getBasisVector1() * 0.8f;	// vertical
				dest += VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().q.getBasisVector2() * 3.35f;	// horizontal
			}
			else if (CameraManager::GetInstance().GetCurrentCameraType() == CameraType::ThirdPerson) {
				dest += VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().q.getBasisVector1() * 0.8f;	// vertical
				dest -= VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().q.getBasisVector2() * 0.7f;	// horizontal
			}

			const PxVec3 unitDir = (dest - origin).getNormalized();
			const PxReal maxDistance = (dest - origin).magnitude();
			PxRaycastBuffer hit;

			const PxHitFlags flags = PxHitFlag::ePOSITION | PxHitFlag::eNORMAL | PxHitFlag::eMESH_BOTH_SIDES;
			const PxQueryFilterData filterData(PxQueryFlag::eSTATIC | PxQueryFlag::eDYNAMIC | PxQueryFlag::ePREFILTER);
			CameraObstacleFilter obstacleFilter;
			const bool hasHit = PhysXManager::GetInstance().GetScene()->raycast(origin, unitDir, maxDistance, hit, flags, filterData, &obstacleFilter);

			if (hasHit) {
				const PxVec3 newPositionCamera = hit.block.position + hit.block.normal * 0.5f;

				// ===== Rapprochement de la caméra devant l'obstacle =====
				if (currentTypeCamera == CameraType::ThirdPerson) {
					thirdPersonCamera.SetUpdatedPosition(newPositionCamera);
					thirdPersonCamera.SetContact(true);
				}
				else if (currentTypeCamera == CameraType::Back) {
					backCamera.SetUpdatedPosition(newPositionCamera);
					backCamera.SetContact(true);
				}
			}
			else {
				thirdPersonCamera.SetContact(false);
				backCamera.SetContact(false);
			}
		}
	}

	// ==================================================================================================================================================== //
	// =================================================================== CAMÉRA LIBRE =================================================================== //
	// ==================================================================================================================================================== //

	void CameraManager::HandleMovementFreeCamera(const float elapsedTime) {
		XMVECTOR position = freeCamera.GetPosition();
		const XMVECTOR direction = freeCamera.GetDirection();
		const float distance = MOVE_SPEED_FREE * elapsedTime;

		// Déplacement horizontal
		if ((InputManager::GetInstance().IsKeyPressed(DIK_W) || InputManager::GetInstance().IsKeyPressed(DIK_Z))) {
			position += XMVector3Normalize(direction) * distance;	// avancer
		}
		if (InputManager::GetInstance().IsKeyPressed(DIK_S)) {
			position -= XMVector3Normalize(direction) * distance;	// reculer
		}
		if (InputManager::GetInstance().IsKeyPressed(DIK_A) || InputManager::GetInstance().IsKeyPressed(DIK_Q)) {
			XMVECTOR left = XMVector3Cross(direction, XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
			position += XMVector3Normalize(left) * distance;		// gauche
		}
		if (InputManager::GetInstance().IsKeyPressed(DIK_D)) {
			XMVECTOR right = XMVector3Cross(direction, XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
			position -= XMVector3Normalize(right) * distance;		// droite
		}

		// Déplacement vertical
		if (InputManager::GetInstance().IsKeyPressed(DIK_LSHIFT)) {
			position += XMVectorSet(0.0f, distance, 0.0f, 0.0f);	// monter
		}
		if (InputManager::GetInstance().IsKeyPressed(DIK_LCONTROL)) {
			position -= XMVectorSet(0.0f, distance, 0.0f, 0.0f);	// descendre
		}

		freeCamera.SetPosition(position);
	}

	void CameraManager::HandleRotationKeyboardFreeCamera(const float elapsedTime) {
		const float angle = TURN_SPEED_FREE * elapsedTime;

		if (InputManager::GetInstance().IsKeyPressed(DIK_LEFT)) {
			freeCamera.Rotate(-angle, 0.0f);
		}
		if (InputManager::GetInstance().IsKeyPressed(DIK_RIGHT)) {
			freeCamera.Rotate(angle, 0.0f);
		}
		if (InputManager::GetInstance().IsKeyPressed(DIK_UP) && XMVectorGetY(freeCamera.GetDirection()) < DIR_Y_MAX_FREE) {
			freeCamera.Rotate(0.0f, -angle);
		}
		if (InputManager::GetInstance().IsKeyPressed(DIK_DOWN) && XMVectorGetY(freeCamera.GetDirection()) > DIR_Y_MIN_FREE) {
			freeCamera.Rotate(0.0f, angle);
		}
	}

	void CameraManager::HandleRotationMouseFreeCamera() {
		auto& mouseState = InputManager::GetInstance().MouseState();

		// Rotation uniquement bouton droit enfoncé
		if ((mouseState.rgbButtons[1] & 0x80)) {
			freeCamera.Rotate(	MOUSE_SENSITIVITY_FREE * static_cast<float>(mouseState.lX),
								MOUSE_SENSITIVITY_FREE * static_cast<float>(mouseState.lY));
		}
	}

	// ==================================================================================================================================================== //
	// ====================================================================== TAILLE ====================================================================== //
	// ==================================================================================================================================================== //

	void CameraManager::UpdateSize() {
		freeCamera.UpdateSize(width, height);
		levelCamera.UpdateSize(width, height);
		firstPersonCamera.UpdateSize(width, height);
		thirdPersonCamera.UpdateSize(width, height);
		backCamera.UpdateSize(width, height);
	}
} // namespace RocketRace
