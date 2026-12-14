#pragma once

#include <cstddef>
#include <cstdint>

namespace RocketRace
{
	// Niveau de boost : fixe la vitesse max donnée au véhicule et l'intensité du flou radial
	enum class BoostTier : uint8_t { Boost, SuperBoost, SuperSuperBoost, Count };	// Count reste en dernier : c'est le nombre de niveaux

	constexpr size_t ToIndex(BoostTier tier) { return static_cast<size_t>(tier); }

	constexpr size_t BOOST_TIER_COUNT = ToIndex(BoostTier::Count);
} // namespace RocketRace
