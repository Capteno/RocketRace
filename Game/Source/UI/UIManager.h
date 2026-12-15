#pragma once

#include "MeshObject/Drawable.h"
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
	public:
		// Identifiants des éléments de l'interface : une faute de frappe ne compile pas
		enum class ObjectId {
			Skull, Car,
			Resize, Pixelation, RainbowOutline, Night,
			MiniMapArrow,
			Countdown, Chrono, Speed, SpeedPanel, SpeedArrow,
			PauseButton, PauseBackground, PauseTitle, ResumeButton, RestartButton, QuitButton, FullScreenButton,
			SoundBackground, SoundPlus, SoundPlusDisabled, SoundIcon, SoundMinus, SoundMinusDisabled,
			TitleScreen, PlayButton,
			EndScreen, EndScreenTitle, PlayAgainButton, EndScreenTime, BestScore, NewBestScore,
		};
		enum class BarId { Storm, Resize, Pixelation, RainbowOutline, Night };
		enum class FontId { Regular, Big, VeryBig, Gigantic };

	private:
		// En premier : alignés sur 16 octets (SIMD), ils évitent ainsi un trou de remplissage après les membres plus petits
		DirectX::XMMATRIX matViewProj = DirectX::XMMATRIX();
		DirectX::XMVECTOR camPosition = DirectX::XMVECTOR();

		// Éléments de l'interface par identifiant : sprites et textes (spriteRenderer), barres (barRenderer)
		std::map<ObjectId, std::unique_ptr<UIElement>> uiObjects;
		std::map<BarId, std::unique_ptr<UIElement>> uiBars;

		// Doit vivre aussi longtemps que les polices créées à partir d'elle (déclarée avant fonts : détruite après)
		std::unique_ptr<Gdiplus::PrivateFontCollection> fontCollection;
		std::unique_ptr<Gdiplus::Font> font;
		std::map<FontId, std::unique_ptr<Gdiplus::Font>> fonts;
		int width = 0;
		int height = 0;
		int originalWidth = 0;
		int originalHeight = 0;
		// Echelle fenetre / resolution de reference, en flottant (evite la troncature de la division entiere)
		float ScaleX() const noexcept { return static_cast<float>(width) / originalWidth; }
		float ScaleY() const noexcept { return static_cast<float>(height) / originalHeight; }
		std::unique_ptr<SpriteRenderer> barRenderer;		// toutes les barres (shader "Bar")
		bool isFirstEndScreenCall = true;
		std::vector<std::pair<std::unique_ptr<Drawable>, std::pair<int, int>>>  obstaclesMiniMap;      // Obstacles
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
		void AddFont(FontId id, std::unique_ptr<Gdiplus::Font> newFont) {
			fonts.try_emplace(id, std::move(newFont));
		}
		void UpdateSize(int w, int h) noexcept {
			width = w;
			height = h;
		}
		void ResetCountdown() noexcept {startTime = std::chrono::steady_clock::time_point();}
		void HideAllUI() noexcept { isDisplayed = false; }
		void ShowAllUI() noexcept { isDisplayed = true; }

		// at() : un élément jamais créé lève une exception au lieu d'être ignoré en silence
		void UpdateUIText(ObjectId id, const std::wstring& text) { uiObjects.at(id)->Update(text); }
		void UpdateUITextColor(ObjectId id, DirectX::XMINT4 color) { uiObjects.at(id)->ChangeBrushColor(color); }
		void HideUIObject(ObjectId id) { UIElement& object = *uiObjects.at(id); spriteRenderer->Hide(object.GetKey()); object.isDisplayed = false; }
		void ShowUIObject(ObjectId id) { UIElement& object = *uiObjects.at(id); spriteRenderer->Show(object.GetKey()); object.isDisplayed = true; }
		void MoveUIObject(ObjectId id, float newX, float newY) { spriteRenderer->Move(uiObjects.at(id)->GetKey(), newX, newY); }
		void RotateUIObject(ObjectId id, float angle) { spriteRenderer->Rotate(uiObjects.at(id)->GetKey(), angle); }
		void HideUIBar(BarId id) { UIElement& bar = *uiBars.at(id); barRenderer->Hide(bar.GetKey()); bar.isDisplayed = false; }
		void ShowUIBar(BarId id) { UIElement& bar = *uiBars.at(id); barRenderer->Show(bar.GetKey()); bar.isDisplayed = true; }
		void MoveUIBar(BarId id, float newX, float newY) { barRenderer->Move(uiBars.at(id)->GetKey(), newX, newY); }
		void UpdateUIBar(BarId id, float percentage) { barRenderer->SetPercentage(uiBars.at(id)->GetKey(), percentage); }
		void UpdateMiniMap();

		void Init();
		void AddUIText(ObjectId id, DirectX::XMINT2 position, DirectX::XMINT2 size, DirectX::XMINT4 newBrushColor, DirectX::XMINT4 newBackgroundColor, FontId fontId, AlignmentLine, AlignmentCol, const std::function<void()>& action = nullptr);
		void AddUIImage(ObjectId id, DirectX::XMINT2 position, DirectX::XMINT2 size, std::string texture, const std::function<void()>& action = nullptr);
		void AddUIBar(BarId id, DirectX::XMINT2 position, DirectX::XMINT2 size, std::string texture, const std::function<void()>& action = nullptr);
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
