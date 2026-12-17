#pragma once
#include "camera/camera_data.h"
#include <vector>

struct snake_settings{
    float walk_speed_m_per_s;
    float turn_speed_deg_per_s;
};

struct guard_settings{
    float walk_speed_m_per_s;
    float turn_speed_deg_per_s;
    float arrival_radius;
    float idle_time_s;
    float stuck_time_s;
    float grace_time_s;
    float carrot_speed_m_s;
    float search_time_s;
    float hearing_radius;
    float gate_distance;
};

struct cone_settings{
    float view_distance_m;
    float cone_full_angle_deg;
};

struct world_settings{
    float fall_speed_m_per_s;
    float step_height_m;
    float elevator_call_time_s;
};


struct camera_settings {
    float transition_time_s;
    std::vector<camera_data> zone_set;
    std::vector<camera_data> lean_set;
};

struct radar_settings{
    buz::vec2 origin;
    buz::vec2 size;
};
