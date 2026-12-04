#include "stdafx.h"
#include "Audio/AudioManager.h"

#include "Audio/AudioImplementation.h"
#include "GameObject/Vehicle/VehicleManager.h"
#include "Input/InputManager.h"
#include "Space/SpaceManager.h"

#include <fmod_studio.hpp>

#include <cmath>
#include <iostream>
#include <memory>

namespace PM3D
{
    // ==================================================================================================================================================== //
    // ================================================================== INITIALISATION ================================================================== //
    // ==================================================================================================================================================== //

    void AudioManager::Init() {
        sgpImplementation = std::make_unique<Implementation>();

        LoadBanks();
        LoadEvents();
    	OnTitleScreen();
        SetVolumeAllEvents(PercentagetodB(currentVolume));
    }

    // ==================================================================================================================================================== //
    // ==================================================================== CHARGEMENT ==================================================================== //
    // ==================================================================================================================================================== //

    void AudioManager::LoadBanks() {
        LoadBank("Sons\\Bank\\Desktop\\Vehicles.bank",          FMOD_STUDIO_LOAD_BANK_NORMAL);
        LoadBank("Sons\\Bank\\Desktop\\FrequenceSounds.bank",   FMOD_STUDIO_LOAD_BANK_NORMAL);
        LoadBank("Sons\\Bank\\Desktop\\OST.bank",               FMOD_STUDIO_LOAD_BANK_NORMAL);
        LoadBank("Sons\\Bank\\Desktop\\ContactSounds.bank",     FMOD_STUDIO_LOAD_BANK_NORMAL);
        LoadBank("Sons\\Bank\\Desktop\\DistanceSounds.bank",    FMOD_STUDIO_LOAD_BANK_NORMAL);
        LoadBank("Sons\\Bank\\Desktop\\Radio.bank",             FMOD_STUDIO_LOAD_BANK_NORMAL);
        LoadBank("Sons\\Bank\\Desktop\\Menu.bank",              FMOD_STUDIO_LOAD_BANK_NORMAL);
        LoadBank("Sons\\Bank\\Desktop\\Event.bank",             FMOD_STUDIO_LOAD_BANK_NORMAL);

        LoadBank("Sons\\Bank\\Desktop\\Master.bank",            FMOD_STUDIO_LOAD_BANK_NORMAL);
        LoadBank("Sons\\Bank\\Desktop\\Master.strings.bank",    FMOD_STUDIO_LOAD_BANK_NORMAL);
    }

    void AudioManager::LoadBank(const std::string& strBankName, FMOD_STUDIO_LOAD_BANK_FLAGS flags) {
        auto tFoundIt = sgpImplementation->mBanks.find(strBankName);
        if (tFoundIt != sgpImplementation->mBanks.end())
            return;
        FMOD::Studio::Bank* pBank;
        AudioManager::ErrorCheck(sgpImplementation->mpStudioSystem->loadBankFile(strBankName.c_str(), flags, &pBank));
        if (pBank) {
            sgpImplementation->mBanks[strBankName] = pBank;
        }
    }

