#pragma once
#include <string>
#include <functional>
#include "AfficheurTexte.h"
using namespace PM3D;
class UIElement
{
private:
	std::unique_ptr<AfficheurTexte> afficheurTexte;
	XMFLOAT2 positionRatio;
	XMFLOAT2 sizeRatio;
	XMINT4 brushColor;
	XMINT4 backgroundColor;
	std::wstring text;
public:
	std::function<void()> f;
	bool isDisplayed;
	UIElement(std::unique_ptr<AfficheurTexte>, XMFLOAT2, XMFLOAT2, XMINT4, XMINT4, std::function<void()>& _f);
	void Update(const std::wstring& str);
	void Hide();
	void Show();
	bool IsPressed(float x, float y);

	~UIElement() {
		afficheurTexte.reset();
	}
};

