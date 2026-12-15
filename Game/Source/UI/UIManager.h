#pragma once

#include "MeshObject/Object3D.h"
#include "UI/SpriteRenderer.h"
#include "UI/TextRenderer.h"
#include "UI/UIElement.h"
#include "Utils/Singleton.h"

#include <gdiplus.h>

#include <chrono>
#include <functional>
#include <map>
#include <memory>
#include <string>

namespace RocketRace
{
	class UIManager : public Singleton<UIManager>
	{
	private:
		// En premier : alignés sur 16 octets (SIMD), ils évitent ainsi un trou de remplissage après les membres plus petits
		DirectX::XMMATRIX matViewProj = DirectX::XMMATRIX();
		DirectX::XMVECTOR camPosition = DirectX::XMVECTOR();

		// Éléments de l'interface par identifiant : sprites et textes (spriteRenderer), barres (barRenderer)
		std::map < std::string, std::unique_ptr<UIElement>> uiObjects;
		std::map<std::string, std::unique_ptr<UIElement>> uiBars;

		// Doit vivre aussi longtemps que les polices créées à partir d'elle (déclarée avant fonts : détruite après)
		std::unique_ptr<Gdiplus::PrivateFontCollection> fontCollection;
		std::unique_ptr<Gdiplus::Font> font;
		std::map<std::string, std::unique_ptr<Gdiplus::Font>> fonts;
		int width = 0;
		int height = 0;
		int originalWidth = 0;
		int originalHeight = 0;
		// Echelle fenetre / resolution de reference, en flottant (evite la troncature de la division entiere)
		float ScaleX() const noexcept { return static_cast<float>(width) / originalWidth; }
		float ScaleY() const noexcept { return static_cast<float>(height) / originalHeight; }
		std::unique_ptr<SpriteRenderer> barRenderer;		// toutes les barres (shader "Bar")
		bool isFirstEndScreenCall = true;
		std::vector<std::pair<std::unique_ptr<Object3D>, std::pair<int, int>>>  obstaclesMiniMap;      // Obstacles
		bool isDisplayed = true;

		bool isFirstHover = true;

		std::chrono::duration<float> countdown = std::chrono::duration<float>(0.0f);
		std::chrono::steady_clock::time_point startTime;
		std::unique_ptr<TextRenderer> timeHalfTurnText;
		float timeHalfTurn = 0.0f;

		std::unique_ptr<SpriteRenderer> spriteRenderer;	// images, textes et boutons

	public:
		SpriteRenderer* GetSpriteRenderer() noexcept { return spriteRenderer.get(); }

		DirectX::XMMATRIX GetMatViewProj() noexcept { return matViewProj; }
		DirectX::XMVECTOR GetPosition() noexcept { return camPosition; }

		void SetFont(std::unique_ptr<Gdiplus::Font> newFont) noexcept {
			font = std::move(newFont);
		}
		void AddFont(std::string id, std::unique_ptr<Gdiplus::Font> newFont) {
			fonts.insert(std::pair{ id, std::move(newFont) });
		}
		void UpdateSize(int w, int h) noexcept {
			width = w;
			height = h;
		}
		void ResetCountdown() noexcept {startTime = std::chrono::steady_clock::time_point();}
		void HideAllUI() noexcept { isDisplayed = false; }
		void ShowAllUI() noexcept { isDisplayed = true; }

		void UpdateUIText(std::string id, const std::wstring& text) { if (uiObjects.find(id) != uiObjects.end())  uiObjects[id]->Update(text); }
		void UpdateUITextColor(std::string id, DirectX::XMINT4 color) { if (uiObjects.find(id) != uiObjects.end())  uiObjects[id]->ChangeBrushColor(color); }
		void HideUIObject(std::string id) { if (uiObjects.find(id) != uiObjects.end()) { spriteRenderer->Hide(uiObjects[id]->GetKey()); uiObjects[id]->isDisplayed = false; } }
		void ShowUIObject(std::string id) { if (uiObjects.find(id) != uiObjects.end()) { spriteRenderer->Show(uiObjects[id]->GetKey()); uiObjects[id]->isDisplayed = true; } }
		void MoveUIObject(std::string id, float newX, float newY) { if (uiObjects.find(id) != uiObjects.end()) { spriteRenderer->Move(uiObjects[id]->GetKey(), newX, newY); } }
		void RotateUIObject(std::string id, float angle) { if (uiObjects.find(id) != uiObjects.end()) { spriteRenderer->Rotate(uiObjects[id]->GetKey(), angle); } }
		void HideUIBar(std::string id) { if (uiBars.find(id) != uiBars.end()) { barRenderer->Hide(uiBars[id]->GetKey()); uiBars[id]->isDisplayed = false; } }
		void ShowUIBar(std::string id) { if (uiBars.find(id) != uiBars.end()) { barRenderer->Show(uiBars[id]->GetKey()); uiBars[id]->isDisplayed = true; } }
		void MoveUIBar(std::string id, float newX, float newY) { if (uiBars.find(id) != uiBars.end()) { barRenderer->Move(uiBars[id]->GetKey(), newX, newY); } }
		void UpdateUIBar(std::string id, float percentage) { if (uiBars.find(id) != uiBars.end()) barRenderer->SetPercentage(uiBars[id]->GetKey(), percentage); }
		void UpdateMiniMap();

		void Init();
		void AddUIText(std::string id, DirectX::XMINT2 position, DirectX::XMINT2 size, DirectX::XMINT4 newBrushColor, DirectX::XMINT4 newBackgroundColor, std::string fontId, AlignmentLine, AlignmentCol, const std::function<void()>& action = nullptr);
		void AddUIImage(std::string id, DirectX::XMINT2 position, DirectX::XMINT2 size, std::string texture, const std::function<void()>& action = nullptr);
		void AddUIBar(std::string id, DirectX::XMINT2 position, DirectX::XMINT2 size, std::string texture, const std::function<void()>& action = nullptr);
		void HandleInputs();
		void UpdateUI();
		void DetectClickOnButton(long x, long y);
		void DetectHoverOnButton(long x, long y);
		void Render();
		void UpdateBonusMalusUI();
		ID3D11ShaderResourceView* GetTextureTimeHalfTurn() noexcept { return (timeHalfTurn > 0.0f) ? timeHalfTurnText->GetTextureView() : nullptr; }
		void UpdateTimeHalfTurn();
		void ResetTimeHalfTurn() noexcept { timeHalfTurn = 0.0f; }

	};
} // namespace RocketRace
