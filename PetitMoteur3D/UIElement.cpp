#include "stdafx.h"
#include "UIElement.h"

UIElement::UIElement(std::unique_ptr<AfficheurTexte> _afficheurTexte, XMFLOAT2 _position, XMFLOAT2 _size, XMINT4 _brushColor, XMINT4 _backgroundColor, std::function<void()>& _f)
	: afficheurTexte(std::move(_afficheurTexte)), positionRatio(_position), sizeRatio(_size), brushColor(_brushColor), backgroundColor(_backgroundColor), isDisplayed(true), f(_f) {}

void UIElement::Update(const std::wstring& str) {
	text = str;
	afficheurTexte->Ecrire(str);
}
void UIElement::Hide() {
	afficheurTexte.get()->ChangeBackground(XMINT4(0,0,0,0));
	afficheurTexte.get()->Ecrire(L"");
	isDisplayed = false;
}
void UIElement::Show() {
	afficheurTexte.get()->ChangeBackground(backgroundColor);
	afficheurTexte.get()->Ecrire(text);
	isDisplayed = true;
}

bool UIElement::IsPressed(float x, float y) {
	return isDisplayed && (x >= positionRatio.x) && (x <= positionRatio.x + sizeRatio.x) && (y >= positionRatio.y - sizeRatio.y) && (y <= positionRatio.y);
}