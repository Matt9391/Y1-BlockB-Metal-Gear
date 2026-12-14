#include "camera.h"
#include <glm/gtc/quaternion.hpp>
#include <algorithm>
#include <cmath>
#include "math/game_math.h"

camera::camera(buz::vec2 window_size, const camera_data& camera_data_, const float transition_time_s)
	: m_window_size(window_size)
	, m_previous_data{ camera_data_}
	, m_current_data{ m_previous_data}
	, m_desider_data{ m_current_data }
	, m_target{ 0.f, 0.f, 0.f }
	, m_near_limit{ 0.1f }
	, m_far_limit{ 200.f }
	, m_transition_time_elapsed_s(0.f)
	, m_transition_time_s(transition_time_s)
	, m_ease(0.f)
	, m_is_transitioning(false)
{
}

void camera::set_target(const buz::vec3& target)
{
	m_target = target;
}

void camera::set_desired_data(const camera_data& camera_data_){
	if(m_desider_data.name == camera_data_.name) return;

	m_previous_data = m_current_data;
	m_desider_data = camera_data_;
	m_transition_time_elapsed_s = 0.f;
	m_is_transitioning = true;
}


void camera::on_update(float dt){
	if (!m_is_transitioning)
        return;

	if(m_current_data == m_desider_data) return;
	
	m_transition_time_elapsed_s += dt;
	
	float t = m_transition_time_elapsed_s / m_transition_time_s;
	m_ease = 1 - (1 - t) * (1 - t);
	
	if(m_transition_time_elapsed_s < m_transition_time_s){
		m_current_data.fov = std::lerp(m_previous_data.fov, m_desider_data.fov, m_ease);
		m_current_data.offset = glm::mix(m_previous_data.offset, m_desider_data.offset, m_ease);
		m_current_data.target_offset = glm::mix(m_previous_data.target_offset, m_desider_data.target_offset, m_ease);
	}else{
		m_current_data = m_desider_data;
		m_transition_time_elapsed_s = 0.f;
		m_is_transitioning = false;	
	}
}


buz::mat4 camera::get_view_matrix() const
{
	buz::vec3 look_at = m_target + m_current_data.target_offset;
	buz::vec3 eye = look_at + m_current_data.offset;
	buz::mat4 view_matrix = glm::lookAtRH(eye, look_at, buz::vec3{ 0.f, 1.f, 0.f });

	return view_matrix;
}

buz::mat4 camera::get_projx_matrix() const
{
	buz::mat4 projx_matrix = glm::perspectiveFovRH_ZO(buz::radians(m_current_data.fov), m_window_size.x, m_window_size.y, m_near_limit, m_far_limit);
	return projx_matrix;
}


buz::vec3 camera::get_forward() const
{
	buz::vec3 negate_offset = -m_current_data.offset;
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

// DONE: review changes since I vibe-coded this, they are not hard but boring to do, review and improve/remove.
void camera::set_offset(const buz::vec3& offset)
{
	m_current_data.offset = offset;
}

float camera::get_fov() const
{
	return m_current_data.fov;
}

const buz::vec3& camera::get_offset() const
{
	return m_current_data.offset;
}

void camera::orbit(float yaw_rad, float pitch_rad)
{
	const buz::vec3 up{ 0.f, 1.f, 0.f };
	const float min_elevation = buz::radians(5.f);
	const float max_elevation = buz::radians(85.f);

	buz::vec3 rotated = glm::angleAxis(-pitch_rad, get_right()) * m_current_data.offset;
	rotated = glm::angleAxis(yaw_rad, up) * rotated;

	const float elevation = std::asin(rotated.y / glm::length(rotated));
	if (elevation < min_elevation || elevation > max_elevation)
	{
		rotated = glm::angleAxis(yaw_rad, up) * m_current_data.offset;
	}

	m_current_data.offset = rotated;
}

void camera::add_fov(float delta_deg)
{
	m_current_data.fov = std::clamp(m_current_data.fov + delta_deg, 1.f, 120.f);
}

void camera::add_offset(const buz::vec3& delta)
{
	m_current_data.offset += delta;
}

const buz::vec3& camera::get_target_offset() const
{
	return m_current_data.target_offset;
}

void camera::add_target_offset(const buz::vec3& delta)
{
	m_current_data.target_offset += delta;
}

void camera::reset_target_offset()
{
	m_current_data.target_offset = buz::vec3{ 0.f, 0.f, 0.f };
}
