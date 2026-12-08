#pragma once

#include "core/math.h"

class camera
{
public:
    camera(float fov, buz::vec3 base_offset, buz::vec3 base_target_offset);

    buz::mat4 get_view_matrix() const;
    //TODO: cache window_size
    buz::mat4 get_projx_matrix(buz::vec2 window_size) const;

    buz::vec3 get_forward() const;
    buz::vec3 get_right() const;
    float get_fov() const;
    const buz::vec3& get_offset() const;

    void set_target(const buz::vec3& target);
    void orbit(float yaw_rad, float pitch_rad);
    void add_fov(float delta_deg);
    void add_offset(const buz::vec3& delta);
    const buz::vec3& get_target_offset() const;
    void add_target_offset(const buz::vec3& delta);
    void reset_target_offset();

private:
	void set_offset(const buz::vec3& offset);
   float m_fov;
    buz::vec3 m_offset;
    buz::vec3 m_target_offset;
    buz::vec3 m_target;

    float m_near_limit;
    float m_far_limit;
};
