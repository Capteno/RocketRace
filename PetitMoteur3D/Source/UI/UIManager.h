#pragma once

#include "GameObject/DirectXMeshObject.h"
#include "MeshObject/Objet3D.h"
#include "UI/AfficheurSprite.h"
#include "UI/AfficheurTexte.h"
#include "UI/UIElement.h"

#include <gdiplus.h>

#include <chrono>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <unordered_map>

namespace PM3D
{
    enum AlignmentLine { TOP, BOT, CENTERLINE };
    enum AlignmentCol { LEFT, RIGHT, CENTERCOL };
    class UIManager
    {
    private:
        UIManager() = default;
        ~UIManager() {
            uiObjects.clear();
            obstaclesMiniMap.clear();
        }

        UIManager(const UIManager&) = delete;
        UIManager& operator=(const UIManager&) = delete;

        // Stockage des objets mesh
        std::map < std::string, std::unique_ptr<UIElement>> uiObjects;
        std::map<std::string, std::unique_ptr<UIElement>> uiBars;

        std::unique_ptr<Gdiplus::Font> font;
        std::map<std::string, std::unique_ptr<Gdiplus::Font>> fonts;
        int width = 0;
        int height = 0;
        int originalWidth = 0;
        int originalHeight = 0;
        // Echelle fenetre / resolution de reference, en flottant (evite la troncature de la division entiere)
        float ScaleX() const noexcept { return static_cast<float>(width) / originalWidth; }
        float ScaleY() const noexcept { return static_cast<float>(height) / originalHeight; }
        DirectX::XMVECTOR camPosition = DirectX::XMVECTOR();
        DirectX::XMMATRIX matViewProj = DirectX::XMMATRIX();
        std::unique_ptr<AfficheurSprite> bar;
        bool firstCallEndscreen = true;
        std::unordered_map<std::unique_ptr<DirectXMeshObject>, std::pair<int, int>>  obstaclesMiniMap;      // Obstacles
        bool isDisplayed = true;

        bool isFirstHover = true;

        std::chrono::duration<float> countdown = std::chrono::duration<float>(0.0f);
        std::chrono::steady_clock::time_point startTime;
        std::unique_ptr<AfficheurTexte> timeHalfTurnText;
        float timeHalfTurn = 0.0f;

        std::unique_ptr<AfficheurSprite> mesh;

    public:
        static UIManager& GetInstance() {
            static UIManager instance;
            return instance;
        }

        Objet3D* GetMesh() noexcept { return mesh.get(); }

        DirectX::XMMATRIX GetMatViewProj() noexcept { return matViewProj; }
        DirectX::XMVECTOR GetPosition() noexcept { return camPosition; }

        void SetMesh(std::unique_ptr<AfficheurSprite> _mesh) noexcept {
            mesh = std::move(_mesh);
        }
        void SetFont(std::unique_ptr<Gdiplus::Font> _font) noexcept {
            font = std::move(_font);
        }
        void AddFont(std::string id, std::unique_ptr<Gdiplus::Font> _font) {
            fonts.insert(std::pair{ id, std::move(_font) });
        }
        void UpdateSize(int w, int h) noexcept {
            width = w;
            height = h;
        }
        void ResetCountdown() noexcept {startTime = std::chrono::high_resolution_clock::time_point();}
        void HideAllUI() noexcept { isDisplayed = false; }
        void ShowAllUI() noexcept { isDisplayed = true; }

        void UpdateUIText(std::string id, const std::wstring& text) { if (uiObjects.find(id) != uiObjects.end())  uiObjects[id]->Update(text); }
        void UpdateUITextColor(std::string id, DirectX::XMINT4 color) { if (uiObjects.find(id) != uiObjects.end())  uiObjects[id]->ChangeBrushColor(color); }
        void HideUIObject(std::string id) { if (uiObjects.find(id) != uiObjects.end()) { mesh->Hide(uiObjects[id]->GetKey()); uiObjects[id]->isDisplayed = false; } }
        void ShowUIObject(std::string id) { if (uiObjects.find(id) != uiObjects.end()) { mesh->Show(uiObjects[id]->GetKey()); uiObjects[id]->isDisplayed = true; } }
        void MoveUIObject(std::string id, float newX, float newY) { if (uiObjects.find(id) != uiObjects.end()) { mesh->Move(uiObjects[id]->GetKey(), newX, newY); } }
        void RotateUIObject(std::string id, float angle) { if (uiObjects.find(id) != uiObjects.end()) { mesh->Rotate(uiObjects[id]->GetKey(), angle); } }
        void HideUIBar(std::string id) { if (uiBars.find(id) != uiBars.end()) { bar->Hide(uiBars[id]->GetKey()); uiBars[id]->isDisplayed = false; } }
        void ShowUIBar(std::string id) { if (uiBars.find(id) != uiBars.end()) { bar->Show(uiBars[id]->GetKey()); uiBars[id]->isDisplayed = true; } }
        void MoveUIBar(std::string id, float newX, float newY) { if (uiBars.find(id) != uiBars.end()) { bar->Move(uiBars[id]->GetKey(), newX, newY); } }
        void UpdateUIBar(std::string id, float val) { if (uiBars.find(id) != uiBars.end())
            bar->Update(uiBars[id]->GetKey(), val); }
        void UpdateMiniMap();

        void Init();
        void AddUIText(std::string id, DirectX::XMINT2 position, DirectX::XMINT2 size, DirectX::XMINT4 _brushColor, DirectX::XMINT4 _backgroundColor, std::string fontId, AlignmentLine, AlignmentCol, std::function<void()>& _f);
        void AddUIText(std::string id, DirectX::XMINT2 position, DirectX::XMINT2 size, DirectX::XMINT4 _brushColor, DirectX::XMINT4 _backgroundColor, std::string fontId, AlignmentLine, AlignmentCol);
        void AddUIImage(std::string id, DirectX::XMINT2 position, DirectX::XMINT2 size, std::string texture, std::function<void()>& _f);
        void AddUIBar(std::string id, DirectX::XMINT2 position, DirectX::XMINT2 size, std::string texture, std::function<void()>& _f);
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
} // namespace PM3D
