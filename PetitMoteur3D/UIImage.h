#pragma once
#include "UIElement.h"
class UIImage : public UIElement
{
public :
	UIImage(XMFLOAT2 _position, XMFLOAT2 _size, int k, std::function<void()>& _f) {positionRatio = _position; sizeRatio = _size; key = k; f = _f;}
};

