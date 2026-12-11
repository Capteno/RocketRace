#pragma once

#include "Utils/Singleton.h"

#include <fmod_studio.hpp>

#include <iostream>
#include <map>
#include <math.h>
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
		bool isMuted            = false;
		bool isRadioOn          = false;
		bool isUpdateNeeded         = true;
		bool isGameScreen       = false; // Besoin de ça car WindowsEngine.h dans le AudioManager.cpp -> conflit ambigu "byte" 
		size_t currentRadio     = 0;	// index dans RADIO_EVENTS (AudioManager.cpp)
		float  currentVolume    = 3.0f;

		FMOD::Studio::System* studioSystem = nullptr;
		FMOD::System* system = nullptr;
		int nextChannelId = 0;

		std::map<std::string, FMOD::Studio::Bank*> banks;
		std::map<std::string, FMOD::Studio::EventInstance*> events;
		std::map<std::string, FMOD::Sound*> sounds;
		std::map<int, FMOD::Channel*> channels;

		void UpdateFmod();

	public:
		~AudioManager();

		bool IsMuted() const noexcept { return isMuted; }
		float  GetCurrentVolume() const noexcept { return currentVolume; }
		void SetMuted(bool value) { isMuted = value; if (!isMuted) { SetVolumeAllEvents(currentVolume); } }
		void SetGameScreen(bool value) noexcept { isGameScreen = value; }
		void TurnOffRadio() noexcept { isRadioOn = false; }

		void Init();
		void LoadBanks();
		void LoadBank(const std::string& bankName, FMOD_STUDIO_LOAD_BANK_FLAGS flags);
		void LoadEvents();    void LoadEvent(const std::string& eventName);
		void LoadSound(const std::string& soundName, bool is3d = true, bool isLooping = false, bool isStream = false);
		void UnloadSound(const std::string& soundName);

		void SetChannel3dPosition(int channelId, const Vector3& sourcePosition);
		void SetChannelVolume(int channelId, float volumeDb);
		void SetVolumeEvent(const std::string& eventName, float volumeDb);
		void SetVolumeAllEvents(float volumeDb);
		void SetEventParameter(const std::string& eventName, const std::string& parameterName, float value);

		FMOD_STUDIO_PLAYBACK_STATE GetEventPlaybackState(const std::string& eventName) const;
		void GetEventParameter(const std::string& eventName, const std::string& eventParameter, float* parameter);

		void PlayEvent(const std::string& eventName);
		void PlayLoadedEvent(const std::string& eventName);
		int  PlaySound(const std::string& soundName, const Vector3& sourcePosition = Vector3{ 0, 0, 0 }, float volumeDb = 0.0f);

		void StopAllEvents();
		void StopEvent(const std::string& eventName, bool isImmediate = false);
		void StopAllChannels();

		void Update();
		void UpdateEngineSound();
		void UpdateThunderSound(float percent);
		void UpdateAmbientSound(float percent);
		void UpdateHeartSound(float percent);
		void UpdateRadio();
		void UpdateDB();

		void OnTitleScreen();
		void OnPlay(bool isRetry);
		void OnMute();
		void OnEntryBiomeWarm();
		void OnEntryBiomeCold();
		void OnVehicleEntryTunnel();
		void OnVehicleExitTunnel();

		FMOD_VECTOR VectorToFmod(const Vector3& sourcePosition) noexcept;
		float DbToVolume(float db) noexcept;
		float VolumeToDb(float volume) noexcept;
		bool  IsEventPlaying(const std::string& eventName) const;
		int   ErrorCheck(FMOD_RESULT result, const std::string& eventName = "");

		float PercentageToDb(float percentage) noexcept;
		void  RaiseVolume();
		void  DecreaseVolume();
	};
} // namespace RocketRace
