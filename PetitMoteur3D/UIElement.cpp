#include "stdafx.h"
#include "UIElement.h"

UIElement::UIElement(std::unique_ptr<AfficheurTexte> _afficheurTexte, XMINT4 _brushColor, XMINT4 _backgroundColor)
	: afficheurTexte(std::move(_afficheurTexte)), brushColor(_brushColor), backgroundColor(_backgroundColor), isDisplayed(true) {
	int n = 0;
}

void UIElement::Update(const std::wstring& str) {
	text = str;
	afficheurTexte->Ecrire(str);
}
void UIElement::Hide() {
	afficheurTexte.get()->ChangeBackground(XMINT4(0,0,0,0));
	afficheurTexte.get()->Ecrire(L"");
}
void UIElement::Show() {
	afficheurTexte.get()->ChangeBackground(backgroundColor);
	afficheurTexte.get()->Ecrire(text);
}