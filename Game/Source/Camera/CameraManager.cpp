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

namespace RocketRace
{
	// ==================================================================================================================================================== //
	// =================================================================== CYCLE DE VIE =================================================================== //
	// ==================================================================================================================================================== //

	void CameraManager::Init() {
		// Taille réelle de la fenêtre (les membres valaient 1920x1080 par défaut jusqu'au premier redimensionnement)
		width = static_cast<float>(WindowsEngine::GetInstance().GetDevice()->GetWidth());
		height = static_cast<float>(WindowsEngine::GetInstance().GetDevice()->GetHeight());

		freeCamera.Init(	XMVectorSet(INIT_POS_X_FREE, INIT_POS_Y_FREE, INIT_POS_Z_FREE, INIT_POS_W_FREE),
							XMVectorSet(INIT_DIR_X_FREE, INIT_DIR_Y_FREE, INIT_DIR_Z_FREE, INIT_DIR_W_FREE),
							XMVectorSet(INIT_UP_X_FREE,  INIT_UP_Y_FREE,  INIT_UP_Z_FREE,  INIT_UP_W_FREE), width, height, CameraType::Free);

		BindVehicle();

		frustum.Extract(currentCamera->GetMatViewProj());

		currentVehicleCamera->SetStart();
	}

	void CameraManager::BindVehicle() {
		// Vehicle::Cleanup libère l'acteur PhysX : les caméras ne doivent pas garder l'ancien pointeur
		PxRigidBody* physXVehicle = VehicleManager::GetInstance().GetVehicle()->GetVehiclePX()->mPhysXState.physxActor.rigidBody;

		levelCamera.Init(width, height, CameraType::Level, physXVehicle);
		firstPersonCamera.Init(width, height, CameraType::FirstPerson, physXVehicle);
		thirdPersonCamera.Init(width, height, CameraType::ThirdPerson, physXVehicle);
		backCamera.Init(width, height, CameraType::Back, physXVehicle);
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

			const PxHitFlags flags = PxHitFlag::ePOSITION | PxHitFlag::eNORMAL | PxHitFlag::eUV | PxHitFlag::eMESH_BOTH_SIDES | PxHitFlag::eANY_HIT;
			const bool hasHit = PhysXManager::GetInstance().GetScene()->raycast(origin, unitDir, maxDistance, hit, flags);

			if (hasHit) {
				const PxVec3 hitPosition = hit.block.position;
				const PxVec3 hitNormal = hit.block.normal;
				const PxVec3 newPositionCamera = hitPosition + hitNormal.getNormalized() * 0.5f;

				// ===== Contacts ignorés selon le type d'objet touché =====
				const PxRigidActor* actor = hit.block.shape->getActor();
				if (actor) {
					PxShape* shape = nullptr;
					actor->getShapes(&shape, 1);
					if (!shape) return;

					const PxU32 word0 = shape->getSimulationFilterData().word0;
					if (word0 == ToIndex(ObjectType::Vehicle) || word0 == ToIndex(ObjectType::Planet) || word0 == ToIndex(ObjectType::GoalCow) ||
						word0 == ToIndex(ObjectType::ExitWall) || word0 == ToIndex(ObjectType::Cow) || word0 == ToIndex(ObjectType::PolarBear) || word0 == ToIndex(ObjectType::Penguin)) {
						return;
					}
				}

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
		const float speed = SPEED * elapsedTime * 1.5f;

		// Déplacement horizontal
		if ((InputManager::GetInstance().IsKeyPressed(DIK_W) || InputManager::GetInstance().IsKeyPressed(DIK_Z))) {
			position += XMVector3Normalize(direction) * speed;		// avancer
		}
		if (InputManager::GetInstance().IsKeyPressed(DIK_S)) {
			position -= XMVector3Normalize(direction) * speed;		// reculer
		}
		if (InputManager::GetInstance().IsKeyPressed(DIK_A) || InputManager::GetInstance().IsKeyPressed(DIK_Q)) {
			XMVECTOR left = XMVector3Cross(direction, XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
			position += XMVector3Normalize(left) * speed;			// gauche
		}
		if (InputManager::GetInstance().IsKeyPressed(DIK_D)) {
			XMVECTOR right = XMVector3Cross(direction, XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
			position -= XMVector3Normalize(right) * speed;			// droite
		}

		// Déplacement vertical
		if (InputManager::GetInstance().IsKeyPressed(DIK_LSHIFT)) {
			position += XMVectorSet(0.0f, speed, 0.0f, 0.0f);		// monter
		}
		if (InputManager::GetInstance().IsKeyPressed(DIK_LCONTROL)) {
			position -= XMVectorSet(0.0f, speed, 0.0f, 0.0f);		// descendre
		}

		freeCamera.SetPosition(position);
	}

	void CameraManager::HandleRotationKeyboardFreeCamera(const float elapsedTime) {
		const float yawSpeed = 0.8f * SPEED * elapsedTime;
		const float pitchSpeed = 0.8f * SPEED * elapsedTime;

		if (InputManager::GetInstance().IsKeyPressed(DIK_LEFT)) {
			freeCamera.Rotate(elapsedTime, -yawSpeed, 0.0f);
		}
		if (InputManager::GetInstance().IsKeyPressed(DIK_RIGHT)) {
			freeCamera.Rotate(elapsedTime, yawSpeed, 0.0f);
		}
		if (InputManager::GetInstance().IsKeyPressed(DIK_UP) && XMVectorGetY(freeCamera.GetDirection()) < DIR_Y_MAX_FREE) {
			freeCamera.Rotate(elapsedTime, 0.0f, -pitchSpeed);
		}
		if (InputManager::GetInstance().IsKeyPressed(DIK_DOWN) && XMVectorGetY(freeCamera.GetDirection()) > DIR_Y_MIN_FREE) {
			freeCamera.Rotate(elapsedTime, 0.0f, pitchSpeed);
		}
	}

	void CameraManager::HandleRotationMouseFreeCamera() {
		auto& mouseState = InputManager::GetInstance().MouseState();

		// Rotation uniquement bouton droit enfoncé
		if ((mouseState.rgbButtons[1] & 0x80)) {
			const float dx = static_cast<float>(mouseState.lX) * SENSITIVITY_X;
			const float dy = static_cast<float>(mouseState.lY) * SENSITIVITY_Y;

			const float sensitivity = XM_PI * 0.5f / 180.0f * 15.0f * SPEED;

			XMVECTOR direction = freeCamera.GetDirection();

			// Lacet : rotation autour de l'axe Y
			const XMVECTOR rotationAxisY = XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);
			const XMVECTOR quaternionY = XMQuaternionRotationAxis(rotationAxisY, sensitivity * dx);
			direction = (XMVector3Rotate(direction, quaternionY));

			// Tangage : rotation autour de l'axe latéral de la caméra
			const XMVECTOR viewY = XMVector3Cross(direction, XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
			const XMVECTOR quaternionX = XMQuaternionRotationAxis(-viewY, sensitivity * dy);
			direction = (XMVector3Rotate(direction, quaternionX));

			direction = XMVector3Normalize(direction);

			// Rejette la rotation si la projection horizontale s'inverse (caméra passée par la verticale)
			const XMVECTOR projDirection = XMVectorSet(XMVectorGetX(direction), 0.0f, XMVectorGetZ(direction), 0.0f);
			XMVECTOR prevDirection = freeCamera.GetDirection();
			prevDirection = XMVectorSet(XMVectorGetX(prevDirection), 0.0f, XMVectorGetZ(prevDirection), 0.0f);

			const float dotProduct = XMVectorGetX(XMVector3Dot(projDirection, prevDirection));

			if (dotProduct >= 0.0f) {
				freeCamera.SetDirection(direction);
			}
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
