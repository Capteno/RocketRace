#include "stdafx.h"
#include "AudioManager.h"
#include "VehicleManager.h"

void AudioManager::Init() {
    sgpImplementation = new Implementation;

    LoadBanks();
    LoadEvents();
    SetVolumeEvents();

	OnTitleScreen();
}

void AudioManager::LoadBanks() {
    LoadBank("Sons\\Bank\\Desktop\\Vehicles.bank",          FMOD_STUDIO_LOAD_BANK_NORMAL);
    LoadBank("Sons\\Bank\\Desktop\\FrequenceSounds.bank",   FMOD_STUDIO_LOAD_BANK_NORMAL);
    LoadBank("Sons\\Bank\\Desktop\\OST.bank",               FMOD_STUDIO_LOAD_BANK_NORMAL);
    LoadBank("Sons\\Bank\\Desktop\\Effects.bank",           FMOD_STUDIO_LOAD_BANK_NORMAL);

    LoadBank("Sons\\Bank\\Desktop\\Master.bank",            FMOD_STUDIO_LOAD_BANK_NORMAL);
    LoadBank("Sons\\Bank\\Desktop\\Master.strings.bank",    FMOD_STUDIO_LOAD_BANK_NORMAL);
}

void AudioManager::LoadEvents() {
    LoadEvent("event:/Vehicles/Car Engine");

    LoadEvent("event:/OST/OST Biome Chaud");
    LoadEvent("event:/OST/OST Biome Froid");

    LoadEvent("event:/FrequenceSounds/Birds");
    LoadEvent("event:/FrequenceSounds/OhOhOh");

    LoadEvent("event:/Effects/Cow");
    LoadEvent("event:/Effects/Penguin");
    LoadEvent("event:/Effects/GOAL");

}

void AudioManager::SetVolumeEvents() {
    SetVolumeEvent("event:/Vehicles/Car Engine", -10.0f);

    SetVolumeEvent("event:/OST/OST Biome Chaud", -20.0f);
    SetVolumeEvent("event:/OST/OST Biome Froid", -20.0f);

    SetVolumeEvent("event:/FrequenceSounds/Birds", -25.0f);
    SetVolumeEvent("event:/FrequenceSounds/OhOhOh", -25.0f);

    SetVolumeEvent("event:/Effects/Cow", -20.0f);
    SetVolumeEvent("event:/Effects/Penguin", -20.0f);
    SetVolumeEvent("event:/Effects/GOAL", -15.0f);
}

void AudioManager::Update() {
    float rpmBrute = VehicleManager::GetInstance().GetVehicle()->GetVehiclePX()->mEngineDriveState.engineState.rotationSpeed;
    
    float rpm;

    if (rpmBrute < 300) {
		rpm = 1000.0f;
    }
    else if (rpmBrute > 420) {
        rpm = 6000.0f;
    }
    else {
		rpm = (rpmBrute - 300.0f) / (420.0f - 300.0f) * 6000.0f;
    }
    
    SetEventParameter("event:/Vehicles/Car Engine", "RPM", rpm);
    sgpImplementation->Update();
}

void AudioManager::LoadSound(const std::string& strSoundName, bool b3d, bool bLooping, bool bStream)
{
    auto tFoundIt = sgpImplementation->mSounds.find(strSoundName);
    if (tFoundIt != sgpImplementation->mSounds.end())
        return;

    FMOD_MODE eMode = FMOD_DEFAULT;
    eMode |= b3d ? FMOD_3D : FMOD_2D;
    eMode |= bLooping ? FMOD_LOOP_NORMAL : FMOD_LOOP_OFF;
    eMode |= bStream ? FMOD_CREATESTREAM : FMOD_CREATECOMPRESSEDSAMPLE;

    FMOD::Sound* pSound = nullptr;
    AudioManager::ErrorCheck(sgpImplementation->mpSystem->createSound(strSoundName.c_str(), eMode, nullptr, &pSound));
    if (pSound) {
        sgpImplementation->mSounds[strSoundName] = pSound;
    }

}

void AudioManager::UnLoadSound(const std::string& strSoundName)
{
    auto tFoundIt = sgpImplementation->mSounds.find(strSoundName);
    if (tFoundIt == sgpImplementation->mSounds.end())
        return;

    AudioManager::ErrorCheck(tFoundIt->second->release());
    sgpImplementation->mSounds.erase(tFoundIt);
}

