#pragma once 
#include "../models/Song.hpp"
#include "IAudioOutputDevice.hpp"
#include "../external/BluetoothSpeakerAPI.hpp"

using namespace std;

class BluetoohSpeakerAdapter : public IAudioOutputDevice{
    private: 
        BluetoothSpeakerAPI* bluetoothAPI;

    public: 
        BluetoohSpeakerAdapter(BluetoothSpeakerAPI* api){
            bluetoothAPI = api;
        }

        void playAudio(Song* song){
            string payload = song->getTitle() + " by " + song->getArtist();
            bluetoothAPI->playSoundViaBluetooth(payload);
        }
};