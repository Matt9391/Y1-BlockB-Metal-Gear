#include "audio_player.h"
#include "core/log.h"
#include <string>

using enum audio_file;

namespace{
	//vansh I couldnt use str view
	const std::string r = "audio\\";

}

audio_player::audio_player(buz::audio& audio_ref)
	: m_audio(audio_ref)
{
	m_audio_files[size_t(main_theme)] = r + "main_theme.wav";
}

bool audio_player::play_music(audio_file f)
{   
    std::string_view audio_name = get_audio_name(f);
	m_audio.play_music(audio_name);

	return true;
}

bool audio_player::play_sound(audio_file f)
{
    std::string_view audio_name = get_audio_name(f);

	m_audio.play_sound(audio_name);

	return true;
}

std::string_view audio_player::get_audio_name(audio_file f) const
{
	const auto index = static_cast<std::size_t>(f);
    
	if (index >= m_audio_files.size())
	
	{
        buz::log::error("You looked for an audio file integer {} but the size of the array is just {}", index, m_audio_files.size());
        return "";
	}
    const std::string_view audio_name = m_audio_files[index];
    
    return audio_name;
}