int AudioManager::PlaySound(const string& strSoundName, const Vector3& vPosition, float fVolumedB)
{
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
    AudioManager::ErrorCheck(sgpImplementation->mpSystem->playSound(tFoundIt->second, nullptr, true, &pChannel));
    if (pChannel)
    {
        FMOD_MODE currMode;
        tFoundIt->second->getMode(&currMode);
        if (currMode & FMOD_3D) {
            FMOD_VECTOR position = VectorToFmod(vPosition);
            AudioManager::ErrorCheck(pChannel->set3DAttributes(&position, nullptr));
        }
        AudioManager::ErrorCheck(pChannel->setVolume(dbToVolume(fVolumedB)));
        AudioManager::ErrorCheck(pChannel->setPaused(false));
        sgpImplementation->mChannels[nChannelId] = pChannel;
    }
    return nChannelId;
}

void AudioManager::SetChannel3dPosition(int nChannelId, const Vector3& vPosition)
{
    auto tFoundIt = sgpImplementation->mChannels.find(nChannelId);
    if (tFoundIt == sgpImplementation->mChannels.end())
        return;

    FMOD_VECTOR position = VectorToFmod(vPosition);
    AudioManager::ErrorCheck(tFoundIt->second->set3DAttributes(&position, NULL));
}

void AudioManager::SetChannelVolume(int nChannelId, float fVolumedB)
{
    auto tFoundIt = sgpImplementation->mChannels.find(nChannelId);
    if (tFoundIt == sgpImplementation->mChannels.end())
        return;

    AudioManager::ErrorCheck(tFoundIt->second->setVolume(dbToVolume(fVolumedB)));
}

void AudioManager::SetVolumeAllEvents(float fVolumedB)
{
	for (auto& it : sgpImplementation->mEvents)
	{
		AudioManager::ErrorCheck(it.second->setVolume(dbToVolume(fVolumedB)));
	}
}

