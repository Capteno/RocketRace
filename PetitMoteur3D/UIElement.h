#pragma once
#include <string>
#include <functional>
#include "AfficheurTexte.h"
using namespace PM3D;
class UIElement
{
protected:
	XMFLOAT2 positionRatio;
	XMFLOAT2 sizeRatio;
	int key;
public:
	std::function<void()> f;
	bool isDisplayed;
	UIElement() = default;
	virtual ~UIElement() = default;
	virtual void Update(const std::wstring& str) {}
	bool IsPressed(float x, float y);
	int GetKey() { return key; }

};

