#pragma once

#include "Audio/AudioImplementation.h"

#include <fmod_studio.hpp>

#include <iostream>
#include <math.h>
#include <memory>
#include <string>

namespace PM3D
{
    class AudioManager {
    private:

    	bool isMuted            = false;
        bool isRadioOn          = false;
        bool needUpdate         = true;
        bool isGameScreen       = false; // Besoin de ça car MoteurWindows.h dans le AudioManager.cpp -> conflit ambigu "byte" 
        int  currentRadio       = 1;
        float  currentVolume    = 3.0f;

    	AudioManager() = default;
    	~AudioManager() = default;

    	AudioManager(const AudioManager&) = delete;
    	AudioManager& operator=(const AudioManager&) = delete;

    public:
    	static AudioManager& GetInstance() noexcept {
    		static AudioManager instance;
    		return instance;
    	}

    	bool GetMute() const noexcept { return isMuted; }
        float  GetCurrentVolume() const noexcept { return currentVolume; }
        void SetMute(bool mute) { isMuted = mute; if (!isMuted) { SetVolumeAllEvents(currentVolume); } }
        void SetIsGameScreen(bool _bool) noexcept { isGameScreen = _bool; }
        void TurnOffRadio() noexcept { isRadioOn = false; }

        std::unique_ptr<Implementation> sgpImplementation;

        void Init();
        void LoadBanks();
        void LoadBank(const std::string& strBankName, FMOD_STUDIO_LOAD_BANK_FLAGS flags);
        void LoadEvents();    void LoadEvent(const std::string& strEventName);
        void LoadSound(const std::string& strSoundName, bool b3d = true, bool bLooping = false, bool bStream = false);
        void UnLoadSound(const std::string& strSoundName);

        void SetChannel3dPosition(int nChannelId, const Vector3& vPosition);
        void SetChannelVolume(int nChannelId, float fVolumedB);
        void SetVolumeEvent(const std::string& strEventName, float fVolumedB);
        void SetVolumeAllEvents(float fVolumedB);
        void SetEventParameter(const std::string& strEventName, const std::string& strParameterName, float fValue);

        FMOD_STUDIO_PLAYBACK_STATE GetEventPlaybackState(const std::string& strEventName) const;
        void GetEventParameter(const std::string& strEventName, const std::string& strEventParameter, float* parameter);

        void PlayEvent(const std::string& strEventName);
        void PlayLoadedEvent(const std::string& strEventName);
        int  PlaySound(const std::string& strSoundName, const Vector3& vPos = Vector3{ 0, 0, 0 }, float fVolumedB = 0.0f);

        void StopAllEvents();
        void StopEvent(const std::string& strEventName, bool bImmediate = false);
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

        FMOD_VECTOR VectorToFmod(const Vector3& vPosition) noexcept;
        float dbToVolume(float db) noexcept;
        float VolumeTodB(float volume) noexcept;
        bool  IsEventPlaying(const std::string& strEventName) const;
        int   ErrorCheck(FMOD_RESULT result, const std::string& strEventName = "");

        float PercentagetodB(float percentage) noexcept;
        void  RaiseVolume();
        void  DecreaseVolume();

        void Cleanup() noexcept;
    };
} // namespace PM3D