    void AudioManager::LoadEvents() {
        LoadEvent("event:/Vehicles/Car Engine");

        LoadEvent("event:/OST/OST Biome Chaud");
        LoadEvent("event:/OST/OST Biome Froid");
        LoadEvent("event:/OST/Defeat");
        LoadEvent("event:/OST/NewRecord");

        LoadEvent("event:/FrequenceSounds/Birds");
        LoadEvent("event:/FrequenceSounds/OhOhOh");

        LoadEvent("event:/Radio/Changement");
        LoadEvent("event:/Radio/Radio1");
        LoadEvent("event:/Radio/Radio2");
        LoadEvent("event:/Radio/Radio3");

        LoadEvent("event:/ContactSounds/Statics/Hay");
        LoadEvent("event:/ContactSounds/Statics/HardObject");

        LoadEvent("event:/ContactSounds/Animaux/Cow");
        LoadEvent("event:/ContactSounds/Animaux/Penguin");
        LoadEvent("event:/ContactSounds/Animaux/Bear");

        LoadEvent("event:/ContactSounds/GOAL");
        LoadEvent("event:/ContactSounds/Boost");
        LoadEvent("event:/ContactSounds/Malus");

        LoadEvent("event:/ContactSounds/Spotlight/Spotlight");
        LoadEvent("event:/ContactSounds/Spotlight/Spotlight Bad");
        LoadEvent("event:/ContactSounds/Spotlight/Spotlight Good");

        LoadEvent("event:/DistanceSounds/Storm");
        LoadEvent("event:/DistanceSounds/Heart");
        LoadEvent("event:/DistanceSounds/Thunder");

        LoadEvent("event:/Event/EruptionVolcan");
        LoadEvent("event:/Event/321");
        LoadEvent("event:/Event/Klaxon");
        LoadEvent("event:/Event/Go");
        LoadEvent("event:/Event/DecaleGo");

        LoadEvent("event:/Menu/Volume");
        LoadEvent("event:/Menu/Hover");
    }

    void AudioManager::LoadEvent(const std::string& strEventName) {
        auto tFoundit = sgpImplementation->mEvents.find(strEventName);
        if (tFoundit != sgpImplementation->mEvents.end())
            return;
        FMOD::Studio::EventDescription* pEventDescription = NULL;
        FMOD_RESULT result = sgpImplementation->mpStudioSystem->getEvent(strEventName.c_str(), &pEventDescription);
        AudioManager::ErrorCheck(result, strEventName);
        if (pEventDescription) {
            FMOD::Studio::EventInstance* pEventInstance = NULL;
            AudioManager::ErrorCheck(pEventDescription->createInstance(&pEventInstance), strEventName);
            if (pEventInstance) {
                sgpImplementation->mEvents[strEventName] = pEventInstance;
            }
        }
    }

    void AudioManager::LoadSound(const std::string& strSoundName, bool b3d, bool bLooping, bool bStream) {
        auto tFoundIt = sgpImplementation->mSounds.find(strSoundName);
        if (tFoundIt != sgpImplementation->mSounds.end())
            return;

        FMOD_MODE eMode = FMOD_DEFAULT;
        eMode |= b3d ? FMOD_3D : FMOD_2D;
        eMode |= bLooping ? FMOD_LOOP_NORMAL : FMOD_LOOP_OFF;
        eMode |= bStream ? FMOD_CREATESTREAM : FMOD_CREATECOMPRESSEDSAMPLE;

        FMOD::Sound* pSound = nullptr;
        AudioManager::ErrorCheck(sgpImplementation->mpSystem->createSound(strSoundName.c_str(), eMode, nullptr, &pSound), strSoundName);
        if (pSound) {
            sgpImplementation->mSounds[strSoundName] = pSound;
        }

    }

    void AudioManager::UnLoadSound(const std::string& strSoundName) {
        auto tFoundIt = sgpImplementation->mSounds.find(strSoundName);
        if (tFoundIt == sgpImplementation->mSounds.end())
            return;

        AudioManager::ErrorCheck(tFoundIt->second->release(), strSoundName);
        sgpImplementation->mSounds.erase(tFoundIt);
    }

    // ==================================================================================================================================================== //
    // ====================================================================== SETTERS ===================================================================== //
    // ==================================================================================================================================================== //

    void AudioManager::SetChannel3dPosition(int nChannelId, const Vector3& vPosition) {
        auto tFoundIt = sgpImplementation->mChannels.find(nChannelId);
        if (tFoundIt == sgpImplementation->mChannels.end())
            return;

        FMOD_VECTOR position = VectorToFmod(vPosition);
        AudioManager::ErrorCheck(tFoundIt->second->set3DAttributes(&position, NULL));
    }

