#include "stdafx.h"
#include "CameraManager.h"
#include "PhysXManager.h"
#include "MoteurWindows.h"
#include "TypeLight.h"
#include "GameObject/TypeObject.h"

void CameraManager::HandleChangementCamera() {
	if (MoteurWindows::GetInstance().GetGameState() != GAME) return;
	PxRigidActor* pCameraToRemove = GetCameraToRemove();

	if (InputManager::GetInstance()->ToucheAppuyee(DIK_L) && currentTypeCamera != LEVEL) { // Passer à la level caméra
		currentTypeCamera = LEVEL;
		pCurrentCamera = pLevelCamera;
		pCurrentVehiculeCamera = pLevelCamera;

		if(pCameraToRemove != nullptr)
			PhysXManager::GetInstance().GetScene()->removeActor(*pCameraToRemove);

		PhysXManager::GetInstance().GetScene()->addActor(*pLevelCamera->GetRigidDynamic());
	}
	else if (InputManager::GetInstance()->ToucheAppuyee(DIK_F) && currentTypeCamera != FREE) { // Passer à la free caméra
		currentTypeCamera = FREE;
		pCurrentCamera = pFreeCamera;

		if (pCameraToRemove != nullptr)
			PhysXManager::GetInstance().GetScene()->removeActor(*pCameraToRemove);
	}
	else if (InputManager::GetInstance()->ToucheAppuyee(DIK_V)) { // Passer à la first / thirs person camera
		if (currentTypeCamera == LEVEL || currentTypeCamera == FREE) { // Third Person par défaut si on est en level / free cam
			currentTypeCamera = FIRST_PERSON;
			pCurrentCamera = pThirdPersonCamera;
			pCurrentVehiculeCamera = pThirdPersonCamera;

			if (pCameraToRemove != nullptr)
				PhysXManager::GetInstance().GetScene()->removeActor(*pCameraToRemove);
			PhysXManager::GetInstance().GetScene()->addActor(*pThirdPersonCamera->GetRigidDynamic());
		}
		else { // Passage de 3ème à 1ère OU 1ère à 3ème
			if (!isVKeyPreviouslyPressed) {
				if (pCameraToRemove != nullptr)
					PhysXManager::GetInstance().GetScene()->removeActor(*pCameraToRemove);

				if (currentTypeCamera == FIRST_PERSON) {
					currentTypeCamera = THIRD_PERSON;
					pCurrentCamera = pThirdPersonCamera;
					pCurrentVehiculeCamera = pThirdPersonCamera;

					PhysXManager::GetInstance().GetScene()->addActor(*pThirdPersonCamera->GetRigidDynamic());
				}
				else {
					currentTypeCamera = FIRST_PERSON;
					pCurrentCamera = pFirstPersonCamera;
					pCurrentVehiculeCamera = pFirstPersonCamera;

					PhysXManager::GetInstance().GetScene()->addActor(*pFirstPersonCamera->GetRigidDynamic());
				}
				isVKeyPreviouslyPressed = true;
			}
		}
	}
	else {
		isVKeyPreviouslyPressed = false;
	}

	if (InputManager::GetInstance()->ToucheAppuyee(DIK_B) && (currentTypeCamera == FIRST_PERSON || currentTypeCamera == THIRD_PERSON)) { // Passer à la back caméra
		lastCamera = currentTypeCamera;
		currentTypeCamera = BACK;
		pLastCamera = pCurrentCamera;
		pCurrentCamera = pBackCamera;
		pCurrentVehiculeCamera = pBackCamera;

		if (pCameraToRemove != nullptr)
			PhysXManager::GetInstance().GetScene()->removeActor(*pCameraToRemove);
		PhysXManager::GetInstance().GetScene()->addActor(*pBackCamera->GetRigidDynamic());
	}

	if (InputManager::GetInstance()->ToucheRelachee(DIK_B) && currentTypeCamera == BACK) {
		currentTypeCamera = lastCamera;
		pCurrentCamera = pLastCamera;
		pCurrentVehiculeCamera = static_cast<VehiculeCamera*>(pCurrentCamera);

		if (pCameraToRemove != nullptr)
			PhysXManager::GetInstance().GetScene()->removeActor(*pCameraToRemove);
		PhysXManager::GetInstance().GetScene()->addActor(*static_cast<VehiculeCamera*>(pCurrentCamera)->GetRigidDynamic());
	}
}

