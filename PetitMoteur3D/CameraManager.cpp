#include "stdafx.h"
#include "CameraManager.h"

bool CameraManager::isVKeyPreviouslyPressed = false;
ECameraType CameraManager::lastCamera = THIRD_PERSON;

void CameraManager::HandleChangementCamera(CDIManipulateur& inputManager, ECameraType* pCurrentTypeCamera) {

	if (inputManager.ToucheAppuyee(DIK_L) && *pCurrentTypeCamera != LEVEL) {	// Passer à la level caméra
		*pCurrentTypeCamera = LEVEL;
	}
	else if (inputManager.ToucheAppuyee(DIK_F) && *pCurrentTypeCamera != FREE) { // Passer à la free caméra
		*pCurrentTypeCamera = FREE;
	}
	else if (inputManager.ToucheAppuyee(DIK_V)) { // Passer à la first / thirs person camera
		if (*pCurrentTypeCamera == LEVEL || *pCurrentTypeCamera == FREE) { // Third Person par défaut si on est en level / free cam
			*pCurrentTypeCamera = FIRST_PERSON;
		}
		else { // Passage de 3ème à 1ère OU 1ère à 3ème
			if (!isVKeyPreviouslyPressed) {
				*pCurrentTypeCamera = (*pCurrentTypeCamera == FIRST_PERSON ? THIRD_PERSON : FIRST_PERSON);
				isVKeyPreviouslyPressed = true;
			}
		}
	}
	else {
		isVKeyPreviouslyPressed = false;
	}

	if (inputManager.ToucheAppuyee(DIK_B) && (*pCurrentTypeCamera == FIRST_PERSON || *pCurrentTypeCamera == THIRD_PERSON)) { // Passer à la back caméra
		lastCamera = *pCurrentTypeCamera;
		*pCurrentTypeCamera = BACK;
	}
	if (inputManager.ToucheRelachee(DIK_B)) {
		*pCurrentTypeCamera = lastCamera;
	}
}

