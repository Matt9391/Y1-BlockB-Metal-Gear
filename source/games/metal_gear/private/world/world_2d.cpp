#include "world_2d.h"

namespace
{

	buz::vec2 from_3d_to_2d(const buz::vec3& v)
	{
		return buz::vec2{ v.x, v.z };
	}
}

void world_2d::reset_dynamic_world()
{
	m_dots.clear();
	m_cones.clear();
}

void world_2d::reset_static_world()
{
	m_rects.clear();
}

const buz::vec2& world_2d::get_focus_dot() const
{
	return m_focus_dot;
}

const std::vector<buz::vec2>& world_2d::get_dots() const
{
	return m_dots;
}
const std::vector<world_2d::rect>& world_2d::get_rects() const
{
	return m_rects;
}
const std::vector<world_2d::cone>& world_2d::get_cones() const
{
	return m_cones;
}

void world_2d::set_focus_dot(buz::vec3 pos)
{
	m_focus_dot = from_3d_to_2d(pos);
}

void world_2d::add_dot(buz::vec3 pos)
{
	m_dots.emplace_back(from_3d_to_2d(pos));
}

void world_2d::add_rect(buz::vec3 centre, buz::vec3 size)
{
	m_rects.emplace_back(rect{ from_3d_to_2d(centre), from_3d_to_2d(size) });
}

void world_2d::add_cone(buz::vec3 centre, buz::vec3 dir, float length, float full_angle_deg)
{
	m_cones.emplace_back(cone{ from_3d_to_2d(centre), from_3d_to_2d(dir), length, full_angle_deg });
}
