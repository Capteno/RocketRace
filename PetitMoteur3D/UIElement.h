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
	bool isHovered;
	bool isButton;
public:
	std::function<void()> f;
	bool isDisplayed;
	UIElement() = default;
	virtual ~UIElement() = default;
	virtual void Update(const std::wstring& str) {}
	virtual void ChangeBrushColor(const XMINT4 color) {}
	virtual void HoverAnimation() {}
	virtual void RemoveHoverAnimation() {}
	bool IsPressed(float x, float y);
	bool IsHovered() { return isHovered; }
	bool IsButton() { return isButton; }
	int GetKey() { return key; }

};

