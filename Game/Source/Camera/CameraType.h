#pragma once

#include <cstddef>
#include <cstdint>
#include <iterator>

namespace RocketRace
{
	enum class CameraType : uint8_t
	{
		Free,
		Level,
		FirstPerson,
		ThirdPerson,
		Back,
		Count
	};

	constexpr size_t cameraTypeCount = static_cast<size_t>(CameraType::Count);

	constexpr size_t ToIndex(CameraType cameraType) { return static_cast<size_t>(cameraType); }

	// Nom affiché dans ImGui
	constexpr const char* ToString(CameraType cameraType)
	{
		constexpr const char* names[] = { "Free", "Level", "First person", "Third person", "Back" };
		static_assert(std::size(names) == cameraTypeCount, "Un nom par CameraType");
		return names[ToIndex(cameraType)];
	}
} // namespace RocketRace
