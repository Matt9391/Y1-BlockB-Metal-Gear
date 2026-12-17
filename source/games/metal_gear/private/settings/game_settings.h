#pragma once

#include <string_view>

#include "setting_types.h"



class game_settings
{
public:
    game_settings(std::string_view path);

    const snake_settings& get_snake() const;
    const guard_settings& get_guard() const;
    const cone_settings& get_cone() const;
    const world_settings& get_world() const;
    const camera_settings& get_camera() const;
    const radar_settings& get_radar() const;


private:
    snake_settings m_snake_settings;
    guard_settings m_guard_settings;
    cone_settings m_cone_settings;
    world_settings m_world_settings;
    camera_settings m_camera_settings;
    radar_settings m_radar_settings;
};