    void AudioManager::SetChannelVolume(int nChannelId, float fVolumedB) {
        auto tFoundIt = sgpImplementation->mChannels.find(nChannelId);
        if (tFoundIt == sgpImplementation->mChannels.end())
            return;

        AudioManager::ErrorCheck(tFoundIt->second->setVolume(dbToVolume(fVolumedB)));
    }

    void AudioManager::SetVolumeEvent(const std::string& strEventName, float fVolumedB) {
        auto tFoundit = sgpImplementation->mEvents.find(strEventName);
        if (tFoundit == sgpImplementation->mEvents.end()) { return; }

        AudioManager::ErrorCheck(tFoundit->second->setVolume(dbToVolume(fVolumedB)));
    }

    void AudioManager::SetVolumeAllEvents(float fVolumedB) {
        for (auto& it : sgpImplementation->mEvents)
        {
            float v;
            it.second->getVolume(&v);
            if (VolumeTodB(v) > -80)
                AudioManager::ErrorCheck(it.second->setVolume(dbToVolume(fVolumedB)));
        }
    }

    void AudioManager::SetEventParameter(const std::string& strEventName, const std::string& strParameterName, float fValue) {
        auto tFoundIt = sgpImplementation->mEvents.find(strEventName);
        if (tFoundIt == sgpImplementation->mEvents.end()) {
            return;
        }

        if (AudioManager::ErrorCheck(tFoundIt->second->setParameterByName(strParameterName.c_str(), fValue)) != FMOD_OK) {
            return;
        }
    }

    // ==================================================================================================================================================== //
    // ====================================================================== GETTERS ===================================================================== //
    // ==================================================================================================================================================== //

    FMOD_STUDIO_PLAYBACK_STATE AudioManager::GetEventPlaybackState(const std::string& strEventName) const {
        auto tFoundIt = sgpImplementation->mEvents.find(strEventName);
        if (tFoundIt == sgpImplementation->mEvents.end())
            return FMOD_STUDIO_PLAYBACK_STATE::FMOD_STUDIO_PLAYBACK_STOPPED;

        FMOD_STUDIO_PLAYBACK_STATE state = FMOD_STUDIO_PLAYBACK_STOPPED;
        tFoundIt->second->getPlaybackState(&state);

        return state;
    }

    void AudioManager::GetEventParameter(const std::string& strEventName, const std::string& strParameterName, float* parameter) {
        auto tFoundIt = sgpImplementation->mEvents.find(strEventName);
        if (tFoundIt == sgpImplementation->mEvents.end()) {
            return;
        }

        if (AudioManager::ErrorCheck(tFoundIt->second->getParameterByName(strParameterName.c_str(), parameter)) != FMOD_OK) {
            return;
        }
    }

    // ==================================================================================================================================================== //
    // ======================================================================== PLAY ====================================================================== //
    // ==================================================================================================================================================== //

    void AudioManager::PlayEvent(const std::string& strEventName) {
        auto tFoundit = sgpImplementation->mEvents.find(strEventName);
        if (tFoundit == sgpImplementation->mEvents.end()) {
            LoadEvent(strEventName);
            tFoundit = sgpImplementation->mEvents.find(strEventName);
            if (tFoundit == sgpImplementation->mEvents.end())
                return;
        }
        tFoundit->second->start();
    }

    void AudioManager::PlayLoadedEvent(const std::string& strEventName) {
        auto tFoundit = sgpImplementation->mEvents.find(strEventName);
        if (tFoundit == sgpImplementation->mEvents.end()) { return; }
        tFoundit->second->start();
    }

