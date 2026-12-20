#pragma once
#include "../models/Song.hpp"
#include "IAudioOutputDevice.hpp"
#include "../external/HeadphonesAPI.hpp"

using namespace std;

class HeadphonesAdapter : public IAudioOutputDevice{
    private: 
        HeadphonesAPI* headphonesAPI;

    public: 
        HeadphonesAdapter(HeadphonesAPI* hapi){
            headphonesAPI = hapi;
        }

         void playAudio(Song* song){
            string payload = song->getTitle() + " by " + song->getArtist();
            headphonesAPI->playSoundViaJack(payload);
        }
};