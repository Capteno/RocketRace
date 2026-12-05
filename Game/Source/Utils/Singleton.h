#pragma once

#include <cassert>

namespace RocketRace
{
	// Accès global à un objet unique dont la durée de vie est gérée par son propriétaire :
	// les managers sont des membres de WindowsEngine, lui-même variable locale de WinMain.
	// Tout est donc construit et détruit pendant main, dans l'ordre de déclaration des membres.
	template <class T> class Singleton
	{
	public:
		static T& GetInstance() noexcept
		{
			assert(instance && "Utilisé hors de la durée de vie de WindowsEngine");
			return *instance;
		}

		Singleton(const Singleton&) = delete;
		Singleton& operator=(const Singleton&) = delete;

	protected:
		Singleton() noexcept
		{
			assert(!instance && "Une seule instance");
			instance = static_cast<T*>(this);
		}
		~Singleton() { instance = nullptr; }

		static inline T* instance = nullptr;	// nullptr avant la construction et après la destruction
	};
} // namespace RocketRace