    int AudioManager::PlaySound(const std::string& strSoundName, const Vector3& vPosition, float fVolumedB) {
        int nChannelId = sgpImplementation->mnNextChannelId++;
        auto tFoundIt = sgpImplementation->mSounds.find(strSoundName);
        if (tFoundIt == sgpImplementation->mSounds.end())
        {
            LoadSound(strSoundName);
            tFoundIt = sgpImplementation->mSounds.find(strSoundName);
            if (tFoundIt == sgpImplementation->mSounds.end())
            {
                return nChannelId;
            }
        }
        FMOD::Channel* pChannel = nullptr;
        AudioManager::ErrorCheck(sgpImplementation->mpSystem->playSound(tFoundIt->second, nullptr, true, &pChannel), strSoundName);
        if (pChannel)
        {
            FMOD_MODE currMode;
            tFoundIt->second->getMode(&currMode);
            if (currMode & FMOD_3D) {
                FMOD_VECTOR position = VectorToFmod(vPosition);
                AudioManager::ErrorCheck(pChannel->set3DAttributes(&position, nullptr), strSoundName);
            }
            AudioManager::ErrorCheck(pChannel->setVolume(dbToVolume(fVolumedB)), strSoundName);
            AudioManager::ErrorCheck(pChannel->setPaused(false), strSoundName);
            sgpImplementation->mChannels[nChannelId] = pChannel;
        }
        return nChannelId;
    }

    // ==================================================================================================================================================== //
    // ======================================================================== STOP ====================================================================== //
    // ==================================================================================================================================================== //

    void AudioManager::StopAllEvents() {
        for (auto& it : sgpImplementation->mEvents) {
            ErrorCheck(it.second->stop(FMOD_STUDIO_STOP_ALLOWFADEOUT));
            it.second->setVolume(-80.0f);
        }
    }

    void AudioManager::StopEvent(const std::string& strEventName, bool bImmediate) {
        auto tFoundIt = sgpImplementation->mEvents.find(strEventName);
        if (tFoundIt == sgpImplementation->mEvents.end())
            return;

        FMOD_STUDIO_STOP_MODE eMode;
        eMode = bImmediate ? FMOD_STUDIO_STOP_IMMEDIATE : FMOD_STUDIO_STOP_ALLOWFADEOUT;
        ErrorCheck(tFoundIt->second->stop(eMode), strEventName);
    }

    void AudioManager::StopAllChannels() {
        for (auto& it : sgpImplementation->mChannels) {
            it.second->stop();
        }
    }

    // ==================================================================================================================================================== //
    // ====================================================================== RUNNING ===================================================================== //
    // ==================================================================================================================================================== //

    void AudioManager::Update() {
        if (!isMuted) {
            float percent = 1 - SpaceManager::GetInstance().GetPercent();

            UpdateEngineSound();

            UpdateThunderSound(percent);
            UpdateAmbientSound(percent);
            UpdateHeartSound(percent);

            UpdateRadio();

            UpdateDB();

            sgpImplementation->Update();
        }
    }

    void AudioManager::UpdateEngineSound() {
        const float rpmBrute = VehicleManager::GetInstance().GetVehicle()->GetVehiclePX()->mEngineDriveState.engineState.rotationSpeed;

        float rpm;

        if (rpmBrute < 300) {
            rpm = 1000.0f;
        }
        else if (rpmBrute > 420) {
            rpm = 5000.0f;
        }
        else {
            rpm = (rpmBrute - 300.0f) / (420.0f - 300.0f) * 5000;
        }

        SetEventParameter("event:/Vehicles/Car Engine", "RPM", rpm);
    }

    void AudioManager::UpdateThunderSound(float percent) {
        if (percent > 0.5 || !isGameScreen) {
            SetVolumeEvent("event:/DistanceSounds/Thunder", -80.0f);
        }
        else {
            const float dB = PercentagetodB(currentVolume);
            SetVolumeEvent("event:/DistanceSounds/Thunder", dB);
        }
    }

