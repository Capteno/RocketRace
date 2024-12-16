#pragma once

class BonusMalusManager
{
private:
	int timePixelisation;
	int timeResize;
	int timeColorEffect;

	bool isFullScreen;

	BonusMalusManager() = default;
	~BonusMalusManager() = default;

	BonusMalusManager(BonusMalusManager const&) = delete;
	void operator=(BonusMalusManager const&) = delete;

public:

	static BonusMalusManager& GetInstance() {
		static BonusMalusManager instance;
		return instance;
	}

	

	void init();

	void resize();
	void pixelisation();
	void colorEffect();

	void update();


};