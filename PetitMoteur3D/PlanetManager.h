#pragma once
class PlanetManager
{
private:
    PlanetManager() = default;
    ~PlanetManager() = default;

    PlanetManager(const PlanetManager&) = delete;
    PlanetManager& operator=(const PlanetManager&) = delete;

public:
    static PlanetManager& GetInstance() {
        static PlanetManager instance;
        return instance;
    }

    void InitAllObjects();
    void InitCenterGravity();
    void InitSphere();
    void InitTunnelAB();
    void InitTunnelBA();
    void InitTunnels();
    void InitBiomeA();
    void InitBiomeB();
    void InitBiomes();

    void ReloadObjects(bool isAtoB);
};

