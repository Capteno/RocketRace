#pragma once

class BonusMalusManager
{
private:
	int timePixelisation;
	int timeResize;
	int timeColorEffect;

	bool isFullScreen;
	int previousPosX;
	int previousPosY;
	int previousWidth;
	int previousHeight;

	BonusMalusManager() = default;
	~BonusMalusManager() = default;

	BonusMalusManager(BonusMalusManager const&) = delete;
	void operator=(BonusMalusManager const&) = delete;

public:

	static BonusMalusManager& GetInstance() {
		static BonusMalusManager instance;
		return instance;
	}

	int GetResizeTime() { return timeResize; }
	int GetPixelisationTime() { return timePixelisation; }
	int GetColorEffectTime() { return timeColorEffect; }

	void init();

	void resize();
	void pixelisation();
	void colorEffect();

	void update();


};