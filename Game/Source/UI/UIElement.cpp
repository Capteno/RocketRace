#include "stdafx.h"
#include "UI/UIElement.h"

namespace RocketRace
{
	bool UIElement::IsPressed(float x, float y) const noexcept {
		return isDisplayed && (x >= positionRatio.x) && (x <= positionRatio.x + sizeRatio.x) && (y >= positionRatio.y - sizeRatio.y) && (y <= positionRatio.y);
	}
} // namespace RocketRace
