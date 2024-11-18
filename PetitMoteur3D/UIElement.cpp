#include "stdafx.h"
#include "UIElement.h"

bool UIElement::IsPressed(float x, float y) {
	return isDisplayed && (x >= positionRatio.x) && (x <= positionRatio.x + sizeRatio.x) && (y >= positionRatio.y - sizeRatio.y) && (y <= positionRatio.y);
}