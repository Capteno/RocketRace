#include "stdafx.h"
#include "Camera/CameraManager.h"

#include "Camera/CameraType.h"
#include "Core/Engine.h"
#include "Core/WindowsEngine.h"
#include "GameObject/TypeObject.h"
#include "Light/LightId.h"
#include "MeshObject/Object3D.h"
#include "PhysX/PhysXManager.h"
#include "Utils/Constants.h"
#include "Utils/util.h"

#include <PxPhysicsAPI.h>

using namespace DirectX;
using namespace physx;

namespace RocketRace
{
	void CameraManager::HandleCameraChange() {
		if (WindowsEngine::GetInstance().GetGameState() != GAME) return;

		if (true && InputManager::GetInstance().IsKeyPressed(DIK_L) && currentTypeCamera != CameraType::Level) {		// Passer à la level caméra
			currentTypeCamera = CameraType::Level;
			pCurrentCamera = &levelCamera;
			pCurrentVehicleCamera = &levelCamera;
		}
		else if (true && InputManager::GetInstance().IsKeyPressed(DIK_F) && currentTypeCamera != CameraType::Free) {	// Passer à la free caméra
			currentTypeCamera = CameraType::Free;
			pCurrentCamera = &freeCamera;
		}
		else if (InputManager::GetInstance().IsKeyPressed(DIK_V)) {		// Passer à la first / thirs person camera
			if (currentTypeCamera == CameraType::Level || currentTypeCamera == CameraType::Free) {	// Third Person par défaut si on est en level / free cam
				currentTypeCamera = CameraType::FirstPerson;
				pCurrentCamera = &thirdPersonCamera;
				pCurrentVehicleCamera = &thirdPersonCamera;
				pCurrentVehicleCamera->Update(true);
			}
			else {	// Passage de 3ème à 1ère OU 1ère à 3ème
				if (!isVKeyPreviouslyPressed) {

					if (currentTypeCamera == CameraType::FirstPerson) {
						currentTypeCamera = CameraType::ThirdPerson;
						pCurrentCamera = &thirdPersonCamera;
						pCurrentVehicleCamera = &thirdPersonCamera;
						pCurrentVehicleCamera->Update(true);
					}
					else {
						currentTypeCamera = CameraType::FirstPerson;
						pCurrentCamera = &firstPersonCamera;
						pCurrentVehicleCamera = &firstPersonCamera;
					}
					isVKeyPreviouslyPressed = true;
				}
			}
		}
		else {
			isVKeyPreviouslyPressed = false;
		}

		if (InputManager::GetInstance().IsKeyPressed(DIK_B) && (currentTypeCamera == CameraType::FirstPerson || currentTypeCamera == CameraType::ThirdPerson)) { // Passer à la back caméra
			lastCamera = currentTypeCamera;
			currentTypeCamera = CameraType::Back;
			pLastCamera = pCurrentCamera;
			pCurrentCamera = &backCamera;
			pCurrentVehicleCamera = &backCamera;
			pCurrentVehicleCamera->Update(true);
		}

		if (InputManager::GetInstance().IsKeyReleased(DIK_B) && currentTypeCamera == CameraType::Back) {
			currentTypeCamera = lastCamera;
			pCurrentCamera = pLastCamera;
			pCurrentVehicleCamera = dynamic_cast<VehicleCamera*>(pCurrentCamera);
			pCurrentVehicleCamera->Update(true);
		}
	}

