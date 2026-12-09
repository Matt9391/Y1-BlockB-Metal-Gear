#pragma once
#include "engine/audio.h"
#include <string>
#include <array>
#include "audio_file.h"


class audio_player{
public:
    audio_player(buz::audio& audio_ref);

    bool play_music(audio_file f);
    bool play_sound(audio_file f);

private:
    buz::audio& m_audio;

	std::array<std::string, static_cast<std::size_t>(audio_file::count)> m_audio_files;

};