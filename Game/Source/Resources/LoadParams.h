#pragma once

#include <string>

namespace RocketRace
{
	class LoadParams {
	public:
		LoadParams() noexcept
		{
			isCullingInverted = true;
			isLeftHanded = false;
		}

		LoadParams(std::string file, std::string path)
			: fileName(file), pathName(path)
		{
			isCullingInverted = true;
			isLeftHanded = false;
		}

		LoadParams(std::string file, std::string path, bool isInvertedCulling, bool isLeftHandedSystem)
			: fileName(file), pathName(path), isCullingInverted(isInvertedCulling), isLeftHanded(isLeftHandedSystem)
		{
		}

		std::string fileName;
		std::string pathName;
		bool isCullingInverted;
		bool isLeftHanded;
	};
} // namespace RocketRace
