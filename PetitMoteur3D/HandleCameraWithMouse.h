#pragma once

#include "CDIManipulateur.h"
#include "CCamera.h"

class HandleCameraWithMouse
{
public:
	HandleCameraWithMouse() = default;
	void handleRotationFreeCamera(CDIManipulateur& GestionnaireDeSaisie, CCamera* camera);
};