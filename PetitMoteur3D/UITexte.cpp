#include "stdafx.h"
#include "UITexte.h"

UITexte::UITexte(std::unique_ptr<AfficheurTexte> _afficheurTexte, XMFLOAT2 _position, XMFLOAT2 _size, XMINT4 _brushColor, XMINT4 _backgroundColor, int k, std::function<void()>& _f)
	: afficheurTexte(std::move(_afficheurTexte)), brushColor(_brushColor), backgroundColor(_backgroundColor){
	positionRatio = _position;
	sizeRatio = _size;
	isDisplayed = true;
	key = k;
	f = _f;
}
void UITexte::Update(const std::wstring& str) {
	text = str;
	afficheurTexte->Ecrire(str);
}
