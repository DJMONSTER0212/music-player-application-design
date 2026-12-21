#pragma once 
#include<iostream>
#include "../models/Playlist.hpp"
#include "PlayStrategy.hpp"
#include <Stack>

using namespace std;

class RandomPlayStrategy : public PlayStrategy{
    private : 
        Playlist* currnetPlaylist;
        vector<Song*> remainingSongs;
        stack<Song*> history;

    public: 
        RandomPlayStrategy(){
            currnetPlaylist  = nullptr;
           srand((unsigned)time(nullptr));
        }

        void setPlaylist(Playlist* playlist) override{
            currnetPlaylist = playlist;
            if(!currnetPlaylist || currnetPlaylist->getSize() ==0) return;
            remainingSongs = currnetPlaylist->getSongs();
            history = stack<Song*>();
        }

        bool hasNext() override{
            return currnetPlaylist && !remainingSongs.empty();
        }

        Song* next() override{
            if(!currnetPlaylist || currnetPlaylist->getSize() == 0) throw runtime_error("No playlist is loaded or playlist is empty");
            if(remainingSongs.empty()){
                throw runtime_error("No songs left to play");
            }
            int idx = rand() % remainingSongs.size();
            Song* selectedSong = remainingSongs[idx];

            swap(remainingSongs[idx] , remainingSongs.back());
            remainingSongs.pop_back();
            history.push(selectedSong);

            return selectedSong;
        }

        bool hasPrevious() override{
            return history.size() > 0;
        }

        Song* Previous() override{
            if(history.empty()) throw runtime_error("No Previous song available!");

            Song* song  = history.top();
            history.pop();
            return song;
        }

};