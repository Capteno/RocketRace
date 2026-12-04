#pragma once
#include "UI/SpriteRenderer.h"

#include <memory>

namespace RocketRace
{
	class LoadingScreen
	{
		int width = 0;
		int height = 0;
		~LoadingScreen() = default;

		std::unique_ptr<SpriteRenderer> mesh;

	public:
		static LoadingScreen& GetInstance() noexcept {
			static LoadingScreen instance;
			return instance;
		}
		void SetMesh(std::unique_ptr<SpriteRenderer> _mesh) noexcept {
			mesh = std::move(_mesh);
		}
		void Init();
		void Quit() noexcept;
		void Draw();
	};
} // namespace RocketRace
