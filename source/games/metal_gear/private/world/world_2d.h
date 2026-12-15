#pragma once

#include "core/math.h"
#include <vector>

class world_2d
{
public:
    //Rule of 0

    struct rect
    {
        buz::vec2 centre;
        buz::vec2 size;
    };

    struct cone
    {
        buz::vec2 apex;
        buz::vec2 dir;
        float length;
        float full_angle_deg;
    };

	void reset_dynamic_world();
	void reset_static_world();

    const buz::vec2& get_focus_dot() const;
    const std::vector<buz::vec2>& get_dots() const;
    const std::vector<rect>& get_rects() const;
    const std::vector<cone>& get_cones() const;

    void set_focus_dot(buz::vec3 pos);
	void add_dot(buz::vec3 pos);
	void add_rect(buz::vec3 centre, buz::vec3 size);
	void add_cone(buz::vec3 centre, buz::vec3 dir, float length, float full_angle_deg);

private:
	// buz::vec2 from_3d_to_2d(const buz::vec3& v);

    buz::vec2 m_focus_dot{0.f, 0.f};
	std::vector<buz::vec2> m_dots;
	std::vector<rect> m_rects;
	std::vector<cone> m_cones;
};
