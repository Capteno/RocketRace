#pragma once

#include <cstddef>
#include <cstdint>

namespace RocketRace
{
	// Niveau de boost : fixe la vitesse max donnée au véhicule et l'intensité du flou radial
	enum class BoostTier : uint8_t { Boost, SuperBoost, SuperSuperBoost };

	constexpr size_t BOOST_TIER_COUNT = 3;

	constexpr size_t ToIndex(BoostTier tier) { return static_cast<size_t>(tier); }
} // namespace RocketRace
