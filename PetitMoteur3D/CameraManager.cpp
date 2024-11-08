#include "stdafx.h"
#include "CameraManager.h"
#include "TypeObject.h"

bool CameraManager::isVKeyPreviouslyPressed = false;
ECameraType CameraManager::lastCamera = THIRD_PERSON;

Camera* CameraManager::pFreeCamera = new Camera();
Camera* CameraManager::pLevelCamera = new Camera();
VehiculeCamera* CameraManager::pFirstPersonCamera = new VehiculeCamera();
VehiculeCamera* CameraManager::pThirdPersonCamera = new VehiculeCamera();
VehiculeCamera* CameraManager::pBackCamera = new VehiculeCamera();
ECameraType CameraManager::currentTypeCamera = THIRD_PERSON;

Camera* CameraManager::GetCurrentCamera() {
	switch (currentTypeCamera) {
	case FREE:
		return pFreeCamera;
	case LEVEL:
		return pLevelCamera;
	case FIRST_PERSON:
		return pFirstPersonCamera;
	case THIRD_PERSON:
		return pThirdPersonCamera;
	case BACK:
		return pBackCamera;
	default:
		return nullptr; // Peut etre à changer
	}
}

void CameraManager::HandleChangementCamera(CDIManipulateur& inputManager) {

	PxRigidActor* pCameraToRemove = PhysicsManager::GetInstance().GetCameraToRemove();

	if (inputManager.ToucheAppuyee(DIK_L) && currentTypeCamera != LEVEL) { // Passer à la level caméra
		currentTypeCamera = LEVEL;
		if(pCameraToRemove != nullptr)
			PhysicsManager::GetInstance().GetScene()->removeActor(*pCameraToRemove);
	}
	else if (inputManager.ToucheAppuyee(DIK_F) && currentTypeCamera != FREE) { // Passer à la free caméra
		currentTypeCamera = FREE;
		if (pCameraToRemove != nullptr)
			PhysicsManager::GetInstance().GetScene()->removeActor(*pCameraToRemove);
	}
	else if (inputManager.ToucheAppuyee(DIK_V)) { // Passer à la first / thirs person camera
		if (currentTypeCamera == LEVEL || currentTypeCamera == FREE) { // Third Person par défaut si on est en level / free cam
			currentTypeCamera = FIRST_PERSON;
			PhysicsManager::GetInstance().GetScene()->addActor(*CameraManager::GetThirdPersonCamera()->GetRigidDynamic());
		}
		else { // Passage de 3ème à 1ère OU 1ère à 3ème
			if (!isVKeyPreviouslyPressed) {
				if (currentTypeCamera == FIRST_PERSON) {
					currentTypeCamera = THIRD_PERSON;
					PhysicsManager::GetInstance().GetScene()->removeActor(*pCameraToRemove);
					PhysicsManager::GetInstance().GetScene()->addActor(*CameraManager::GetThirdPersonCamera()->GetRigidDynamic());
				}
				else {
					currentTypeCamera = FIRST_PERSON;
					PhysicsManager::GetInstance().GetScene()->removeActor(*pCameraToRemove);
					PhysicsManager::GetInstance().GetScene()->addActor(*CameraManager::GetFirstPersonCamera()->GetRigidDynamic());
				}
				isVKeyPreviouslyPressed = true;
			}
		}
	}
	else {
		isVKeyPreviouslyPressed = false;
	}

	if (inputManager.ToucheAppuyee(DIK_B) && (currentTypeCamera == FIRST_PERSON || currentTypeCamera == THIRD_PERSON)) { // Passer à la back caméra
		lastCamera = currentTypeCamera;
		currentTypeCamera = BACK;
		PhysicsManager::GetInstance().GetScene()->removeActor(*pCameraToRemove);
		PhysicsManager::GetInstance().GetScene()->addActor(*CameraManager::GetBackCamera()->GetRigidDynamic());
	}
	if (inputManager.ToucheRelachee(DIK_B)) {
		currentTypeCamera = lastCamera;
		PhysicsManager::GetInstance().GetScene()->removeActor(*pCameraToRemove);
		if (currentTypeCamera == FIRST_PERSON) {
			PhysicsManager::GetInstance().GetScene()->addActor(*CameraManager::GetFirstPersonCamera()->GetRigidDynamic());
		}
		else {
			PhysicsManager::GetInstance().GetScene()->addActor(*CameraManager::GetThirdPersonCamera()->GetRigidDynamic());
		}
	}
}

