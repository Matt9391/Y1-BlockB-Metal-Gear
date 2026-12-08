#include "game_settings.h"
#include "core/json.h"
#include "core/log.h"
#include "core/assert.h"

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(snake_settings,  walk_speed_m_per_s, turn_speed_deg_per_s)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(guard_settings,  walk_speed_m_per_s, turn_speed_deg_per_s, arrival_radius, idle_time_s, stuck_time_s, grace_time_s)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(cone_settings,  view_distance_m, cone_full_angle_deg)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(world_settings, fall_speed_m_per_s, step_height_m)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(camera_data, fov, offset, target_offset)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(camera_settings, sets)

game_settings::game_settings(std::string_view path)
{   
    
    buz::json file = buz::load_json(path);

    if(file.is_discarded()){
        buz::log::error("[game_setttings] Json file \"{}\" contains invalid json or its not found", path);
        buz::fatal_error("[game_setttings] Json file \"{}\" contains invalid json or its not found", path);
        return;
    }
    m_snake_settings = file.at("snake").get<snake_settings>();  
    m_guard_settings = file.at("guard").get<guard_settings>();  
    m_cone_settings  = file.at("cone").get<cone_settings>();  
    m_world_settings  = file.at("world").get<world_settings>();  
    m_camera_settings  = file.at("camera").get<camera_settings>();  
}

const snake_settings& game_settings::get_snake() const { return m_snake_settings; }
const guard_settings& game_settings::get_guard() const { return m_guard_settings; }
const cone_settings& game_settings::get_cone() const { return m_cone_settings; }
const world_settings& game_settings::get_world() const { return m_world_settings; }
const camera_settings& game_settings::get_camera() const { return m_camera_settings; }