void CameraManager::HandleDeplacementpFreeCamera(CDIManipulateur& inputManager, Camera* pCamera, const double TempsEcoule) {

	XMVECTOR position = pCamera->GetPosition();
	XMVECTOR direction = pCamera->GetDirection();
	float speed = pCamera->GetSpeed() * TempsEcoule;

	// Déplacements de la caméra en fonction des touches directionnelles
	if (inputManager.ToucheAppuyee(DIK_UP)) {
		position += XMVector3Normalize(direction) * speed; // Avancer
	}
	if (inputManager.ToucheAppuyee(DIK_DOWN)) {
		position -= XMVector3Normalize(direction) * speed; // Reculer
	}
	if (inputManager.ToucheAppuyee(DIK_LEFT)) {
		XMVECTOR left = XMVector3Cross(direction, XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
		position += XMVector3Normalize(left) * speed; // Gauche
	}
	if (inputManager.ToucheAppuyee(DIK_RIGHT)) {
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

void CameraManager::HandleRotationpFreeCamera(CDIManipulateur& inputManager, Camera* pCamera, const double TempsEcoule) {

	const float yawSpeed = pCamera->GetSpeed() * TempsEcoule;
	const float pitchSpeed = pCamera->GetSpeed() * TempsEcoule;

	// Rotation de la caméra avec les touches de direction
	if (inputManager.ToucheAppuyee(DIK_A) || inputManager.ToucheAppuyee(DIK_Q)) {
		pCamera->Rotate(TempsEcoule, -yawSpeed, 0.0f); // Rotation gauche
	}
	if (inputManager.ToucheAppuyee(DIK_D)) {
		pCamera->Rotate(TempsEcoule, yawSpeed, 0.0f); // Rotation droite
	}
	if ((inputManager.ToucheAppuyee(DIK_W) || inputManager.ToucheAppuyee(DIK_Z)) && XMVectorGetY(pCamera->GetDirection()) < pCamera->GetDirectionMax_Y()) {
		pCamera->Rotate(TempsEcoule, 0.0f, -pitchSpeed); // Rotation haut
	}
	if (inputManager.ToucheAppuyee(DIK_S) && XMVectorGetY(pCamera->GetDirection()) > pCamera->GetDirectionMin_Y()) {
		pCamera->Rotate(TempsEcoule, 0.0f, pitchSpeed); // Rotation bas
	}

	pCamera->Update();
}

void CameraManager::HandleDeplacementpLevelCamera(CDIManipulateur& inputManager, Camera* pCamera, const double TempsEcoule) {
	XMVECTOR position = pCamera->GetPosition();
	const float speed = pCamera->GetSpeed() * TempsEcoule;

	// Déplacement uniquement sur les axes X et Z (plan horizontal)
	if (inputManager.ToucheAppuyee(DIK_RIGHT)) {
		position += XMVectorSet(speed, 0.0f, 0.0f, 0.0f); // Droite
	}
	if (inputManager.ToucheAppuyee(DIK_LEFT)) {
		position -= XMVectorSet(speed, 0.0f, 0.0f, 0.0f); // Gauche
	}
	if (inputManager.ToucheAppuyee(DIK_UP)) {
		position += XMVectorSet(0.0f, 0.0f, speed, 0.0f); // Avant
	}
	if (inputManager.ToucheAppuyee(DIK_DOWN)) {
		position -= XMVectorSet(0.0f, 0.0f, speed, 0.0f); // Arrière
	}

	pCamera->SetPosition(position);
	pCamera->Update();
}



void CameraManager::HandleRotationpFreeCamera(CDIManipulateur& inputManager, Camera* pCamera) {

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




void CameraManager::InitCameras(Camera* pFreeCamera, Camera* pLevelCamera, VehiculeCamera* pFirstPersonCamera, VehiculeCamera* pThirdPersonCamera, VehiculeCamera* pBackCamera, float width, float height, PxRigidDynamic* pPhysXVehicule) {
	
	pFreeCamera->Init(	XMVectorSet(INIT_POS_X_FREE, INIT_POS_Y_FREE, INIT_POS_Z_FREE, INIT_POS_W_FREE),
						XMVectorSet(INIT_DIR_X_FREE, INIT_DIR_Y_FREE, INIT_DIR_Z_FREE, INIT_DIR_W_FREE),
						XMVectorSet(X_UP, Y_UP, Z_UP, W_UP), width, height, FREE);

	pLevelCamera->Init(	XMVectorSet(INIT_POS_X_LEVEL, INIT_POS_Y_LEVEL, INIT_POS_Z_LEVEL, INIT_POS_W_LEVEL),
						XMVectorSet(INIT_DIR_X_LEVEL, INIT_DIR_Y_LEVEL, INIT_DIR_Z_LEVEL, INIT_DIR_W_LEVEL),
						XMVectorSet(X_UP, Y_UP, Z_UP, W_UP), width, height, LEVEL);

	pFirstPersonCamera->Init(XMVectorSet(X_UP, Y_UP, Z_UP, W_UP), width, height, FIRST_PERSON, pPhysXVehicule);
	pThirdPersonCamera->Init(XMVectorSet(X_UP, Y_UP, Z_UP, W_UP), width, height, THIRD_PERSON, pPhysXVehicule);
	pBackCamera->Init(XMVectorSet(X_UP, Y_UP, Z_UP, W_UP), width, height, BACK, pPhysXVehicule);
}

void CameraManager::HandleCameras(CDIManipulateur& inputManager, ECameraType* pCurrentTypeCamera, Camera* pFreeCamera, Camera* pLevelCamera, VehiculeCamera* pFirstPersonCamera, VehiculeCamera* pThirdPersonCamera, VehiculeCamera* pBackCamera, double tempsEcoule) {
	HandleChangementCamera(inputManager, pCurrentTypeCamera);
	if (*pCurrentTypeCamera == FREE) {
		HandleDeplacementpFreeCamera(inputManager, pFreeCamera, tempsEcoule);
		HandleRotationpFreeCamera(inputManager, pFreeCamera, tempsEcoule);
		HandleRotationpFreeCamera(inputManager, pFreeCamera);
	}
	else if (*pCurrentTypeCamera == THIRD_PERSON) {
		pThirdPersonCamera->Update(THIRD_PERSON);
	}
	else if (*pCurrentTypeCamera == FIRST_PERSON) {
		pFirstPersonCamera->Update(FIRST_PERSON);
	}
	else if (*pCurrentTypeCamera == BACK) {
		pBackCamera->Update(BACK);
	}
	else if (*pCurrentTypeCamera == LEVEL) {
		HandleDeplacementpLevelCamera(inputManager, pLevelCamera, tempsEcoule);
	}
}