#pragma once

class SpaceManager
{
public:
private:
    SpaceManager() = default;
    ~SpaceManager() = default;

    SpaceManager(const SpaceManager&) = delete;
    SpaceManager& operator=(const SpaceManager&) = delete;

public:
    static SpaceManager& GetInstance() {
        static SpaceManager instance;
        return instance;
    }

    void Init();

	void InitSkybox();

	void Cleanup();

};