	void CameraManager::HandleContactsCamera() {
		if (currentTypeCamera == CameraType::Back || currentTypeCamera == CameraType::ThirdPerson) {
			PxTransform originT = CameraManager::GetInstance().GetCurrentVehicleCamera()->GetTransformCamera();
			originT = CameraManager::GetInstance().GetCurrentVehicleCamera()->GetTransformCameraSmooth(originT);
			PxVec3 origin = originT.p;
			PxVec3 dest = VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().p;

			// === Repositionnement du point de destination pour éviter le contact avec le véhicule === //
			if (CameraManager::GetInstance().GetCurrentCameraType() == CameraType::Back) {
				dest += VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().q.getBasisVector1() * 0.8f;	// Repositionnement vertical
				dest += VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().q.getBasisVector2() * 3.35f;	// Repositionnement horizontal
			}
			else if (CameraManager::GetInstance().GetCurrentCameraType() == CameraType::ThirdPerson) {
				dest += VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().q.getBasisVector1() * 0.8f;	// Repositionnement vertical
				dest -= VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().q.getBasisVector2() * 0.7f;	// Repositionnement horizontal
			}

			const PxVec3 unitDir = (dest - origin).getNormalized();
			const PxReal maxDistance = (dest - origin).magnitude();
			PxRaycastBuffer hit;

			const PxHitFlags flags = PxHitFlag::ePOSITION | PxHitFlag::eNORMAL | PxHitFlag::eUV | PxHitFlag::eMESH_BOTH_SIDES | PxHitFlag::eANY_HIT;
			const bool status = PhysXManager::GetInstance().GetScene()->raycast(origin, unitDir, maxDistance, hit, flags);

			if (status) {	// Contact détecté
				const PxVec3 hitPosition = hit.block.position;
				const PxVec3 hitNormal = hit.block.normal;
				const PxVec3 newPositionCamera = hitPosition + hitNormal.getNormalized() * 0.5f;

				// === On vérifie que le hit n'est pas avec un objet que l'on ne veut pas gérer === //
				const PxRigidActor* actor = hit.block.shape->getActor(); 
				if (actor) {
					PxShape* pShape;
					actor->getShapes(&pShape, 1);
					if (pShape->getSimulationFilterData().word0 == STypeObject::eVehicle			|| 
						pShape->getSimulationFilterData().word0 == STypeObject::ePlanet				||
						pShape->getSimulationFilterData().word0 == STypeObject::eTriggerGoalCow	||
						pShape->getSimulationFilterData().word0 == STypeObject::eExitWall			||
						pShape->getSimulationFilterData().word0 == STypeObject::eCow				|| 
						pShape->getSimulationFilterData().word0 == STypeObject::ePolarBear			|| 
						pShape->getSimulationFilterData().word0 == STypeObject::ePenguin			){
						return; 
					}
				}

				// === On indique et on met à jour la position de la caméra === //
				if (currentTypeCamera == CameraType::ThirdPerson) {
					thirdPersonCamera.SetUpdatedPosition(PXtoDX(newPositionCamera));
					thirdPersonCamera.SetIsContact(true);
				}
				else if (currentTypeCamera == CameraType::Back) {
					backCamera.SetUpdatedPosition(PXtoDX(newPositionCamera));
					backCamera.SetIsContact(true);
				}
			}
			else {	// Aucun contact détecté
				thirdPersonCamera.SetIsContact(false);
				backCamera.SetIsContact(false);
			}
		}
	}

