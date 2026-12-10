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

		std::unique_ptr<SpriteRenderer> mesh;

	public:
		void SetMesh(std::unique_ptr<SpriteRenderer> newMesh) noexcept {
			mesh = std::move(newMesh);
		}
		void Init();
		void Quit() noexcept;
		void Draw();
	};
} // namespace RocketRace
