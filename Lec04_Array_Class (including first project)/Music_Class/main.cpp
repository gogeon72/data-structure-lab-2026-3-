#include "Music.h"

int main() {
    MusicStreamingService service;

    // 인자 4개를 정확히 전달
    service.addMusic("Ditto", "NewJeans", "OMG", 2023);
    service.addMusic("밤편지", "아이유", "Palette", 2017);

    service.searchByTitle("Ditto");
    service.searchByArtist("아이유");

    return 0;
}