void CameraManager::HandleDeplacementFreeCamera(CDIManipulateur& inputManager, Camera* pCamera, const double TempsEcoule) {

	XMVECTOR position = pCamera->GetPosition();
	XMVECTOR direction = pCamera->GetDirection();
	float speed = pCamera->GetSpeed() * TempsEcoule;

	// Déplacements de la caméra en fonction des touches directionnelles
	if ((inputManager.ToucheAppuyee(DIK_W) || inputManager.ToucheAppuyee(DIK_Z))) {
		position += XMVector3Normalize(direction) * speed; // Avancer
	}
	if (inputManager.ToucheAppuyee(DIK_S)) {
		position -= XMVector3Normalize(direction) * speed; // Reculer
	}
	if (inputManager.ToucheAppuyee(DIK_A) || inputManager.ToucheAppuyee(DIK_Q)) {
		XMVECTOR left = XMVector3Cross(direction, XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
		position += XMVector3Normalize(left) * speed; // Gauche
	}
	if (inputManager.ToucheAppuyee(DIK_D)) {
		XMVECTOR right = XMVector3Cross(direction, XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
		position -= XMVector3Normalize(right) * speed; // Droite
	}
	// Déplacement vertical
	if (inputManager.ToucheAppuyee(DIK_LSHIFT)) {
		position += XMVectorSet(0.0f, speed, 0.0f, 0.0f); // Vers le haut
	}
	if (inputManager.ToucheAppuyee(DIK_LCONTROL)) {
		position -= XMVectorSet(0.0f, speed, 0.0f, 0.0f); // Vers le bas
	}

	pCamera->SetPosition(position);
	pCamera->Update();
}

void CameraManager::HandleRotationFreeCamera(CDIManipulateur& inputManager, Camera* pCamera, const double TempsEcoule) {

	const float yawSpeed = pCamera->GetSpeed() * TempsEcoule;
	const float pitchSpeed = pCamera->GetSpeed() * TempsEcoule;

	// Rotation de la caméra avec les touches de direction
	if (inputManager.ToucheAppuyee(DIK_LEFT)) {
		pCamera->Rotate(TempsEcoule, -yawSpeed, 0.0f); // Rotation gauche
	}
	if (inputManager.ToucheAppuyee(DIK_RIGHT)) {
		pCamera->Rotate(TempsEcoule, yawSpeed, 0.0f); // Rotation droite
	}
	if (inputManager.ToucheAppuyee(DIK_UP) && XMVectorGetY(pCamera->GetDirection()) < pCamera->GetDirectionMax_Y()) {
		pCamera->Rotate(TempsEcoule, 0.0f, -pitchSpeed); // Rotation haut
	}
	if (inputManager.ToucheAppuyee(DIK_DOWN) && XMVectorGetY(pCamera->GetDirection()) > pCamera->GetDirectionMin_Y()) {
		pCamera->Rotate(TempsEcoule, 0.0f, pitchSpeed); // Rotation bas
	}

	pCamera->Update();
}

void CameraManager::HandleDeplacementLevelCamera(CDIManipulateur& inputManager, Camera* pCamera, const double TempsEcoule) {
	XMVECTOR position = pCamera->GetPosition();
	const float speed = pCamera->GetSpeed() * TempsEcoule;

	// Déplacement uniquement sur les axes X et Z (plan horizontal)
	if (inputManager.ToucheAppuyee(DIK_D)) {
		position += XMVectorSet(speed, 0.0f, 0.0f, 0.0f); // Droite
	}
	if (inputManager.ToucheAppuyee(DIK_A) || inputManager.ToucheAppuyee(DIK_Q)) {
		position -= XMVectorSet(speed, 0.0f, 0.0f, 0.0f); // Gauche
	}
	if ((inputManager.ToucheAppuyee(DIK_W) || inputManager.ToucheAppuyee(DIK_Z))) {
		position += XMVectorSet(0.0f, 0.0f, speed, 0.0f); // Avant
	}
	if (inputManager.ToucheAppuyee(DIK_S)) {
		position -= XMVectorSet(0.0f, 0.0f, speed, 0.0f); // Arrière
	}

	pCamera->SetPosition(position);
	pCamera->Update();
}



void CameraManager::HandleRotationFreeCamera(CDIManipulateur& inputManager, Camera* pCamera) {

	if ((inputManager.EtatSouris().rgbButtons[0] & 0x80)) {
		float dx = static_cast<float>(inputManager.EtatSouris().lX) * pCamera->GetSensibility_X();
		float dy = static_cast<float>(inputManager.EtatSouris().lY) * pCamera->GetSensibility_Y();

		const float sensitivity = XM_PI * 0.5f / 180.0f;

		// Rotation autour de l'axe Y (gauche-droite)
		XMVECTOR rotationAxisY = XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);
		XMVECTOR quaternionY = XMQuaternionRotationAxis(rotationAxisY, sensitivity * dx);
		pCamera->SetDirection(XMVector3Rotate(pCamera->GetDirection(), quaternionY));

		// Rotation autour de l'axe X (haut-bas) avec la normale
		XMVECTOR viewY = XMVector3Cross(pCamera->GetDirection(), XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
		XMVECTOR quaternionX = XMQuaternionRotationAxis(-viewY, sensitivity * dy);
		pCamera->SetDirection(XMVector3Rotate(pCamera->GetDirection(), quaternionX));

		// Normaliser la direction pour éviter les erreurs numériques
		pCamera->SetDirection(XMVector3Normalize(pCamera->GetDirection()));
	}
	pCamera->Update();
}




void CameraManager::InitCameras(float width, float height, PxRigidDynamic* pPhysXVehicule) {
	
	pFreeCamera->Init(	XMVectorSet(INIT_POS_X_FREE, INIT_POS_Y_FREE, INIT_POS_Z_FREE, INIT_POS_W_FREE),
						XMVectorSet(INIT_DIR_X_FREE, INIT_DIR_Y_FREE, INIT_DIR_Z_FREE, INIT_DIR_W_FREE),
						XMVectorSet(INIT_UP_X_FREE, INIT_UP_Y_FREE, INIT_UP_Z_FREE, INIT_UP_W_FREE), width, height, FREE);

	pLevelCamera->Init(	XMVectorSet(INIT_POS_X_LEVEL, INIT_POS_Y_LEVEL, INIT_POS_Z_LEVEL, INIT_POS_W_LEVEL),
						XMVectorSet(INIT_DIR_X_LEVEL, INIT_DIR_Y_LEVEL, INIT_DIR_Z_LEVEL, INIT_DIR_W_LEVEL),
						XMVectorSet(INIT_UP_X_LEVEL, INIT_UP_Y_LEVEL, INIT_UP_Z_LEVEL, INIT_UP_W_LEVEL), width, height, LEVEL);

	pFirstPersonCamera->Init(XMVectorSet(INIT_UP_X_FIRST, INIT_UP_Y_FIRST, INIT_UP_Z_FIRST, INIT_UP_W_FIRST), width, height, FIRST_PERSON, pPhysXVehicule);
	pThirdPersonCamera->Init(XMVectorSet(INIT_UP_X_THIRD, INIT_UP_Y_THIRD, INIT_UP_Z_THIRD, INIT_UP_W_THIRD), width, height, THIRD_PERSON, pPhysXVehicule);
	pBackCamera->Init(XMVectorSet(INIT_UP_X_BACK, INIT_UP_Y_BACK, INIT_UP_Z_BACK, INIT_UP_W_BACK), width, height, BACK, pPhysXVehicule);
}

void CameraManager::HandleCameras(CDIManipulateur& inputManager, double tempsEcoule) {
	HandleChangementCamera(inputManager);
	if (currentTypeCamera == FREE) {
		HandleDeplacementFreeCamera(inputManager, pFreeCamera, tempsEcoule);
		HandleRotationFreeCamera(inputManager, pFreeCamera, tempsEcoule);
		HandleRotationFreeCamera(inputManager, pFreeCamera);
	}
	else if (currentTypeCamera == THIRD_PERSON) {
		pThirdPersonCamera->Update(THIRD_PERSON);
	}
	else if (currentTypeCamera == FIRST_PERSON) {
		pFirstPersonCamera->Update(FIRST_PERSON);
	}
	else if (currentTypeCamera == BACK) {
		pBackCamera->Update(BACK);
	}
	else if (currentTypeCamera == LEVEL) {
		HandleDeplacementLevelCamera(inputManager, pLevelCamera, tempsEcoule);
	}
}