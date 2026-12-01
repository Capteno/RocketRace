#pragma once
#include <string>
#include <functional>
#include "UI/AfficheurTexte.h"
using namespace PM3D;
class UIElement
{
protected:
	XMFLOAT2 positionRatio;
	XMFLOAT2 sizeRatio;
	size_t key;
	bool isHovered;
	bool isButton;
public:
	std::function<void()> f;
	bool isDisplayed;
	UIElement() = default;
	virtual ~UIElement() = default;
	// Pas de noexcept sur ces implémentations vides : UITexte les redéfinit avec des appels qui peuvent lever
	virtual void Update(const std::wstring& str) {}
	virtual void ChangeBrushColor(const XMINT4 color) {}
	virtual void HoverAnimation() {}
	virtual void RemoveHoverAnimation() {}
	bool IsPressed(float x, float y) const noexcept;
	bool IsHovered() const noexcept { return isHovered; }
	bool IsButton() const noexcept { return isButton; }
	size_t GetKey() const noexcept { return key; }

};

