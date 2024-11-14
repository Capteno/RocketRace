#include "stdafx.h"
#include "UIElement.h"

UIElement::UIElement(std::unique_ptr<AfficheurTexte> _afficheurTexte, XMINT2 _position, XMINT2 _size, XMINT4 _brushColor, XMINT4 _backgroundColor, std::function<void()>& _f)
	: afficheurTexte(std::move(_afficheurTexte)), position(_position), size(_size), brushColor(_brushColor), backgroundColor(_backgroundColor), isDisplayed(true), f(_f) {}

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

bool UIElement::IsPressed(int x, int y) {
	return isDisplayed && (x >= position.x) && (x <= position.x + size.x) && (y >= position.y - size.y) && (y <= position.y);
}