#pragma once
#include "UI/AfficheurSprite.h"

#include <memory>

namespace PM3D
{
	class LoadingScreen
	{
		int width = 0;
		int height = 0;
		~LoadingScreen() = default;

		std::unique_ptr<AfficheurSprite> mesh;

	public:
		static LoadingScreen& GetInstance() noexcept {
			static LoadingScreen instance;
			return instance;
		}
		void SetMesh(std::unique_ptr<AfficheurSprite> _mesh) noexcept {
			mesh = std::move(_mesh);
		}
		void Init();
		void Quit() noexcept;
		void Draw();
	};
} // namespace PM3D
