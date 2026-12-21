#pragma once 
#include<iostream>
#include "../device/BluetoothSpeakerAdapter.hpp"
#include "../device/HeadphonesAdapter.hpp"
#include "../device/IAudioOutputDevice.hpp"
#include "../device/WiredSpeakerAdapter.hpp"
#include "../enums/DeviceType.hpp"

using namespace std;

class DeviceFactory{
    public: 
        static IAudioOutputDevice* createDevice(DeviceType deviceType){
            if(deviceType == DeviceType::BLUETOOTH){
                return new BluetoohSpeakerAdapter(new BluetoothSpeakerAPI());
            } else if(deviceType == DeviceType::WIRED){
                return new WiredSpeakerAdapter(new WiredSpeakerAPI());
            } else {
                return new HeadphonesAdapter(new HeadphonesAPI());
            }
        }
};