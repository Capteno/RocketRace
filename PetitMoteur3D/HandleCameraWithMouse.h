#pragma once

#include "CDIManipulateur.h"
#include "Camera.h"

class HandleCameraWithMouse
{
public:
	HandleCameraWithMouse() = default;
	void handleRotationFreeCamera(CDIManipulateur& GestionnaireDeSaisie, Camera* camera);
};