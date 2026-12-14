#pragma once

#include "core/math.h"

#include <vector>
#include <array>


enum class guard_state{
	idle,
	patrol,
    suspicious,
	alert,
    evasion,
    knocked_out
};

struct perception{
    bool sees_snake;
    buz::vec3 snake_feet_pos;
    bool hear_snake;
    buz::vec3 last_heard_snake_pos;

    const std::vector<buz::vec3>& path_points;
};

struct guard_settings;

class guard_brain{
public:
    guard_brain(std::vector<buz::vec3> path, const guard_settings& settings);
    ~guard_brain() = default;

    void on_update(float dt, const buz::vec3& guard_feet_pos, const perception& perception_);
    /// @brief computes a normalized direction based on the guard position and the next point it's going towards to
    /// @param guard_feet_pos position of the guard feet (passing the centre would work anyway since it gets flattened inside)
    /// @return buz::vec3 normalized direction
    buz::vec3 compute_direction(const buz::vec3 guard_feet_pos) const;

    void advance_if_arrived(const buz::vec3 guard_feet_pos, float dt);

    guard_state get_state() const;  

    bool is_snake_in_sight() const;
    float get_hearing_radius() const;

private:
    void update_patrolling(const buz::vec3& guard_feet_pos, float dt);
    void set_state(guard_state next);

    void look_around(float dt);
    void look_for_snake(const buz::vec3 guard_feet_pos, float dt);
    void chase_snake(const buz::vec3 snake_feet_pos, float dt);
    void search_for_snake(const buz::vec3 guard_feet_pos, float dt);
    
    guard_state m_state;

    int m_next_point_index;
    std::vector<buz::vec3> m_path;
    float m_arrival_radius;
    const float m_idle_time_s;
    float m_time_elapsed_s;
    const float m_stuck_time_s;
    float m_stuck_time_elapsed_s;
    const float m_grace_time_s;
    float m_grace_time_elapsed_s;
    
    bool m_is_snake_in_sight;
    bool m_hear_snake;
    
    buz::vec3 m_target;
    
    std::array<buz::vec3, 2> m_search_points;
    const float m_search_time_s;
    float m_search_time_elapsed_s;

    float m_carrot_speed_m_s;
    int m_segment_index;
    int m_points_number;
    float m_t;

    float m_old_length;
    float m_hearing_radius;
};  