#pragma once

#include <random>

namespace RocketRace::Random
{
	// Générateur commun à tout le jeu, avec une graine différente à chaque lancement.
	// thread_local : un générateur par thread, car mt19937 n'est pas protégé contre les accès concurrents
	// (les callbacks PhysX peuvent être appelés depuis ses threads de simulation).
	inline std::mt19937& Engine()
	{
		thread_local std::mt19937 engine{ std::random_device{}() };
		return engine;
	}

	// Entier dans [min, max], bornes comprises
	inline int Int(int min, int max) { return std::uniform_int_distribution<int>(min, max)(Engine()); }

	// Réel dans [min, max[
	inline float Float(float min, float max) { return std::uniform_real_distribution<float>(min, max)(Engine()); }
} // namespace RocketRace::Random
