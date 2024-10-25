#pragma once

#include "CDIManipulateur.h"
#include "CCamera.h"

class HandleCameraWithKeyboard
{
private:
	static bool isCKeyPreviouslyPressed;
public:
	HandleCameraWithKeyboard() = default;
	void handleChangementCamera(CDIManipulateur& GestionnaireDeSaisie, ECameraType* currentTypeCamera);
	void handleDeplacementFreeCamera(CDIManipulateur& GestionnaireDeSaisie, CCamera* camera, const double TempsEcoule);
	void handleRotationFreeCamera(CDIManipulateur& GestionnaireDeSaisie, CCamera* camera, const double TempsEcoule);
	void handleDeplacementLevelCamera(CDIManipulateur& GestionnaireDeSaisie, CCamera* camera, const double TempsEcoule);
};