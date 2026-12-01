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

	static BonusMalusManager& GetInstance() noexcept {
		static BonusMalusManager instance;
		return instance;
	}

	int GetResizeTime() const noexcept			{ return timeResize; }
	int GetPixelisationTime() const noexcept		{ return timePixelisation; }
	int GetColorEffectTime() const noexcept		{ return timeColorEffect; }
	int GetNightTime() const noexcept			{ return timeNight; }

	void Init() noexcept;
	void Reset() noexcept;

	void Resize();
	void Pixelisation() noexcept;
	void ColorEffect() noexcept;
	void Night() noexcept;
	void Boost() noexcept;
	void SuperBoost() noexcept;
	void SuperSuperBoost() noexcept;

	void Update();
};