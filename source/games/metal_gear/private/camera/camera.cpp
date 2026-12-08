#include "camera.h"
#include <glm/gtc/quaternion.hpp>
#include <algorithm>
#include <cmath>

camera::camera(float fov, buz::vec3 base_offset, buz::vec3 base_target_offset) :
    m_fov{fov},
    m_offset{base_offset},
    m_target_offset{base_target_offset},
    m_target{0.f, 0.f, 0.f},
    m_near_limit{0.1f},
    m_far_limit{200.f}
{

}

void camera::set_target(const buz::vec3& target)
{
	m_target = target;
}

buz::mat4 camera::get_view_matrix() const
{
	buz::vec3 look_at = m_target + m_target_offset;
	buz::vec3 eye = look_at + m_offset;
	buz::mat4 view_matrix = glm::lookAtRH(eye, look_at, buz::vec3{ 0.f, 1.f, 0.f });

	return view_matrix;
}

buz::mat4 camera::get_projx_matrix(buz::vec2 window_size) const
{
	buz::mat4 projx_matrix = glm::perspectiveFovRH_ZO(buz::radians(m_fov), window_size.x, window_size.y, m_near_limit, m_far_limit);
	return projx_matrix;
}

//TODO: review changes since I vibe-coded this, they are not hard but boring to do, review and improve/remove.

buz::vec3 camera::get_forward() const
{
	buz::vec3 negate_offset = -m_offset;
	negate_offset.y = 0.f;
	negate_offset = buz::normalize(negate_offset);
	return negate_offset;
}

buz::vec3 camera::get_right() const
{
	// DONE: listen to eloy and dont do this maybe (avoid cross product)
	buz::vec3 fwd = get_forward();
	return buz::vec3{ -fwd.z, 0.f, fwd.x };
}

void camera::set_offset(const buz::vec3& offset)
{
	m_offset = offset;
}

float camera::get_fov() const
{
	return m_fov;
}

const buz::vec3& camera::get_offset() const
{
	return m_offset;
}

void camera::orbit(float yaw_rad, float pitch_rad)
{
	const buz::vec3 up{ 0.f, 1.f, 0.f };
	const float min_elevation = buz::radians(5.f);
	const float max_elevation = buz::radians(85.f);

	buz::vec3 rotated = glm::angleAxis(-pitch_rad, get_right()) * m_offset;
	rotated = glm::angleAxis(yaw_rad, up) * rotated;

	const float elevation = std::asin(rotated.y / glm::length(rotated));
	if (elevation < min_elevation || elevation > max_elevation)
	{
		rotated = glm::angleAxis(yaw_rad, up) * m_offset;
	}

	m_offset = rotated;
}

void camera::add_fov(float delta_deg)
{
	m_fov = std::clamp(m_fov + delta_deg, 1.f, 120.f);
}

void camera::add_offset(const buz::vec3& delta)
{
	m_offset += delta;
}

const buz::vec3& camera::get_target_offset() const
{
	return m_target_offset;
}

void camera::add_target_offset(const buz::vec3& delta)
{
	m_target_offset += delta;
}

void camera::reset_target_offset(){
    m_target_offset = buz::vec3{0.f, 0.f, 0.f};
}   