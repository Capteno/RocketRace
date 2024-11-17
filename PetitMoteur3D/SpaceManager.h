#pragma once

class SpaceManager
{
private:
    SpaceManager() = default;
    ~SpaceManager() = default;

    SpaceManager(const SpaceManager&) = delete;
    SpaceManager& operator=(const SpaceManager&) = delete;

	DirectXMeshObject* pObjectSkybox = nullptr;

public:
    static SpaceManager& GetInstance() {
        static SpaceManager instance;
        return instance;
    }

    void Init();

	void InitSkybox();

	void Cleanup();

};