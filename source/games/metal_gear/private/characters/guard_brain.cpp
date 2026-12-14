#include "guard_brain.h"
#include "math/game_math.h"
#include "core/assert.h"
#include "core/log.h"
#include "settings/setting_types.h"


namespace
{
	bool should_move(guard_state state)
	{
		switch (state)
		{
		case guard_state::patrol:
		case guard_state::alert:
		case guard_state::suspicious:
		case guard_state::evasion:
			return true;
		case guard_state::idle:
		case guard_state::knocked_out:
			return false;

		default:
			buz::log::error("[guard_brain] invalid state checked for movement");
			break;
		}

		return false;
	}

	std::array<buz::vec3, 2> get_two_closest_points(buz::vec3 pos, const std::vector<buz::vec3>& points)
	{
		std::array<buz::vec3, 2> closest_points;

		float min_dist[2] = { 1e10f, 1e10f };

		for (const buz::vec3& p : points)
		{
			float d = game_math::flat_distance_square(pos, p);

			if (d < min_dist[0])
			{
				min_dist[1] = min_dist[0];
				closest_points[1] = closest_points[0];

				min_dist[0] = d;
				closest_points[0] = p;
			}
			else if (d < min_dist[1])
			{
				min_dist[1] = d;
				closest_points[1] = p;
			}
		}

		return closest_points;
	}
}

guard_brain::guard_brain(std::vector<buz::vec3> path, const guard_settings& settings)
	: m_state(guard_state::patrol)
	, m_next_point_index(0)
	, m_path(std::move(path))
	, m_arrival_radius(settings.arrival_radius)
	, m_idle_time_s(settings.idle_time_s)
	, m_time_elapsed_s(0.f)
	, m_stuck_time_s(settings.stuck_time_s)
	, m_stuck_time_elapsed_s(0.f)
	, m_grace_time_s(settings.grace_time_s)
	, m_grace_time_elapsed_s(0.f)
	, m_is_snake_in_sight(false)
	, m_hear_snake(false)
	, m_target({ 0.f })
	, m_search_time_s(settings.search_time_s) //DONE: put it in the settings
	, m_search_time_elapsed_s(0.f)
	, m_carrot_speed_m_s(settings.carrot_speed_m_s)
	, m_segment_index(0)
	, m_points_number(int(m_path.size()))
	, m_t(0.f)
	, m_old_length(0.f)
	, m_hearing_radius(settings.hearing_radius)
{
	if (m_path.size() < 2)
	{
		buz::fatal_error("[guard_brain] impossible to define a path, not enough points {}", m_path.size());
	}
}

void guard_brain::on_update(float dt, const buz::vec3& guard_feet_pos, const perception& perception_)
{
	guard_state last_state = m_state;
	m_is_snake_in_sight = perception_.sees_snake;
	m_hear_snake = perception_.hear_snake;
	if (perception_.hear_snake)
	{
		m_target = perception_.last_heard_snake_pos;
	}

	switch (m_state)
	{
	case guard_state::idle:
		look_around(dt);
		break;
	case guard_state::patrol:
		update_patrolling(guard_feet_pos, dt);
		break;
	case guard_state::suspicious:
		look_for_snake(guard_feet_pos, dt);
		break;
	case guard_state::alert:
		chase_snake(perception_.snake_feet_pos, dt);
		break;
	case guard_state::evasion:
		search_for_snake(guard_feet_pos,dt);
		break;

	default:	
		buz::log::error("guard state not recognized");
		break;
	}

	if(m_state == guard_state::evasion && last_state != m_state){
		m_search_points = get_two_closest_points(perception_.snake_feet_pos, perception_.path_points);
		m_target = m_search_points[0];

	}
}

buz::vec3 guard_brain::compute_direction(const buz::vec3 guard_feet_pos) const
{
	if (!should_move(m_state))
	{
		return { 0.f, 0.f, 0.f };
	}

	buz::vec3 dir = game_math::flat_vector_to(guard_feet_pos, m_target);

	if(buz::dot(dir, dir) != 0) //DONE: remove the sqrt
	{
		return buz::normalize(dir);
	}

	return { 0.f, 0.f, 0.f };
}

guard_state guard_brain::get_state() const
{
	return m_state;
}

bool guard_brain::is_snake_in_sight() const
{
	return m_is_snake_in_sight;
}

float guard_brain::get_hearing_radius() const{
	return m_hearing_radius;
}


//TODO: remove this unused function at some point
void guard_brain::advance_if_arrived(const buz::vec3 guard_feet_pos, float dt)
{
	const buz::vec3 guard_to_point = game_math::flat_vector_to(guard_feet_pos, m_path[m_segment_index]);
	m_stuck_time_elapsed_s += dt;
	if (m_stuck_time_elapsed_s > m_stuck_time_s)
	{
		m_segment_index = (m_segment_index + 1) % m_path.size();
		m_stuck_time_elapsed_s = 0.f;
	}
	if (buz::dot(guard_to_point, guard_to_point) < m_arrival_radius * m_arrival_radius) //DONE: remove the sqrt
	{
		m_segment_index = (m_segment_index + 1) % m_path.size();
		set_state(guard_state::idle);
	}
}

