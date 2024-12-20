#pragma once

#include <map>
#include <string>
#include <chrono>
#include "AfficheurSprite.h"
#include "AfficheurTexte.h"
#include "ParticleSystem.h"
#include "UIElement.h"
#include "GameObject/DirectXMeshObject.h"
#include "RenderManager.h"
using namespace PM3D;
enum AlignmentLine { TOP, BOT, CENTERLINE };
enum AlignmentCol { LEFT, RIGHT, CENTERCOL };
class UIManager : public DirectXMeshObject
{
private:
    UIManager() = default;
    ~UIManager() {
        for (auto& ui : uiObjects) {
            if (ui.second != nullptr) {



                delete ui.second;
                ui.second = nullptr;
            }
        }
        uiObjects.clear();
        for (auto& miniMapObject : obstaclesMiniMap) {
            if (miniMapObject.first != nullptr) {
                delete miniMapObject.first;
            }
        }
        bar->~AfficheurSprite();
    }

    UIManager(const UIManager&) = delete;
    UIManager& operator=(const UIManager&) = delete;

    // Stockage des objets mesh
    std::map<std::string, UIElement*> uiObjects;
    std::map<std::string, UIElement*> uiBars;

    std::unique_ptr<Gdiplus::Font> font;
    std::map<std::string, std::unique_ptr<Gdiplus::Font>> fonts;
    int width;
    int height;
    int originalWidth;
    int originalHeight;
    XMVECTOR camPosition;
    XMMATRIX matViewProj;
    std::unique_ptr<AfficheurSprite> bar;
    bool firstCallEndscreen = true;
    std::unordered_map<DirectXMeshObject*, std::pair<int, int>>  obstaclesMiniMap;      // Obstacles
    bool isDisplayed = true;

    bool isFirstHover = true;

    std::chrono::duration<double> countdown;
    std::chrono::steady_clock::time_point startTime;
    std::unique_ptr<AfficheurTexte> timeHalfTurnText;
    double timeHalfTurn;
    
public:
    static UIManager& GetInstance() {
        static UIManager instance;
        return instance;
    }

    Objet3D* GetMesh() { return mesh.get(); }

    XMMATRIX GetMatViewProj() { return matViewProj; }
    XMVECTOR GetPosition() { return camPosition; }

    void SetMesh(std::unique_ptr<AfficheurSprite> _mesh){
        mesh = std::move(_mesh);
    }
    void SetFont(std::unique_ptr<Gdiplus::Font> _font) {
        font = std::move(_font);
    }
    void AddFont(std::string id, std::unique_ptr<Gdiplus::Font> _font) {
        fonts.insert(std::pair{ id, std::move(_font) });
    }
    void UpdateSize(int w, int h) {
        width = w;
        height = h;
    }
    void ResetCountdown(){startTime = std::chrono::high_resolution_clock::time_point();}
    void HideAllUI() { isDisplayed = false; }
    void ShowAllUI() { isDisplayed = true; }

    void UpdateUIText(std::string id, std::wstring& text) { if (uiObjects.find(id) != uiObjects.end())  uiObjects[id]->Update(text); }
    void UpdateUITextColor(std::string id, XMINT4 color) { if (uiObjects.find(id) != uiObjects.end())  uiObjects[id]->ChangeBrushColor(color); }
    void HideUIObject(std::string id) { if (uiObjects.find(id) != uiObjects.end()) { mesh->Hide(uiObjects[id]->GetKey()); uiObjects[id]->isDisplayed = false; } }
    void ShowUIObject(std::string id) { if (uiObjects.find(id) != uiObjects.end()) { mesh->Show(uiObjects[id]->GetKey()); uiObjects[id]->isDisplayed = true; } }
    void MoveUIObject(std::string id, int newX, int newY) { if (uiObjects.find(id) != uiObjects.end()) { mesh->Move(uiObjects[id]->GetKey(), newX, newY); } }
    void RotateUIObject(std::string id, float angle) { if (uiObjects.find(id) != uiObjects.end()) { mesh->Rotate(uiObjects[id]->GetKey(), angle); } }
    void HideUIBar(std::string id) { if (uiBars.find(id) != uiBars.end()) { bar->Hide(uiBars[id]->GetKey()); uiBars[id]->isDisplayed = false; } }
    void ShowUIBar(std::string id) { if (uiBars.find(id) != uiBars.end()) { bar->Show(uiBars[id]->GetKey()); uiBars[id]->isDisplayed = true; } }
    void MoveUIBar(std::string id, int newX, int newY) { if (uiBars.find(id) != uiBars.end()) { bar->Move(uiBars[id]->GetKey(), newX, newY); } }
    void UpdateUIBar(std::string id, float val) { if (uiBars.find(id) != uiBars.end())
        bar->Update(uiBars[id]->GetKey(), val); }
    void UpdateMiniMap();

    void Init();
    void AddUIText(std::string id, XMINT2 position, XMINT2 size, XMINT4 _brushColor, XMINT4 _backgroundColor, std::string fontId, AlignmentLine, AlignmentCol, std::function<void()>& _f);
    void AddUIText(std::string id, XMINT2 position, XMINT2 size, XMINT4 _brushColor, XMINT4 _backgroundColor, std::string fontId, AlignmentLine, AlignmentCol);
    void AddUIImage(std::string id, XMINT2 position, XMINT2 size, std::string texture, std::function<void()>& _f);
    void AddUIBar(std::string id, XMINT2 position, XMINT2 size, std::string texture, std::function<void()>& _f);
    void HandleInputs();
    void UpdateUI();
    void DetectClickOnButton(long x, long y);
    void DetectHoverOnButton(long x, long y);
    void Render();
    void UpdateBonusMalusUI();
    ID3D11ShaderResourceView* GetTextureTimeHalfTurn() { return (timeHalfTurn > 0) ? timeHalfTurnText->GetTextureView() : nullptr; }
    void UpdateTimeHalfTurn();
    void ResetTimeHalfTurn() { timeHalfTurn = 0; }


};