void CameraManager::HandleContactsCamera() {
	if (currentTypeCamera == BACK || currentTypeCamera == THIRD_PERSON) {
		Camera* camera = CameraManager::GetInstance().GetCurrentCamera();
		VehiculeCamera* vehicleCamera = dynamic_cast<VehiculeCamera*>(camera);

		PxVec3 origin = vehicleCamera->GetRigidDynamic()->getGlobalPose().p;
		PxVec3 dest = VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().p;

		// === Repositionnement du point de destination pour éviter le contact avec le véhicule === //
		if (CameraManager::GetInstance().GetCurrentCameraType() == BACK) {
			dest += VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().q.getBasisVector1() * 0.8f;	// Repositionnement vertical
			dest += VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().q.getBasisVector2() * 3.35f;	// Repositionnement horizontal
		}
		else if (CameraManager::GetInstance().GetCurrentCameraType() == THIRD_PERSON) {
			dest += VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().q.getBasisVector1() * 0.8f;	// Repositionnement vertical
			dest -= VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().q.getBasisVector2() * 0.7f;	// Repositionnement horizontal
		}

		const PxVec3 unitDir = (dest - origin).getNormalized();
		origin += unitDir * (Z_PHYSX_CAMERA + 0.1f);			// Repositionnement du point de départ pour éviter le contact avec la caméra
		const PxReal maxDistance = (dest - origin).magnitude();
		PxRaycastBuffer hit;

		const PxHitFlags flags = PxHitFlag::ePOSITION | PxHitFlag::eNORMAL | PxHitFlag::eUV | PxHitFlag::eMESH_BOTH_SIDES | PxHitFlag::eANY_HIT;
		const bool status = PhysXManager::GetInstance().GetScene()->raycast(origin, unitDir, maxDistance, hit, flags);

		if (status) {	// Contact détecté
			const PxVec3 hitPosition = hit.block.position;
			const PxVec3 hitNormal = hit.block.normal;
			const PxVec3 newPositionCamera = hitPosition + hitNormal.getNormalized() * 0.1f;

			// === On vérifie que le hit n'est pas avec un objet que l'on ne veut pas gérer === //
			const PxRigidActor* actor = hit.block.shape->getActor(); 
			if (actor) {
				PxShape* pShape;
				actor->getShapes(&pShape, 1);
				if (pShape->getSimulationFilterData().word0 == STypeObject::eVehicule			|| 
					pShape->getSimulationFilterData().word0 == STypeObject::eTriggerStorm		||
					pShape->getSimulationFilterData().word0 == STypeObject::eTriggerGoalVache	||
					pShape->getSimulationFilterData().word0 == STypeObject::eExitWall			){
					return; 
				}
			}

			// === On mets à jour la position de la caméra updated === //
			if (CameraManager::GetInstance().GetCurrentCameraType() == THIRD_PERSON) {
				CameraManager::GetInstance().SetUpdatedThirdCamPose(newPositionCamera);
			}
			else if (CameraManager::GetInstance().GetCurrentCameraType() == BACK) {
				CameraManager::GetInstance().SetUpdatedBackCamPose(newPositionCamera);
			}

			// === On indique qu'il y a eu un contact avec la caméra === ///
			if (CameraManager::GetInstance().GetCurrentCameraType() == THIRD_PERSON) {
				CameraManager::GetInstance().SetStateContactThirdCam(true);
			}
			else if (CameraManager::GetInstance().GetCurrentCameraType() == BACK) {
				CameraManager::GetInstance().SetStateContactBackCam(true);
			}
		}
		else {		// Aucun contact détecté
			CameraManager::GetInstance().SetStateContactThirdCam(false);
			CameraManager::GetInstance().SetStateContactBackCam(false);
		}
	}
}

