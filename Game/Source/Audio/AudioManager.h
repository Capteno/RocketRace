#pragma once

#include "Utils/Singleton.h"

#include <fmod_studio.hpp>

#include <map>
#include <string>

namespace RocketRace
{
	struct Vector3 {
		float x;
		float y;
		float z;
	};

	class AudioManager : public Singleton<AudioManager> {
	private:
		// États
		bool isMuted = false;
		bool isRadioOn = false;
		bool isGameScreen = false; // Indiqué par l'appelant : inclure WindowsEngine.h ici crée un conflit ambigu sur "byte"
		size_t currentRadio = 0; // Index dans RADIO_EVENTS (AudioManager.cpp)
		float currentVolume = 3.0f;
		int nextChannelId = 0;

		// Systèmes FMOD
		FMOD::Studio::System* studioSystem = nullptr;
		FMOD::System* system = nullptr;

		// Ressources chargées
		std::map<std::string, FMOD::Studio::Bank*> banks;
		std::map<std::string, FMOD::Studio::EventInstance*> events;
		std::map<std::string, FMOD::Sound*> sounds;
		std::map<int, FMOD::Channel*> channels;

		void LoadBanks();
		void LoadBank(const std::string& bankName, FMOD_STUDIO_LOAD_BANK_FLAGS flags);
		void LoadEvents();
		void LoadEvent(const std::string& eventName);

		void UpdateFmod();
		void UpdateEngineSound();
		void UpdateThunderSound(float percent);
		void UpdateAmbientSound(float percent);
		void UpdateHeartSound(float percent);
		void UpdateRadio();
		void UpdateDB();

		FMOD_VECTOR VectorToFmod(const Vector3& sourcePosition) noexcept;
		float DbToVolume(float db) noexcept;
		float VolumeToDb(float volume) noexcept;
		int ErrorCheck(FMOD_RESULT result, const std::string& eventName = "");

	public:
		// ===== Cycle de vie =====
		void Init();
		~AudioManager();
		void Update();

		// ===== Accesseurs =====
		bool IsMuted() const noexcept { return isMuted; }
		float GetCurrentVolume() const noexcept { return currentVolume; }
		void SetGameScreen(bool value) noexcept { isGameScreen = value; }
		void TurnOffRadio() noexcept { isRadioOn = false; }

		void SetMuted(bool value) {
			isMuted = value;
			if (!isMuted) {
				SetVolumeAllEvents(PercentageToDb(currentVolume));
			}
		}

		// ===== Sons =====
		void LoadSound(const std::string& soundName, bool is3d = true, bool isLooping = false, bool isStream = false);
		void UnloadSound(const std::string& soundName);

		// ===== Réglages =====
		void SetChannel3dPosition(int channelId, const Vector3& sourcePosition);
		void SetChannelVolume(int channelId, float volumeDb);
		void SetVolumeEvent(const std::string& eventName, float volumeDb);
		void SetVolumeAllEvents(float volumeDb);
		void SetEventParameter(const std::string& eventName, const std::string& parameterName, float value);

		FMOD_STUDIO_PLAYBACK_STATE GetEventPlaybackState(const std::string& eventName) const;
		void GetEventParameter(const std::string& eventName, const std::string& eventParameter, float* parameter);
		bool IsEventPlaying(const std::string& eventName) const;

		// ===== Lecture =====
		void PlayEvent(const std::string& eventName);
		void PlayLoadedEvent(const std::string& eventName);
		int PlaySound(const std::string& soundName, const Vector3& sourcePosition = Vector3{ 0, 0, 0 }, float volumeDb = 0.0f);

		// ===== Arrêt =====
		void StopAllEvents();
		void StopEvent(const std::string& eventName, bool isImmediate = false);
		void StopAllChannels();

		// ===== Événements du jeu =====
		void OnTitleScreen();
		void OnPlay(bool isRetry);
		void OnMute();
		void OnEntryBiomeWarm();
		void OnEntryBiomeCold();
		void OnVehicleEntryTunnel();
		void OnVehicleExitTunnel();

		// ===== Volume =====
		float PercentageToDb(float percentage) noexcept;
		void RaiseVolume();
		void DecreaseVolume();
	};
} // namespace RocketRace