    void AudioManager::UpdateAmbientSound(float percent) {
        if (percent > 0.2 || !isGameScreen) {
            SetVolumeEvent("event:/DistanceSounds/Storm", -80.0f);

            SetVolumeEvent("event:/FrequenceSounds/Birds", PercentagetodB(currentVolume));
            SetVolumeEvent("event:/FrequenceSounds/OhOhOh", PercentagetodB(currentVolume));

            if (!isRadioOn) {
                SetVolumeEvent("event:/OST/OST Biome Chaud", PercentagetodB(currentVolume));
                SetVolumeEvent("event:/OST/OST Biome Froid", PercentagetodB(currentVolume));
            } 
        }
        else {
            const float dB = PercentagetodB(currentVolume * (1.0f - percent / 0.2f));

            SetVolumeEvent("event:/DistanceSounds/Storm", dB);

            SetVolumeEvent("event:/FrequenceSounds/Birds", -80.0f);
            SetVolumeEvent("event:/FrequenceSounds/OhOhOh", -80.0f);

            if (!isRadioOn) {
                const float dbOST = PercentagetodB(currentVolume*percent);
                SetVolumeEvent("event:/OST/OST Biome Chaud", dbOST);
                SetVolumeEvent("event:/OST/OST Biome Froid", dbOST);
            }
        }

        if (isRadioOn) {
            SetVolumeEvent("event:/OST/OST Biome Chaud", -80.0f);
            SetVolumeEvent("event:/OST/OST Biome Froid", -80.0f);
        }
    }

    void AudioManager::UpdateHeartSound(float percent) {
        if (percent > 0.05 || !isGameScreen) {
            SetVolumeEvent("event:/DistanceSounds/Heart", -80.0f);
        }
        else {
            SetVolumeEvent("event:/DistanceSounds/Heart", PercentagetodB(currentVolume));
        }
    }

    void AudioManager::UpdateRadio() {
        if (InputManager::GetInstance().ToucheRelachee(DIK_R)) {
            if (!isRadioOn) {
                PlayLoadedEvent("event:/Radio/Changement");

                if (currentRadio == 1) { PlayLoadedEvent("event:/Radio/Radio1");        SetVolumeEvent("event:/Radio/Radio1", PercentagetodB(currentVolume)); }
                else if (currentRadio == 2) { PlayLoadedEvent("event:/Radio/Radio2");   SetVolumeEvent("event:/Radio/Radio2", PercentagetodB(currentVolume)); }
                else if (currentRadio == 3) { PlayLoadedEvent("event:/Radio/Radio3");   SetVolumeEvent("event:/Radio/Radio3", PercentagetodB(currentVolume)); }

                SetVolumeEvent("event:/OST/OST Biome Chaud", -80.0f);
                SetVolumeEvent("event:/OST/OST Biome Froid", -80.0f);
            }
            else {
                if (currentRadio == 1)      { StopEvent("event:/Radio/Radio1"); }
                else if (currentRadio == 2) { StopEvent("event:/Radio/Radio2"); }
                else if (currentRadio == 3) { StopEvent("event:/Radio/Radio3"); }

                PlayLoadedEvent("event:/Radio/Changement");

                SetVolumeEvent("event:/OST/OST Biome Chaud", PercentagetodB(currentVolume));
                SetVolumeEvent("event:/OST/OST Biome Froid", PercentagetodB(currentVolume));
            }
            isRadioOn = !isRadioOn;
        }

        if (InputManager::GetInstance().ToucheRelachee(DIK_E) && isRadioOn) {
            switch (currentRadio) {

                case 1:
                    StopEvent("event:/Radio/Radio1");

                    PlayLoadedEvent("event:/Radio/Changement");
                    PlayLoadedEvent("event:/Radio/Radio2");

                    SetVolumeEvent("event:/Radio/Changement", PercentagetodB(currentVolume));
                    SetVolumeEvent("event:/Radio/Radio2", PercentagetodB(currentVolume));

                    currentRadio = 2;
                    break;

                case 2:
                    StopEvent("event:/Radio/Radio2");

                    PlayLoadedEvent("event:/Radio/Changement");
                    PlayLoadedEvent("event:/Radio/Radio3");

                    SetVolumeEvent("event:/Radio/Changement", PercentagetodB(currentVolume));
                    SetVolumeEvent("event:/Radio/Radio3", PercentagetodB(currentVolume));

                    currentRadio = 3;
                    break;

                case 3:
                    StopEvent("event:/Radio/Radio3");

                    PlayLoadedEvent("event:/Radio/Changement");
                    PlayLoadedEvent("event:/Radio/Radio1");

                    SetVolumeEvent("event:/Radio/Changement", PercentagetodB(currentVolume));
                    SetVolumeEvent("event:/Radio/Radio1", PercentagetodB(currentVolume));

                    currentRadio = 1;
                    break;

                default:
                    break;
            }
        }
    }