void guard_brain::update_patrolling(const buz::vec3& guard_feet_pos, float dt)
{
	if (m_is_snake_in_sight)
	{
		set_state(guard_state::alert);
		return;
	}

	if (m_hear_snake)
	{
		set_state(guard_state::suspicious);
		return;
	}

	
	const float d = game_math::flat_distance_square(guard_feet_pos, m_target);

	if (d < 1.f) { //TODO 1.0f is the distance of the gate and  belongs to settings
		m_stuck_time_elapsed_s = 0.f;
		
		{
			const buz::vec3 a = m_path[game_math::wrap_index(m_segment_index, m_points_number)];
			const buz::vec3 b = m_path[game_math::wrap_index(m_segment_index + 1, m_points_number)];
			m_old_length = game_math::flat_distance(a, b);
		}

		m_t += m_carrot_speed_m_s * dt / m_old_length;

		if (m_t >= 1.f) {
			const float overshoot_m = (m_t - 1.f) * m_old_length;

			m_segment_index = (m_segment_index + 1) % m_points_number;

			// Length of the next segment.
			const buz::vec3 a = m_path[game_math::wrap_index(m_segment_index,     m_points_number)];
			const buz::vec3 b = m_path[game_math::wrap_index(m_segment_index + 1, m_points_number)];
			m_old_length = game_math::flat_distance(a, b);

			// Carry the overshoot over, normalised by the new length.
			m_t = overshoot_m / m_old_length;
			set_state(guard_state::idle);
		}
	}else{
		m_stuck_time_elapsed_s += dt;
		if(m_stuck_time_elapsed_s > m_stuck_time_s){
			m_stuck_time_elapsed_s = 0.f;
		
			m_segment_index = (m_segment_index + 1) % m_points_number;
			m_t = 0.f;
		}
	}

	const buz::vec3 previous_point = m_path[game_math::wrap_index(m_segment_index - 1, m_points_number)];
	const buz::vec3 current_point = m_path[game_math::wrap_index(m_segment_index, m_points_number)];
	const buz::vec3 next_point = m_path[game_math::wrap_index(m_segment_index + 1, m_points_number)];
	const buz::vec3 next_next_point = m_path[game_math::wrap_index(m_segment_index + 2, m_points_number)];

	m_target = game_math::vec3_catmull_spline(previous_point, current_point, next_point, next_next_point, m_t);
}

void guard_brain::set_state(guard_state next)
{
	m_state = next;
	m_stuck_time_elapsed_s = 0.f;
	m_grace_time_elapsed_s = 0.f;
}

void guard_brain::look_around(float dt)
{
	if (m_is_snake_in_sight)
	{
		set_state(guard_state::alert);
		return;
	}

	if (m_hear_snake)
	{
		set_state(guard_state::suspicious);
		return;
	}

	m_time_elapsed_s += dt;
	if (m_time_elapsed_s < m_idle_time_s)
	{
		return;
	}

	m_time_elapsed_s = 0.f;
	set_state(guard_state::patrol);
}

void guard_brain::look_for_snake(const buz::vec3 guard_feet_pos, float dt)
{
	if (m_is_snake_in_sight)
	{
		set_state(guard_state::alert);
		return;
	}

	if (game_math::flat_distance(guard_feet_pos, m_target) < m_arrival_radius || game_math::flat_distance(guard_feet_pos, m_target) > m_hearing_radius)
	{
		set_state(guard_state::patrol);
		m_target = guard_feet_pos;
		return;
	}

	m_stuck_time_elapsed_s += dt;
	if (m_stuck_time_elapsed_s > m_stuck_time_s)
	{
		set_state(guard_state::patrol);
	}
}

void guard_brain::chase_snake(const buz::vec3 snake_feet_pos, float dt)
{
	if (!m_is_snake_in_sight)
	{
		m_grace_time_elapsed_s += dt;
		if (m_grace_time_elapsed_s > m_grace_time_s)
		{
			set_state(guard_state::evasion);
		}
	}
	else
	{
		m_target = snake_feet_pos;
	}
}

void guard_brain::search_for_snake(const buz::vec3 guard_feet_pos, float dt)
{
	if (m_is_snake_in_sight)
	{
		set_state(guard_state::alert);
		return;
	}	

	m_search_time_elapsed_s += dt;
	if((game_math::flat_distance_square(guard_feet_pos, m_search_points[0]) < m_arrival_radius * m_arrival_radius)){ //DONE: remove the sqrt)
		m_target = m_search_points[1];
	}

	if(m_search_time_elapsed_s > m_search_time_s ||(game_math::flat_distance(guard_feet_pos, m_search_points[1]) < m_arrival_radius)){
		set_state(guard_state::patrol);
		m_search_time_elapsed_s = 0.f;
	}
}
