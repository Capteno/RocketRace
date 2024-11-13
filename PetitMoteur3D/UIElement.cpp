#include "stdafx.h"
#include "UIElement.h"

UIElement::UIElement(AfficheurTexte* _afficheurTexte, XMINT4 _brushColor, XMINT4 _backgroundColor)
	: afficheurTexte(_afficheurTexte),  brushColor(_brushColor), backgroundColor(_backgroundColor), isDisplayed(true) {}

void UIElement::Update(const std::wstring& str) {
	text = str;
	afficheurTexte->Ecrire(str);
}
void UIElement::Hide() {
	afficheurTexte->ChangeBackground(XMINT4(0,0,0,0));
	afficheurTexte->Ecrire(L"");
}
void UIElement::Show() {
	afficheurTexte->ChangeBackground(backgroundColor);
	afficheurTexte->Ecrire(text);
}