#ifndef MUSIC_H
#define MUSIC_H

#include <iostream>
#include <string>
#include <vector>

struct Music {
    std::string title;
    std::string artist;
    std::string album;
    int year;
};

class MusicStreamingService {
private:
    std::vector<Music> musicList;

public:
    // 인자 4개를 정확히 받도록 정의
    void addMusic(std::string title, std::string artist, std::string album, int year) {
        musicList.push_back({ title, artist, album, year });
    }

    void searchByTitle(std::string title) {
        std::cout << "\n[제목 검색: " << title << "]" << std::endl;
        bool found = false;
        for (const auto& m : musicList) {
            if (m.title == title) {
                std::cout << "찾음 -> " << m.title << " - " << m.artist << std::endl;
                found = true;
            }
        }
        if (!found) std::cout << "결과 없음." << std::endl;
    }

    void searchByArtist(std::string artist) {
        std::cout << "\n[아티스트 검색: " << artist << "]" << std::endl;
        bool found = false;
        for (const auto& m : musicList) {
            if (m.artist == artist) {
                std::cout << "찾음 -> " << m.title << " - " << m.artist << std::endl;
                found = true;
            }
        }
        if (!found) std::cout << "결과 없음." << std::endl;
    }
};

#endif