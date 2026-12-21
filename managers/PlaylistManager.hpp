#pragma once 
#include "../models/Playlist.hpp"
#include<iostream>
#include <map>
#include<string>

using namespace std;

class PlaylistManger{
    private: 
        static PlaylistManger*  instance;
        map<string , Playlist*> playlists;
        PlaylistManger(){}
    
    public: 
        static PlaylistManger* getInstance(){
            if(!instance){
                instance = new PlaylistManger();
            }
            return instance;
        }

        void createPlaylist(const string& name){
            if(playlists.count(name)){
                throw runtime_error("Playlist with this name already exists !");
            }
            playlists[name]  = new Playlist(name);
        }

        void addSongToPlaylist(const string& playlistName, Song* song){
            if(!playlists.count(playlistName)){
                throw runtime_error("Playlist not found !");
            }
            playlists[playlistName]->addSongToPlaylist(song);
        }

        Playlist* getPlaylist(const string& name){
            if(!playlists.count(name)){
                throw runtime_error("Playlist not found !");
            }
            return playlists[name];
        }
};

PlaylistManger* PlaylistManger::instance = nullptr;