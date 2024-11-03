#include "stdafx.h"
#include "HandleCameraWithKeyboard.h"

bool HandleCameraWithKeyboard::isVKeyPreviouslyPressed = false;
ECameraType HandleCameraWithKeyboard::lastCamera = THIRD_PERSON;

void HandleCameraWithKeyboard::handleChangementCamera(CDIManipulateur& GestionnaireDeSaisie,  ECameraType* currentTypeCamera) {

	if (GestionnaireDeSaisie.ToucheAppuyee(DIK_L) && *currentTypeCamera != LEVEL) {	// Passer à la level caméra
		*currentTypeCamera = LEVEL;
	}
	else if (GestionnaireDeSaisie.ToucheAppuyee(DIK_F) && *currentTypeCamera != FREE) { // Passer à la free caméra
		*currentTypeCamera = FREE;
	}
	else if (GestionnaireDeSaisie.ToucheAppuyee(DIK_V)) { // Passer à la first / thirs person camera
		if (*currentTypeCamera == LEVEL || *currentTypeCamera == FREE) { // Third Person par défaut si on est en level / free cam
			*currentTypeCamera = FIRST_PERSON;
		}
		else { // Passage de 3ème à 1ère OU 1ère à 3ème
			if (!isVKeyPreviouslyPressed) {
				*currentTypeCamera = (*currentTypeCamera == FIRST_PERSON ? THIRD_PERSON : FIRST_PERSON);
				isVKeyPreviouslyPressed = true;
			}
		}
	}
	else {
		isVKeyPreviouslyPressed = false;
	}

	if (GestionnaireDeSaisie.ToucheAppuyee(DIK_B) && (*currentTypeCamera == FIRST_PERSON || *currentTypeCamera == THIRD_PERSON)) { // Passer à la back caméra
		lastCamera = *currentTypeCamera;
		*currentTypeCamera = BACK;
	}
	if (GestionnaireDeSaisie.ToucheRelachee(DIK_B)) {
		*currentTypeCamera = lastCamera;
	}
}

void HandleCameraWithKeyboard::handleDeplacementFreeCamera(CDIManipulateur& GestionnaireDeSaisie, Camera* camera, const double TempsEcoule) {

	XMVECTOR position = camera->GetPosition();
	XMVECTOR direction = camera->GetDirection();
	float speed = camera->GetSpeed() * TempsEcoule;

	// Déplacements de la caméra en fonction des touches directionnelles
	if (GestionnaireDeSaisie.ToucheAppuyee(DIK_UP)) {
		position += XMVector3Normalize(direction) * speed; // Avancer
	}
	if (GestionnaireDeSaisie.ToucheAppuyee(DIK_DOWN)) {
		position -= XMVector3Normalize(direction) * speed; // Reculer
	}
	if (GestionnaireDeSaisie.ToucheAppuyee(DIK_LEFT)) {
		XMVECTOR left = XMVector3Cross(direction, XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
		position += XMVector3Normalize(left) * speed; // Gauche
	}
	if (GestionnaireDeSaisie.ToucheAppuyee(DIK_RIGHT)) {
		XMVECTOR right = XMVector3Cross(direction, XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
		position -= XMVector3Normalize(right) * speed; // Droite
	}
	// Déplacement vertical
	if (GestionnaireDeSaisie.ToucheAppuyee(DIK_LSHIFT)) {
		position += XMVectorSet(0.0f, speed, 0.0f, 0.0f); // Vers le haut
	}
	if (GestionnaireDeSaisie.ToucheAppuyee(DIK_LCONTROL)) {
		position -= XMVectorSet(0.0f, speed, 0.0f, 0.0f); // Vers le bas
	}

	camera->SetPosition(position);
	camera->Update();
}

void HandleCameraWithKeyboard::handleRotationFreeCamera(CDIManipulateur& GestionnaireDeSaisie, Camera* camera, const double TempsEcoule) {

	const float yawSpeed = camera->GetSpeed() *  TempsEcoule;
	const float pitchSpeed = camera->GetSpeed() * TempsEcoule;

	// Rotation de la caméra avec les touches de direction
	if (GestionnaireDeSaisie.ToucheAppuyee(DIK_A) || GestionnaireDeSaisie.ToucheAppuyee(DIK_Q)) {
		camera->Rotate(TempsEcoule, -yawSpeed, 0.0f); // Rotation gauche
	}
	if (GestionnaireDeSaisie.ToucheAppuyee(DIK_D)) {
		camera->Rotate(TempsEcoule, yawSpeed, 0.0f); // Rotation droite
	}
	if ((GestionnaireDeSaisie.ToucheAppuyee(DIK_W) || GestionnaireDeSaisie.ToucheAppuyee(DIK_Z)) && XMVectorGetY(camera->GetDirection()) < camera->GetDirectionMax_Y()) {
		camera->Rotate(TempsEcoule, 0.0f, -pitchSpeed); // Rotation haut
	}
	if (GestionnaireDeSaisie.ToucheAppuyee(DIK_S) && XMVectorGetY(camera->GetDirection()) > camera->GetDirectionMin_Y()) {
		camera->Rotate(TempsEcoule, 0.0f, pitchSpeed); // Rotation bas
	}

	camera->Update();
}

void HandleCameraWithKeyboard::handleDeplacementLevelCamera(CDIManipulateur& GestionnaireDeSaisie, Camera* camera, const double TempsEcoule) {
	XMVECTOR position = camera->GetPosition();
	const float speed = camera->GetSpeed() * TempsEcoule;

	// Déplacement uniquement sur les axes X et Z (plan horizontal)
	if (GestionnaireDeSaisie.ToucheAppuyee(DIK_RIGHT)) {
		position += XMVectorSet(speed, 0.0f, 0.0f, 0.0f); // Droite
	}
	if (GestionnaireDeSaisie.ToucheAppuyee(DIK_LEFT)) {
		position -= XMVectorSet(speed, 0.0f, 0.0f, 0.0f); // Gauche
	}
	if (GestionnaireDeSaisie.ToucheAppuyee(DIK_UP)) {
		position += XMVectorSet(0.0f, 0.0f, speed, 0.0f); // Avant
	}
	if (GestionnaireDeSaisie.ToucheAppuyee(DIK_DOWN)) {
		position -= XMVectorSet(0.0f, 0.0f, speed, 0.0f); // Arrière
	}

	camera->SetPosition(position);
	camera->Update();
}