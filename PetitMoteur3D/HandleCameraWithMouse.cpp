#include "stdafx.h"
#include "HandleCameraWithMouse.h"

void HandleCameraWithMouse::handleRotationFreeCamera(CDIManipulateur& GestionnaireDeSaisie, CCamera* camera) {

	if ((GestionnaireDeSaisie.EtatSouris().rgbButtons[0] & 0x80)) {
		float dx = static_cast<float>(GestionnaireDeSaisie.EtatSouris().lX) * camera->GetSensibility_X();
		float dy = static_cast<float>(GestionnaireDeSaisie.EtatSouris().lY) * camera->GetSensibility_Y();

		const float sensitivity = XM_PI * 0.5f / 180.0f;

		// Rotation autour de l'axe Y (gauche-droite)
		XMVECTOR rotationAxisY = XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);
		XMVECTOR quaternionY = XMQuaternionRotationAxis(rotationAxisY, sensitivity * dx);
		camera->SetDirection(XMVector3Rotate(camera->GetDirection(), quaternionY));

		// Rotation autour de l'axe X (haut-bas) avec la normale
		XMVECTOR viewY = XMVector3Cross(camera->GetDirection(), XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
		XMVECTOR quaternionX = XMQuaternionRotationAxis(-viewY, sensitivity * dy);
		camera->SetDirection(XMVector3Rotate(camera->GetDirection(), quaternionX));

		// Normaliser la direction pour éviter les erreurs numériques
		camera->SetDirection(XMVector3Normalize(camera->GetDirection()));
	}
	camera->Update();
}