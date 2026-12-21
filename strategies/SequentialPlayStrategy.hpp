#pragma once 
#include<iostream>
#include "../models/Playlist.hpp"
#include "PlayStrategy.hpp"

using namespace std;

class SequentialPlayStrategy : public PlayStrategy{
    private : 
        Playlist* currnetPlaylist;
        int currentIndex;

    public: 
        SequentialPlayStrategy(){
            currnetPlaylist  = nullptr;
            currentIndex = -1;
        }

        void setPlaylist(Playlist* playlist) override{
            currentIndex = -1;
            currnetPlaylist = playlist;
        }

        bool hasNext() override{
            return ((currentIndex + 1) < currnetPlaylist->getSize());
        }

        Song* next() override{
            if(!currnetPlaylist || currnetPlaylist->getSize() == 0) throw runtime_error("No playlist is loaded or playlist is empty");
            currentIndex = currentIndex + 1;
            return currnetPlaylist->getSongs()[currentIndex];
        }

        bool hasPrevious() override{
            return (currentIndex -1 >0);
        }

        Song* Previous() override{
            if(!currnetPlaylist || currnetPlaylist->getSize() == 0) throw runtime_error("No playlist is loaded or playlist is empty");
            currentIndex = currentIndex - 1;
            return currnetPlaylist->getSongs()[currentIndex];
        }

};