    void AudioManager::UpdateDB() {
        SetVolumeEvent("event:/Vehicles/Car Engine", PercentagetodB(currentVolume));

        SetVolumeEvent("event:/ContactSounds/Statics/Hay",          PercentagetodB(currentVolume));
        SetVolumeEvent("event:/ContactSounds/Statics/HardObject",   PercentagetodB(currentVolume));

        SetVolumeEvent("event:/ContactSounds/Animaux/Cow",      PercentagetodB(currentVolume));
        SetVolumeEvent("event:/ContactSounds/Animaux/Penguin",  PercentagetodB(currentVolume));
        SetVolumeEvent("event:/ContactSounds/Animaux/Bear",     PercentagetodB(currentVolume));

        SetVolumeEvent("event:/ContactSounds/GOAL",  PercentagetodB(currentVolume));
        SetVolumeEvent("event:/ContactSounds/Boost", PercentagetodB(currentVolume));
        SetVolumeEvent("event:/ContactSounds/Malus", PercentagetodB(currentVolume));

        SetVolumeEvent("event:/ContactSounds/Spotlight/Spotlight",      PercentagetodB(currentVolume));
        SetVolumeEvent("event:/ContactSounds/Spotlight/Spotlight Bad",  PercentagetodB(currentVolume));
        SetVolumeEvent("event:/ContactSounds/Spotlight/Spotlight good", PercentagetodB(currentVolume));

        SetVolumeEvent("event:/OST/Defeat",     PercentagetodB(currentVolume));
        SetVolumeEvent("event:/OST/NewRecord",  PercentagetodB(currentVolume));

        if (currentRadio == 1) {      SetVolumeEvent("event:/Radio/Radio1", PercentagetodB(currentVolume)); }
        else if (currentRadio == 2) { SetVolumeEvent("event:/Radio/Radio2", PercentagetodB(currentVolume)); }
        else if (currentRadio == 3) { SetVolumeEvent("event:/Radio/Radio3", PercentagetodB(currentVolume)); }

        SetVolumeEvent("event:/Event/EruptionVolcan",   PercentagetodB(currentVolume));
        SetVolumeEvent("event:/Event/321",              PercentagetodB(currentVolume));
        SetVolumeEvent("event:/Event/Klaxon",           PercentagetodB(currentVolume));
        SetVolumeEvent("event:/Event/Go",               PercentagetodB(currentVolume));
        SetVolumeEvent("event:/Event/DecaleGo",         PercentagetodB(currentVolume));

        SetVolumeEvent("event:/Menu/Volume",   PercentagetodB(currentVolume));
        SetVolumeEvent("event:/Menu/Hover",    PercentagetodB(currentVolume));
    }

    // ==================================================================================================================================================== //
    // ===================================================================== ON ACTION ==================================================================== //
    // ==================================================================================================================================================== //

    void AudioManager::OnTitleScreen() {
        PlaySound("Sons\\MP3\\TitleScreen_OST.mp3", { 0, 0, 0 }, -18.0f);
    }

    void AudioManager::OnPlay(bool isRetry) {
        StopAllChannels();
        StopAllEvents();

        OnEntryBiomeWarm();

        PlayLoadedEvent("event:/Vehicles/Car Engine");

        PlayLoadedEvent("event:/DistanceSounds/Storm");
        PlayLoadedEvent("event:/DistanceSounds/Heart");
        PlayLoadedEvent("event:/DistanceSounds/Thunder");

        if (!isRetry) { PlayLoadedEvent("event:/Event/Go"); }
    }

