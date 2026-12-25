#include "raylib.h"
#include <string>
#include <iostream>
#include "thingies.h"

// STRUCTS =========================================================================================

struct music {
	Music track;

	std::string path;
	std::string name;
};

// VARIABLES ==========================================================================================

music main_music;

// AUDIO INIT & UPDATE & CLOSE ====================================================================================

void audio_init() {
	InitAudioDevice();

	main_music = { LoadMusicStream("music/space_music.mp3"), "music/", "space_music.mp3" };
	
	if (!IsMusicValid(main_music.track)) {
		std::cout << "FAILED TO FOUND: " << main_music.path + main_music.name + "\n";
		return;
	}
	PlayMusicStream(main_music.track);

	log("Audio script inited", "INFO");
}

void audio_update() {
    if (IsMusicValid(main_music.track)) UpdateMusicStream(main_music.track);
}

void audio_close() {
    if (IsMusicValid(main_music.track)) UnloadMusicStream(main_music.track);
    CloseAudioDevice();

	log("Ended audio scripts", "INFO");
}
