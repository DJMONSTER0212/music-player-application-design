#pragma once
#include "../models/Song.hpp"
#include "IAudioOutputDevice.hpp"
#include "../external/WiredSpeakerAPI.hpp"

using namespace std;

class WiredSpeakerAdapter : public IAudioOutputDevice{
    private : 
        WiredSpeakerAPI* wiredSpeakerAPI;

    public: 
        WiredSpeakerAdapter(WiredSpeakerAPI* api) {
            wiredSpeakerAPI = api;
        }

         void playAudio(Song* song){
            string payload = song->getTitle() + " by " + song->getArtist();
            wiredSpeakerAPI->playSoundViaCable(payload);
        }
};