    void AudioManager::OnMute() {
    	isMuted = !isMuted;
    	if (isMuted) {
            AudioManager::GetInstance().SetVolumeAllEvents(-80.0f);
    	}
    	else {
    		AudioManager::GetInstance().SetVolumeAllEvents(PercentagetodB(currentVolume));
    	}
        sgpImplementation->Update();
    }

    void AudioManager::OnEntryBiomeWarm() {
        StopEvent("event:/OST/OST Biome Froid", false);
        StopEvent("event:/FrequenceSounds/OhOhOh", false);
        PlayLoadedEvent("event:/OST/OST Biome Chaud");
        PlayLoadedEvent("event:/FrequenceSounds/Birds");
    }

    void AudioManager::OnEntryBiomeCold() {
        StopEvent("event:/OST/OST Biome Chaud", false);
        StopEvent("event:/FrequenceSounds/Birds", false);
        PlayLoadedEvent("event:/OST/OST Biome Froid");
        PlayLoadedEvent("event:/FrequenceSounds/OhOhOh");
    }

    void AudioManager::OnVehicleEntryTunnel() {
        if (1 - SpaceManager::GetInstance().GetPercent() > 0.2) {
            PlayLoadedEvent("event:/ContactSounds/Spotlight/Spotlight Good");
        }
        else {
            PlayLoadedEvent("event:/ContactSounds/Spotlight/Spotlight Bad");
        }
    }

    void AudioManager::OnVehicleExitTunnel() {
        StopEvent("event:/ContactSounds/Spotlight/Spotlight Good", false);
        StopEvent("event:/ContactSounds/Spotlight/Spotlight Bad", false);

        PlayLoadedEvent("event:/ContactSounds/Spotlight/Spotlight");
    }

    // ==================================================================================================================================================== //
    // ======================================================================= UTILS ====================================================================== //
    // ==================================================================================================================================================== //

    FMOD_VECTOR AudioManager::VectorToFmod(const Vector3& vPosition) noexcept {
        FMOD_VECTOR fVec;
        fVec.x = vPosition.x;
        fVec.y = vPosition.y;
        fVec.z = vPosition.z;
        return fVec;
    }

    float AudioManager::dbToVolume(float dB) noexcept {
        return powf(10.0f, 0.05f * dB);
    }

    float AudioManager::VolumeTodB(float volume) noexcept {
            return 20.0f * log10f(volume);
    }

    bool AudioManager::IsEventPlaying(const std::string& strEventName) const {
        auto tFoundIt = sgpImplementation->mEvents.find(strEventName);
        if (tFoundIt == sgpImplementation->mEvents.end())
            return false;

        FMOD_STUDIO_PLAYBACK_STATE state = FMOD_STUDIO_PLAYBACK_STOPPED;
        tFoundIt->second->getPlaybackState(&state);

        return state == FMOD_STUDIO_PLAYBACK_PLAYING;
    }

    int AudioManager::ErrorCheck(FMOD_RESULT result, const std::string& strEventName) {
        if (result != FMOD_OK) {
            std::cout << "FMOD ERROR " << result << "   " << strEventName << std::endl;
            return 1;
        }

        // cout << "FMOD all good" << endl;

        return 0;
    }

    float AudioManager::PercentagetodB(float percentage) noexcept {
        return -40 + log10f(percentage + 1) * 40 / log10f(7);
    }

    void AudioManager::RaiseVolume() {
        if (currentVolume >= 6) return;
        currentVolume++;
        Update();
    }
    void AudioManager::DecreaseVolume() {
        if (currentVolume <= 0) return;
        currentVolume--;
        Update();
    }

    // ==================================================================================================================================================== //
    // ====================================================================== CLEAN UP ==================================================================== //
    // ==================================================================================================================================================== //

    void AudioManager::Cleanup() noexcept {
        sgpImplementation.reset();
    }
} // namespace PM3D
