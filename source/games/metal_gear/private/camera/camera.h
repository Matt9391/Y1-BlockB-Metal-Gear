#pragma once

#include "camera/camera_data.h"
#include "core/math.h"

class camera
{
public:
    camera(buz::vec2 window_size, const camera_data& camera_data_, const float transition_time_s);

    buz::mat4 get_view_matrix() const;
    //DONE: cache window_size
    buz::mat4 get_projx_matrix() const;

    buz::vec3 get_forward() const;
    buz::vec3 get_right() const;
    float get_fov() const;
    const buz::vec3& get_offset() const;


    void on_update(float dt);

    void set_target(const buz::vec3& target);
    void set_desired_data(const camera_data& camera_data_);
    
    void orbit(float yaw_rad, float pitch_rad);
    void add_fov(float delta_deg);
    void add_offset(const buz::vec3& delta);
    const buz::vec3& get_target_offset() const;
    void add_target_offset(const buz::vec3& delta);
    void reset_target_offset();



private:
	void set_offset(const buz::vec3& offset);

    buz::vec2 m_window_size;

    camera_data m_previous_data;
    camera_data m_current_data;
    camera_data m_desider_data;
    
    buz::vec3 m_target;

    float m_near_limit;
    float m_far_limit;

    float m_transition_time_elapsed_s;
    const float m_transition_time_s;
    float m_ease;

    bool m_is_transitioning;
};
