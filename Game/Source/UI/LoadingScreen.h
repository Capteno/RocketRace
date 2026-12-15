#pragma once
#include "UI/SpriteRenderer.h"
#include "Utils/Singleton.h"

#include <memory>

namespace RocketRace
{
	class LoadingScreen : public Singleton<LoadingScreen>
	{
		int width = 0;
		int height = 0;

		std::unique_ptr<SpriteRenderer> spriteRenderer;

	public:
		void Init();
		void Quit() noexcept;
		void Draw();
	};
} // namespace RocketRace
