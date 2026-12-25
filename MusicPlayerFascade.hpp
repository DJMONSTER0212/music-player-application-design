#pragma once
#include "core/AudioEngine.hpp"
#include "models/Playlist.hpp"
#include "models/Song.hpp"
#include "strategies/PlayStrategy.hpp"
#include "enums/DeviceType.hpp"
#include "enums/PlayStrategyType.hpp"
#include "managers/DeviceManager.hpp"
#include "managers/PlaylistManager.hpp"
#include "managers/StrategyManager.hpp"

using namespace std;

class MusicPlayerFascade{
    private: 
        static MusicPlayerFascade* instance;
        AudioEngine* audioEngine;
        Playlist* loadedPlaylist;
        PlayStrategy* playStrategy;

        MusicPlayerFascade(){
            loadedPlaylist = nullptr;
            playStrategy = nullptr;
            audioEngine = nullptr;
        }

        public: 
            static MusicPlayerFascade* getInstance(){
                if(!instance){
                    instance = new MusicPlayerFascade();
                }
                return instance;
            }

            void connectDevice(DeviceType deviceType){
                DeviceManager::getInstance()->connect(deviceType);
            }

            
    void setPlayStrategy(PlayStrategyType strategyType) {
        playStrategy = StrategyManager::getInstance()->getStrategy(strategyType);
    }

            void loadPlaylist(const string& name){
                loadedPlaylist = PlaylistManger::getInstance()->getPlaylist(name);
                if(!playStrategy){
                    throw runtime_error("Play strategy not set before!");
                }
                playStrategy->setPlaylist(loadedPlaylist);
            }

            void playSong(Song* song){
                if(!DeviceManager::getInstance()->hasOutputDevice()){
                    throw runtime_error("No audio device connected");
                }
                IAudioOutputDevice* device = DeviceManager::getInstance()->getAudioDevice();
                audioEngine->play(device , song);
            }

            void pauseSong(Song* song){
                if(audioEngine->getCurrentSongTitle() != song->getTitle()){
                    throw runtime_error("cannot pause not playing the current song");
                }
                audioEngine->pause();
            }

            void playAllTracks(){
                if(!loadedPlaylist){
                    throw runtime_error("No playlist loaded");
                }
                while (playStrategy->hasNext()){
                    Song* nextSong = playStrategy->next();
                    IAudioOutputDevice* device = DeviceManager::getInstance()->getAudioDevice();
                    audioEngine->play(device , nextSong);
                }

                cout<<"Completed playlist::" <<endl;
            }

            void playNextTrack(){
                if(!loadedPlaylist){
                    throw runtime_error("No playlist loaded");
                } 
                if(playStrategy->hasNext()){
                    Song* nextSong = playStrategy->next();
                    IAudioOutputDevice* device = DeviceManager::getInstance()->getAudioDevice();
                    audioEngine->play(device , nextSong);
                } else {
                    cout<<"Completed the playlist" <<endl;
                }
            }

            void playPreviosTrack(){
                if(!loadedPlaylist){
                    throw runtime_error("No playlist loaded!");
                }
                if(!playStrategy->hasPrevious()){
                    Song* prevSong = playStrategy->Previous();
                    IAudioOutputDevice* device = DeviceManager::getInstance()->getAudioDevice();
                    audioEngine->play(device , prevSong);
                } else {
                    cout<<"Completed playlist" <<endl;
                }
            }

            void enqueueNext(Song* song){
                playStrategy->addToNext(song);
            }
};

MusicPlayerFascade* MusicPlayerFascade::instance = nullptr;