void AudioManager::SetVolumeEvent(const std::string& strEventName, float fVolumedB) {
    auto tFoundit = sgpImplementation->mEvents.find(strEventName);
    if (tFoundit == sgpImplementation->mEvents.end()) { return; }
    
    AudioManager::ErrorCheck(tFoundit->second->setVolume(dbToVolume(fVolumedB)));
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

void AudioManager::LoadEvent(const std::string& strEventName) {
    auto tFoundit = sgpImplementation->mEvents.find(strEventName);
    if (tFoundit != sgpImplementation->mEvents.end())
        return;
    FMOD::Studio::EventDescription* pEventDescription = NULL;
	FMOD_RESULT result = sgpImplementation->mpStudioSystem->getEvent(strEventName.c_str(), &pEventDescription);
    AudioManager::ErrorCheck(result);
    if (pEventDescription) {
        FMOD::Studio::EventInstance* pEventInstance = NULL;
        AudioManager::ErrorCheck(pEventDescription->createInstance(&pEventInstance));
        if (pEventInstance) {
            sgpImplementation->mEvents[strEventName] = pEventInstance;
        }
    }
}

void AudioManager::PlayEvent(const string& strEventName) {
    auto tFoundit = sgpImplementation->mEvents.find(strEventName);
    if (tFoundit == sgpImplementation->mEvents.end()) {
        LoadEvent(strEventName);
        tFoundit = sgpImplementation->mEvents.find(strEventName);
        if (tFoundit == sgpImplementation->mEvents.end())
            return;
    }
    tFoundit->second->start();
}

void AudioManager::PlayLoadedEvent(const string& strEventName) {
    auto tFoundit = sgpImplementation->mEvents.find(strEventName);
    if (tFoundit == sgpImplementation->mEvents.end()) { return; }
    tFoundit->second->start();
}

void AudioManager::StopEvent(const string& strEventName, bool bImmediate) {
    auto tFoundIt = sgpImplementation->mEvents.find(strEventName);
    if (tFoundIt == sgpImplementation->mEvents.end())
        return;

    FMOD_STUDIO_STOP_MODE eMode;
    eMode = bImmediate ? FMOD_STUDIO_STOP_IMMEDIATE : FMOD_STUDIO_STOP_ALLOWFADEOUT;
    AudioManager::ErrorCheck(tFoundIt->second->stop(eMode));
}

bool AudioManager::IsEventPlaying(const string& strEventName) const {
    auto tFoundIt = sgpImplementation->mEvents.find(strEventName);
    if (tFoundIt == sgpImplementation->mEvents.end())
        return false;

	FMOD_STUDIO_PLAYBACK_STATE* state = new FMOD_STUDIO_PLAYBACK_STATE();
    
	FMOD_RESULT aaa = tFoundIt->second->getPlaybackState(state);

    if ( *state == FMOD_STUDIO_PLAYBACK_PLAYING) {
        return true;
    }
    return false;
}

FMOD_STUDIO_PLAYBACK_STATE AudioManager::GetEventPlaybackState(const string& strEventName) const
{
	auto tFoundIt = sgpImplementation->mEvents.find(strEventName);
	if (tFoundIt == sgpImplementation->mEvents.end())
		return FMOD_STUDIO_PLAYBACK_STATE::FMOD_STUDIO_PLAYBACK_STOPPED;

	FMOD_STUDIO_PLAYBACK_STATE* state = new FMOD_STUDIO_PLAYBACK_STATE();
	tFoundIt->second->getPlaybackState(state);

	return *state;
}

void AudioManager::GetEventParameter(const string& strEventName, const string& strParameterName, float* parameter) {
    auto tFoundIt = sgpImplementation->mEvents.find(strEventName);
    if (tFoundIt == sgpImplementation->mEvents.end()) {
        return;
    }

    if (AudioManager::ErrorCheck(tFoundIt->second->getParameterByName(strParameterName.c_str(), parameter)) != FMOD_OK) {
        return;
    }
}

void AudioManager::SetEventParameter(const string& strEventName, const string& strParameterName, float fValue) {
    auto tFoundIt = sgpImplementation->mEvents.find(strEventName);
    if (tFoundIt == sgpImplementation->mEvents.end()) {
        return;
    }

    if (AudioManager::ErrorCheck(tFoundIt->second->setParameterByName(strParameterName.c_str(), fValue)) != FMOD_OK) {
        return;
    }
}

void AudioManager::StopAllChannels()
{
	for (auto& it : sgpImplementation->mChannels)
	{
		it.second->stop();
	}

}


FMOD_VECTOR AudioManager::VectorToFmod(const Vector3& vPosition) {
    FMOD_VECTOR fVec;
    fVec.x = vPosition.x;
    fVec.y = vPosition.y;
    fVec.z = vPosition.z;
    return fVec;
}

float AudioManager::dbToVolume(float dB)
{
    return powf(10.0f, 0.05f * dB);
}

float AudioManager::VolumeTodB(float volume)
{
    return 20.0f * log10f(volume);
}

int AudioManager::ErrorCheck(FMOD_RESULT result) {
    if (result != FMOD_OK) {
        cout << "FMOD ERROR " << result << endl;
        return 1;
    }

    // cout << "FMOD all good" << endl;

    return 0;
}

void AudioManager::Cleanup() {
    delete sgpImplementation;
}

void AudioManager::OnTitleScreen()
{
    PlaySound("Sons\\MP3\\TitleScreen_OST.mp3", { 0, 0, 0 }, -18.0f);
}

void AudioManager::OnPlay()
{
    StopAllChannels();
    PlayLoadedEvent("event:/OST/OST Biome Chaud");
    PlayLoadedEvent("event:/FrequenceSounds/Birds");
    PlayLoadedEvent("event:/Vehicles/Car Engine");
}

void AudioManager::OnRetry()
{
    EntryBiomeWarm();
}

void AudioManager::EntryBiomeWarm() {
    StopEvent("event:/OST/OST Biome Froid", false);
    StopEvent("event:/FrequenceSounds/OhOhOh", false);
    PlayLoadedEvent("event:/OST/OST Biome Chaud");
    PlayLoadedEvent("event:/FrequenceSounds/Birds");
}

void AudioManager::EntryBiomeCold() {
    StopEvent("event:/OST/OST Biome Chaud", false);
    StopEvent("event:/FrequenceSounds/Birds", false);
    PlayLoadedEvent("event:/OST/OST Biome Froid");
    PlayLoadedEvent("event:/FrequenceSounds/OhOhOh");
}