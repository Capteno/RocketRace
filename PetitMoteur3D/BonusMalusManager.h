#pragma once

class BonusMalusManager
{
private:
	int timePixelisation;
	int timeResize;
	int timeColorEffect;
	int timeNight;

	int timeBoost;
	int timeSuperBoost;
	int timeSuperSuperBoost;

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

	int GetResizeTime()			{ return timeResize; }
	int GetPixelisationTime()	{ return timePixelisation; }
	int GetColorEffectTime()	{ return timeColorEffect; }
	int GetNightTime()			{ return timeNight; }

	void Init();
	void Reset();

	void Resize();
	void Pixelisation();
	void ColorEffect();
	void Night();
	void Boost();
	void SuperBoost();
	void SuperSuperBoost();

	void Update();
};