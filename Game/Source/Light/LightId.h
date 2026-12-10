#pragma once

#include <cstddef>
#include <cstdint>
#include <iterator>

namespace RocketRace
{
	enum class LightId : uint8_t
	{
		Sun,
		Moon,
		Spot1,
		Spot2,
		Spot3,
		HeadlightL,
		HeadlightR,
		FloodlightL,
		FloodlightR,
		Count
	};

	constexpr size_t lightCount = static_cast<size_t>(LightId::Count);

	constexpr size_t ToIndex(LightId lightId) { return static_cast<size_t>(lightId); }

	// Nom affiché dans ImGui
	constexpr const char* ToString(LightId lightId)
	{
		constexpr const char* names[] = { "Sun", "Moon", "Spot1", "Spot2", "Spot3", "Headlight L", "Headlight R", "Proj L", "Proj R" };
		static_assert(std::size(names) == lightCount, "Un nom par LightId");
		return names[ToIndex(lightId)];
	}

	constexpr bool IsHeadlight(LightId lightId) { return lightId == LightId::HeadlightL || lightId == LightId::HeadlightR; }
} // namespace RocketRace
