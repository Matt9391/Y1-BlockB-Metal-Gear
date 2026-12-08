#pragma once

#include <array>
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
};

struct cone_settings{
    float view_distance_m;
    float cone_full_angle_deg;
};

struct world_settings{
    float fall_speed_m_per_s;
    float step_height_m;
};


struct camera_data{
    float fov;
    std::array<float,3> offset;
    std::array<float,3> target_offset;
};

struct camera_settings{
    std::vector<camera_data> sets;
};

