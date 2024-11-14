#pragma once
#include <string>
#include "AfficheurTexte.h"
using namespace PM3D;
class UIElement
{
private:
	std::unique_ptr<AfficheurTexte> afficheurTexte;
	XMINT4 brushColor;
	XMINT4 backgroundColor;
	std::wstring text;
public:
	bool isDisplayed;
	UIElement(std::unique_ptr<AfficheurTexte>, XMINT4, XMINT4);
	void Update(const std::wstring& str);
	void Hide();
	void Show();
};