void CameraManager::HandleDeplacementFreeCamera(const double TempsEcoule) {

	XMVECTOR position = pFreeCamera->GetPosition();
	XMVECTOR direction = pFreeCamera->GetDirection();
	float speed = SPEED * TempsEcoule * 1.5f;

	// Déplacements de la caméra en fonction des touches directionnelles
	if ((InputManager::GetInstance()->ToucheAppuyee(DIK_W) || InputManager::GetInstance()->ToucheAppuyee(DIK_Z))) {
		position += XMVector3Normalize(direction) * speed; // Avancer
	}
	if (InputManager::GetInstance()->ToucheAppuyee(DIK_S)) {
		position -= XMVector3Normalize(direction) * speed; // Reculer
	}
	if (InputManager::GetInstance()->ToucheAppuyee(DIK_A) || InputManager::GetInstance()->ToucheAppuyee(DIK_Q)) {
		XMVECTOR left = XMVector3Cross(direction, XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
		position += XMVector3Normalize(left) * speed; // Gauche
	}
	if (InputManager::GetInstance()->ToucheAppuyee(DIK_D)) {
		XMVECTOR right = XMVector3Cross(direction, XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
		position -= XMVector3Normalize(right) * speed; // Droite
	}
	// Déplacement vertical
	if (InputManager::GetInstance()->ToucheAppuyee(DIK_LSHIFT)) {
		position += XMVectorSet(0.0f, speed, 0.0f, 0.0f); // Vers le haut
	}
	if (InputManager::GetInstance()->ToucheAppuyee(DIK_LCONTROL)) {
		position -= XMVectorSet(0.0f, speed, 0.0f, 0.0f); // Vers le bas
	}

	pFreeCamera->SetPosition(position);
}

void CameraManager::HandleRotationKeyboardFreeCamera(const double TempsEcoule) {

	const float yawSpeed = 0.8f * SPEED * TempsEcoule;
	const float pitchSpeed = 0.8f * SPEED * TempsEcoule;

	// Rotation de la caméra avec les touches de direction
	if (InputManager::GetInstance()->ToucheAppuyee(DIK_LEFT)) {
		pFreeCamera->Rotate(TempsEcoule, -yawSpeed, 0.0f); // Rotation gauche
	}
	if (InputManager::GetInstance()->ToucheAppuyee(DIK_RIGHT)) {
		pFreeCamera->Rotate(TempsEcoule, yawSpeed, 0.0f); // Rotation droite
	}
	if (InputManager::GetInstance()->ToucheAppuyee(DIK_UP) && XMVectorGetY(pFreeCamera->GetDirection()) < DIR_Y_MAX_FREE) {
		pFreeCamera->Rotate(TempsEcoule, 0.0f, -pitchSpeed); // Rotation haut
	}
	if (InputManager::GetInstance()->ToucheAppuyee(DIK_DOWN) && XMVectorGetY(pFreeCamera->GetDirection()) > DIR_Y_MIN_FREE) {
		pFreeCamera->Rotate(TempsEcoule, 0.0f, pitchSpeed); // Rotation bas
	}
}

void CameraManager::HandleRotationMouseFreeCamera() {

	auto& mouseState = InputManager::GetInstance()->EtatSouris();

	if ((mouseState.rgbButtons[0] & 0x80)) {
		float dx = static_cast<float>(mouseState.lX) * SENSIBILITY_X;
		float dy = static_cast<float>(mouseState.lY) * SENSIBILITY_Y;

		const float sensitivity = XM_PI * 0.5f / 180.0f * 15.0f * SPEED;

		XMVECTOR direction = pFreeCamera->GetDirection();

		// Rotation autour de l'axe Y (gauche-droite)
		XMVECTOR rotationAxisY = XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);
		XMVECTOR quaternionY = XMQuaternionRotationAxis(rotationAxisY, sensitivity * dx);
		direction = (XMVector3Rotate(direction, quaternionY));

		// Rotation autour de l'axe X (haut-bas) avec la normale
		XMVECTOR viewY = XMVector3Cross(direction, XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
		XMVECTOR quaternionX = XMQuaternionRotationAxis(-viewY, sensitivity * dy);
		direction = (XMVector3Rotate(direction, quaternionX));

		direction = XMVector3Normalize(direction);

		XMVECTOR projDirection = XMVectorSet(XMVectorGetX(direction), 0.0f, XMVectorGetZ(direction), 0.0f);
		XMVECTOR prevDirection = pFreeCamera->GetDirection();
		prevDirection = XMVectorSet(XMVectorGetX(prevDirection), 0.0f, XMVectorGetZ(prevDirection), 0.0f);

		float dotProduct = XMVectorGetX(XMVector3Dot(projDirection, prevDirection));

		if (dotProduct >= 0.0f)
			pFreeCamera->SetDirection(direction);
	}
}


XMMATRIX CameraManager::GetCurrentMatViewProj()
{
	switch (SelectedView)
	{
	case SSelectedView::CURRENT_VIEW:
		return pCurrentCamera->GetMatViewProj();
	case SSelectedView::FREE_VIEW:
		return pFreeCamera->GetMatViewProj();
	case SSelectedView::LEVEL_VIEW:
		return pLevelCamera->GetMatViewProj();
	case SSelectedView::FIRST_VIEW:
		return pFirstPersonCamera->GetMatViewProj();
	case SSelectedView::THIRD_VIEW:
		return pThirdPersonCamera->GetMatViewProj();
	case SSelectedView::BACK_VIEW:
		return pBackCamera->GetMatViewProj();
	case SSelectedView::SUN_VIEW:
		return LightManager::GetInstance().GetMatLightViewProj(STypeLight::SUN);
	case SSelectedView::MOON_VIEW:
		return LightManager::GetInstance().GetMatLightViewProj(STypeLight::MOON);
	case SSelectedView::SPOT1_VIEW:
		return LightManager::GetInstance().GetMatLightViewProj(STypeLight::SPOT1);
	case SSelectedView::SPOT2_VIEW:
		return LightManager::GetInstance().GetMatLightViewProj(STypeLight::SPOT2);
	case SSelectedView::SPOT3_VIEW:
		return LightManager::GetInstance().GetMatLightViewProj(STypeLight::SPOT3);
	case SSelectedView::HLG_VIEW:
		return LightManager::GetInstance().GetMatLightViewProj(STypeLight::HEADLIGHT_G);
	case SSelectedView::HLD_VIEW:
		return LightManager::GetInstance().GetMatLightViewProj(STypeLight::HEADLIGHT_D);
	case SSelectedView::MINIMAP_VIEW:
		return UIManager::GetInstance().GetMatViewProj();
	}

	return pCurrentCamera->GetMatViewProj();
}

PxRigidActor* CameraManager::GetCameraToRemove() {
	PxU32 nbActors = PhysXManager::GetInstance().GetScene()->getNbActors(PxActorTypeFlag::eRIGID_DYNAMIC | PxActorTypeFlag::eRIGID_STATIC);
	std::vector<PxRigidActor*> actors(nbActors);
	PhysXManager::GetInstance().GetScene()->getActors(PxActorTypeFlag::eRIGID_DYNAMIC | PxActorTypeFlag::eRIGID_STATIC, reinterpret_cast<PxActor**>(&actors[0]), nbActors);

	for (int i = 0; i < nbActors; ++i) {
		PxShape* shapes[10];
		int nbShapes = actors[i]->getShapes(shapes, 10);
		for (int j = 0; j < nbShapes; ++j) {
			PxFilterData filterData = shapes[j]->getSimulationFilterData();
			if (filterData.word0 == STypeObject::eCamera) {
				return actors[i];
			}
		}
	}
	return nullptr;
}

void CameraManager::Init() {

	// Ajustement du ratio par rapport à la taille de la fenêtre
	const float width = static_cast<float>(MoteurWindows::GetInstance().GetDispositif()->GetLargeur());
	const float height = static_cast<float>(MoteurWindows::GetInstance().GetDispositif()->GetHauteur());

	PxRigidBody* pPhysXVehicule = VehicleManager::GetInstance().GetVehicle()->GetVehiclePX()->mPhysXState.physxActor.rigidBody;
	
	pFreeCamera->Init(	XMVectorSet(INIT_POS_X_FREE, INIT_POS_Y_FREE, INIT_POS_Z_FREE, INIT_POS_W_FREE),
						XMVectorSet(INIT_DIR_X_FREE, INIT_DIR_Y_FREE, INIT_DIR_Z_FREE, INIT_DIR_W_FREE),
						XMVectorSet(INIT_UP_X_FREE,  INIT_UP_Y_FREE,  INIT_UP_Z_FREE,  INIT_UP_W_FREE), width, height, FREE);

	pLevelCamera->Init(width, height, LEVEL, pPhysXVehicule);
	pFirstPersonCamera->Init(width, height, FIRST_PERSON, pPhysXVehicule);
	pThirdPersonCamera->Init(width, height, THIRD_PERSON, pPhysXVehicule);
	pBackCamera->Init(width, height, BACK, pPhysXVehicule);

	ExtractFrustumPlanes(pCurrentCamera->GetMatViewProj());
}

void CameraManager::HandleCameras(double tempsEcoule) {
	HandleChangementCamera();
	HandleContactsCamera();

	if (seeFrustrumCulling) {
		ExtractFrustumPlanes(pCurrentVehiculeCamera->GetMatViewProj());
	}
	else {
		ExtractFrustumPlanes(pCurrentCamera->GetMatViewProj());
	}
	
	if (currentTypeCamera == FREE) {
		HandleDeplacementFreeCamera(tempsEcoule);
		HandleRotationKeyboardFreeCamera(tempsEcoule);
		HandleRotationMouseFreeCamera();
		pFreeCamera->Update();
		pCurrentVehiculeCamera->Update();
	}
	else {
		pCurrentCamera->Update();
	}
}

void CameraManager::UpdateSize() {
	pFreeCamera->UpdateSize(width, height);
	pLevelCamera->UpdateSize(width, height);
	pFirstPersonCamera->UpdateSize(width, height);
	pThirdPersonCamera->UpdateSize(width, height);
	pBackCamera->UpdateSize(width, height);
}

void CameraManager::UpdateSize(float _width, float _height) {
	width = _width;
	height = _height;
	UpdateSize();
}

void CameraManager::ResetToThirdPersonCamera() {
	PxRigidActor* pCameraToRemove =GetCameraToRemove();
	if (currentTypeCamera == LEVEL || currentTypeCamera == FREE) { // Third Person par défaut si on est en level / free cam
		currentTypeCamera = THIRD_PERSON;
		pCurrentCamera = pThirdPersonCamera;
		if (pCameraToRemove != nullptr)
			PhysXManager::GetInstance().GetScene()->removeActor(*pCameraToRemove);
		PhysXManager::GetInstance().GetScene()->addActor(*pThirdPersonCamera->GetRigidDynamic());
	}
	else { // Passage de 3ème à 1ère OU 1ère à 3ème

		currentTypeCamera = THIRD_PERSON;
		pCurrentCamera = pThirdPersonCamera;
		PhysXManager::GetInstance().GetScene()->addActor(*pThirdPersonCamera->GetRigidDynamic());
	}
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

bool CameraManager::IsObjectInFrustrum(BoundingBox* boundingBox) {
	if (boundingBox == nullptr) {
		return true;
	}
	for (int i = 0; i < 6; i++)
	{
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