	void CameraManager::HandleMovementFreeCamera(const float ElapsedTime) {

		XMVECTOR position = freeCamera.GetPosition();
		const XMVECTOR direction = freeCamera.GetDirection();
		const float speed = SPEED * ElapsedTime * 1.5f;

		// Déplacements de la caméra en fonction des touches directionnelles
		if ((InputManager::GetInstance().IsKeyPressed(DIK_W) || InputManager::GetInstance().IsKeyPressed(DIK_Z))) {
			position += XMVector3Normalize(direction) * speed;		// Avancer
		}
		if (InputManager::GetInstance().IsKeyPressed(DIK_S)) {
			position -= XMVector3Normalize(direction) * speed;		// Reculer
		}
		if (InputManager::GetInstance().IsKeyPressed(DIK_A) || InputManager::GetInstance().IsKeyPressed(DIK_Q)) {
			XMVECTOR left = XMVector3Cross(direction, XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
			position += XMVector3Normalize(left) * speed;			// Gauche
		}
		if (InputManager::GetInstance().IsKeyPressed(DIK_D)) {
			XMVECTOR right = XMVector3Cross(direction, XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
			position -= XMVector3Normalize(right) * speed;			// Droite
		}
		// Déplacement vertical
		if (InputManager::GetInstance().IsKeyPressed(DIK_LSHIFT)) {
			position += XMVectorSet(0.0f, speed, 0.0f, 0.0f);		// Vers le haut
		}
		if (InputManager::GetInstance().IsKeyPressed(DIK_LCONTROL)) {
			position -= XMVectorSet(0.0f, speed, 0.0f, 0.0f);		// Vers le bas
		}

		freeCamera.SetPosition(position);
	}

	void CameraManager::HandleRotationKeyboardFreeCamera(const float ElapsedTime) {

		const float yawSpeed = 0.8f * SPEED * ElapsedTime;
		const float pitchSpeed = 0.8f * SPEED * ElapsedTime;

		// Rotation de la caméra avec les touches de direction
		if (InputManager::GetInstance().IsKeyPressed(DIK_LEFT)) {
			freeCamera.Rotate(ElapsedTime, -yawSpeed, 0.0f);		// Rotation gauche
		}
		if (InputManager::GetInstance().IsKeyPressed(DIK_RIGHT)) {
			freeCamera.Rotate(ElapsedTime, yawSpeed, 0.0f);		// Rotation droite
		}
		if (InputManager::GetInstance().IsKeyPressed(DIK_UP) && XMVectorGetY(freeCamera.GetDirection()) < DIR_Y_MAX_FREE) {
			freeCamera.Rotate(ElapsedTime, 0.0f, -pitchSpeed);	// Rotation haut
		}
		if (InputManager::GetInstance().IsKeyPressed(DIK_DOWN) && XMVectorGetY(freeCamera.GetDirection()) > DIR_Y_MIN_FREE) {
			freeCamera.Rotate(ElapsedTime, 0.0f, pitchSpeed);		// Rotation bas
		}
	}

	void CameraManager::HandleRotationMouseFreeCamera() {

		auto& mouseState = InputManager::GetInstance().MouseState();

		if ((mouseState.rgbButtons[1] & 0x80)) {
			const float dx = static_cast<float>(mouseState.lX) * SENSITIVITY_X;
			const float dy = static_cast<float>(mouseState.lY) * SENSITIVITY_Y;

			const float sensitivity = XM_PI * 0.5f / 180.0f * 15.0f * SPEED;

			XMVECTOR direction = freeCamera.GetDirection();

			// Rotation autour de l'axe Y (gauche-droite)
			const XMVECTOR rotationAxisY = XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);
			const XMVECTOR quaternionY = XMQuaternionRotationAxis(rotationAxisY, sensitivity * dx);
			direction = (XMVector3Rotate(direction, quaternionY));

			// Rotation autour de l'axe X (haut-bas) avec la normale
			const XMVECTOR viewY = XMVector3Cross(direction, XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
			const XMVECTOR quaternionX = XMQuaternionRotationAxis(-viewY, sensitivity * dy);
			direction = (XMVector3Rotate(direction, quaternionX));

			direction = XMVector3Normalize(direction);

			const XMVECTOR projDirection = XMVectorSet(XMVectorGetX(direction), 0.0f, XMVectorGetZ(direction), 0.0f);
			XMVECTOR prevDirection = freeCamera.GetDirection();
			prevDirection = XMVectorSet(XMVectorGetX(prevDirection), 0.0f, XMVectorGetZ(prevDirection), 0.0f);

			const float dotProduct = XMVectorGetX(XMVector3Dot(projDirection, prevDirection));

			if (dotProduct >= 0.0f)
				freeCamera.SetDirection(direction);
		}
	}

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
		return pCurrentCamera->GetMatViewProj();
	}

	void CameraManager::Init() {

		// Taille réelle de la fenêtre (les membres valaient 1920x1080 par défaut jusqu'au premier redimensionnement)
		width = static_cast<float>(WindowsEngine::GetInstance().GetDevice()->GetWidth());
		height = static_cast<float>(WindowsEngine::GetInstance().GetDevice()->GetHeight());

		PxRigidBody* pPhysXVehicle = VehicleManager::GetInstance().GetVehicle()->GetVehiclePX()->mPhysXState.physxActor.rigidBody;

		freeCamera.Init(	XMVectorSet(INIT_POS_X_FREE, INIT_POS_Y_FREE, INIT_POS_Z_FREE, INIT_POS_W_FREE),
							XMVectorSet(INIT_DIR_X_FREE, INIT_DIR_Y_FREE, INIT_DIR_Z_FREE, INIT_DIR_W_FREE),
							XMVectorSet(INIT_UP_X_FREE,  INIT_UP_Y_FREE,  INIT_UP_Z_FREE,  INIT_UP_W_FREE), width, height, CameraType::Free);

		levelCamera.Init(width, height, CameraType::Level, pPhysXVehicle);
		firstPersonCamera.Init(width, height, CameraType::FirstPerson, pPhysXVehicle);
		thirdPersonCamera.Init(width, height, CameraType::ThirdPerson, pPhysXVehicle);
		backCamera.Init(width, height, CameraType::Back, pPhysXVehicle);

		ExtractFrustumPlanes(pCurrentCamera->GetMatViewProj());

		pCurrentVehicleCamera->SetStart();
	}

	void CameraManager::HandleCameras(float elapsedTime) {
		HandleCameraChange();
		HandleContactsCamera();

		if (seeFrustrumCulling) {
			ExtractFrustumPlanes(pCurrentVehicleCamera->GetMatViewProj());
		}
		else {
			ExtractFrustumPlanes(pCurrentCamera->GetMatViewProj());
		}

		if (currentTypeCamera == CameraType::Free) {
			HandleMovementFreeCamera(elapsedTime);
			HandleRotationKeyboardFreeCamera(elapsedTime);
			HandleRotationMouseFreeCamera();
			freeCamera.Update();
			pCurrentVehicleCamera->Update();
		}
		else {
			pCurrentCamera->Update();
		}
	}

	void CameraManager::UpdateSize() {
		freeCamera.UpdateSize(width, height);
		levelCamera.UpdateSize(width, height);
		firstPersonCamera.UpdateSize(width, height);
		thirdPersonCamera.UpdateSize(width, height);
		backCamera.UpdateSize(width, height);
	}

	void CameraManager::UpdateSize(int _width, int _height) {
		width = static_cast<float>(_width);	// pixels -> flottants pour la projection
		height = static_cast<float>(_height);
		UpdateSize();
	}

	void CameraManager::ResetToThirdPersonCamera() {
		currentTypeCamera = CameraType::ThirdPerson;
		pCurrentCamera = &thirdPersonCamera;
		pCurrentVehicleCamera = &thirdPersonCamera;

		pCurrentVehicleCamera->SetStart();
	}

	void CameraManager::ExtractFrustumPlanes(XMMATRIX viewProjMatrix) {
		planes.clear();
		// Left Frustum Plane
		// Add first column of the matrix to the fourth column
		planes.push_back(XMFLOAT4(viewProjMatrix._14 + viewProjMatrix._11,
			viewProjMatrix._24 + viewProjMatrix._21,
			viewProjMatrix._34 + viewProjMatrix._31,
			viewProjMatrix._44 + viewProjMatrix._41));

		// Right Frustum Plane
		// Subtract first column of matrix from the fourth column
		planes.push_back(XMFLOAT4(viewProjMatrix._14 - viewProjMatrix._11,
			viewProjMatrix._24 - viewProjMatrix._21,
			viewProjMatrix._34 - viewProjMatrix._31,
			viewProjMatrix._44 - viewProjMatrix._41));

		// Top Frustum Plane
		// Subtract second column of matrix from the fourth column
		planes.push_back(XMFLOAT4(viewProjMatrix._14 - viewProjMatrix._12,
			viewProjMatrix._24 - viewProjMatrix._22,
			viewProjMatrix._34 - viewProjMatrix._32,
			viewProjMatrix._44 - viewProjMatrix._42));

		// Bottom Frustum Plane
		// Add second column of the matrix to the fourth column
		planes.push_back(XMFLOAT4(viewProjMatrix._14 + viewProjMatrix._12,
			viewProjMatrix._24 + viewProjMatrix._22,
			viewProjMatrix._34 + viewProjMatrix._32,
			viewProjMatrix._44 + viewProjMatrix._42));

		// Near Frustum Plane
		// We could add the third column to the fourth column to get the near plane,
		// but we don't have to do this because the third column IS the near plane
		planes.push_back(XMFLOAT4(viewProjMatrix._13,
			viewProjMatrix._23,
			viewProjMatrix._33,
			viewProjMatrix._43));

		// Far Frustum Plane
		// Subtract third column of matrix from the fourth column
		planes.push_back(XMFLOAT4(viewProjMatrix._14 - viewProjMatrix._13,
			viewProjMatrix._24 - viewProjMatrix._23,
			viewProjMatrix._34 - viewProjMatrix._33,
			viewProjMatrix._44 - viewProjMatrix._43));
	}

	bool CameraManager::IsObjectInFrustrum(BoundingBox* boundingBox) noexcept {
		if (boundingBox == nullptr) {
			return true;
		}
		for (int i = 0; i < 6; i++) {
			// Check each plane of the frustum
			const XMFLOAT4& plane = planes[i];

			// Find the positive and negative vertex
			XMFLOAT3 positive, negative;
			positive.x = (plane.x >= 0) ? boundingBox->xMax : boundingBox->xMin;
			positive.y = (plane.y >= 0) ? boundingBox->yMax : boundingBox->yMin;
			positive.z = (plane.z >= 0) ? boundingBox->zMax : boundingBox->zMin;

			negative.x = (plane.x >= 0) ? boundingBox->xMin : boundingBox->xMax;
			negative.y = (plane.y >= 0) ? boundingBox->yMin : boundingBox->yMax;
			negative.z = (plane.z >= 0) ? boundingBox->zMin : boundingBox->zMax;

			// If the positive vertex is outside the plane, the box is outside the frustum
			float distPositive = plane.x * positive.x + plane.y * positive.y + plane.z * positive.z + plane.w;
			if (distPositive < 0)
				return false;
		}
		return true;
	}
} // namespace RocketRace
