#pragma once

#include "CDIManipulateur.h"
#include "Camera.h"

class HandleCameraWithKeyboard
{
private:
	static bool isVKeyPreviouslyPressed;
	static ECameraType lastCamera;
public:
	HandleCameraWithKeyboard() = default;
	void handleChangementCamera(CDIManipulateur& GestionnaireDeSaisie, ECameraType* currentTypeCamera);
	void handleDeplacementFreeCamera(CDIManipulateur& GestionnaireDeSaisie, Camera* camera, const double TempsEcoule);
	void handleRotationFreeCamera(CDIManipulateur& GestionnaireDeSaisie, Camera* camera, const double TempsEcoule);
	void handleDeplacementLevelCamera(CDIManipulateur& GestionnaireDeSaisie, Camera* camera, const double TempsEcoule);
};