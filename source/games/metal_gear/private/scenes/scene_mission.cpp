#include "scene_mission.h"
#include "engine/engine.h"
#include "engine/input.h"
#include "engine/window.h"
#include "core/log.h"
#include "renderer_2d/screen_renderer.h"
#include "renderer_3d/debug_draw.h"
#include "collision/collision_math.h"
#include "characters/control.h"
#include "settings/game_settings.h"
#include "math/game_math.h"

namespace
{
	void update_camera_controls(camera& cam, const buz::input& input, float delta_seconds)
	{
		const float orbit_speed = buz::radians(90.f) * delta_seconds;
		const float fov_speed = 20.f * delta_seconds;
		const float offset_speed = 2.f * delta_seconds;

		float yaw = 0.f;
		float pitch = 0.f;
		if (input.is_key_down(buz::key::left)) { yaw -= orbit_speed; }
		if (input.is_key_down(buz::key::right)) { yaw += orbit_speed; }
		if (input.is_key_down(buz::key::up)) { pitch += orbit_speed; }
		if (input.is_key_down(buz::key::down)) { pitch -= orbit_speed; }
		if (yaw != 0.f || pitch != 0.f) { cam.orbit(yaw, pitch); }

		if (input.is_key_down(buz::key::u)) { cam.add_fov(fov_speed); }
		if (input.is_key_down(buz::key::i)) { cam.add_fov(-fov_speed); }

		const bool target_mode = input.is_key_down(buz::key::y);
		if (input.was_key_pressed(buz::key::r)) { cam.reset_target_offset(); }

		buz::vec3 delta{ 0.f, 0.f, 0.f };
		if (input.is_key_down(buz::key::o)) { delta.x += offset_speed; }
		if (input.is_key_down(buz::key::p)) { delta.x -= offset_speed; }
		if (input.is_key_down(buz::key::k)) { delta.y += offset_speed; }
		if (input.is_key_down(buz::key::l)) { delta.y -= offset_speed; }
		if (input.is_key_down(buz::key::n)) { delta.z += offset_speed; }
		if (input.is_key_down(buz::key::m)) { delta.z -= offset_speed; }

		if (target_mode) { cam.add_target_offset(delta); }
		else { cam.add_offset(delta); }

		if (input.was_key_pressed(buz::key::h))
		{
			const buz::vec3& offset = cam.get_offset();
			const buz::vec3& target_offset = cam.get_target_offset();
			buz::log::info("camera fov: {} offset: {}, {}, {} target offset: {}, {}, {}", cam.get_fov(), offset.x, offset.y, offset.z, target_offset.x, target_offset.y, target_offset.z);
			buz::log::info("{{ \"fov\": {:.2f}, \"offset\": [{:.2f}, {:.2f}, {:.2f}], \"target_offset\": [{:.2f}, {:.2f}, {:.2f}] }}", cam.get_fov(), offset.x, offset.y, offset.z, target_offset.x, target_offset.y, target_offset.z);
		}
	}
}

camera_data c;
camera_data c2;
//TODO: review changes since I vibe-coded this, they are not hard but boring to do, review and improve/remove.
scene_mission::scene_mission(scene_type this_scene, scene_type next_scene, asset_cache& asset_cache_, audio_player& audio_player_, game_settings& game_settings_)
	: scene(this_scene, next_scene, asset_cache_)
	, m_camera(game_settings_.get_camera().zone_set[0],game_settings_.get_camera().transition_time_s) // TODO: camera offset array in the JSON
	, m_level(get_asset_cache().get_textured_model("models/dock_v15.glb"), game_settings_.get_world().step_height_m)
	, m_snake(get_asset_cache().get_textured_model("models/soldier.glb"), m_level.get_snake_spawn_pos(), game_settings_.get_snake(), game_settings_.get_world().fall_speed_m_per_s)
	, m_camera_director(m_level.get_camera_zones(), game_settings_.get_camera().zone_set)
	, m_view_cone(game_settings_.get_cone().view_distance_m, game_settings_.get_cone().cone_full_angle_deg, std::cos(buz::radians(game_settings_.get_cone().cone_full_angle_deg / 2.f)))
	, m_elevator_call_time_elasped_s(0.f)
	, m_elevator_call_time_s(3.f) //TODO: move this to settings
	, m_elevator_called(false)
	, m_elevator_arrived(false)
	, m_audio_player(audio_player_)
{
	c = game_settings_.get_camera().zone_set[1];
	c2 = game_settings_.get_camera().zone_set[0];
	// DONE: change guard number to some variable or settings
	for (int i = 0; i < m_level.get_guard_number(); i++)
	{
		m_guard_units.emplace_back(
			guard_brain(m_level.get_path(i), game_settings_.get_guard().arrival_radius, game_settings_.get_guard().idle_time_s, game_settings_.get_guard().stuck_time_s, game_settings_.get_guard().grace_time_s, game_settings_.get_guard().walk_speed_m_per_s * 1.5f),
			character(
				get_asset_cache().get_textured_model("models/soldier.glb"),	
				m_level.get_path(i).at(0),
				game_settings_.get_guard().turn_speed_deg_per_s,
				game_settings_.get_guard().walk_speed_m_per_s,
				game_settings_.get_world().fall_speed_m_per_s));
	}

	m_audio_player.play_music(audio_file::main_theme);
}

void scene_mission::on_update(buz::engine& engine, float delta_seconds)
{
	const buz::input& input = engine.get_input();

	update_camera_controls(m_camera, input, delta_seconds);
	
	m_camera.set_desired_data(m_camera_director.get_camera_zone_data({m_snake.get_character().get_centre(), m_snake.get_character().get_size()}));
	if (input.was_key_pressed(buz::key::g)) { m_camera.set_desired_data(c); }
	if (input.was_key_pressed(buz::key::f)) { m_camera.set_desired_data(c2); }
	if (input.was_key_pressed(buz::key::space)) { set_invoke_next_scene(true); }
	if (input.was_key_pressed(buz::key::b))
	{
		collision_math::collision_disabled = !collision_math::collision_disabled;
		buz::log::info("coll {}", collision_math::collision_disabled);
	}
	m_camera.on_update(delta_seconds);

	const buz::vec3 player_direction = player_control::compute_direction(input, m_camera.get_forward(), m_camera.get_right());
	m_snake.on_update(delta_seconds, player_direction, m_level.get_collision_world());

	for (int i = 0; i < m_guard_units.size(); i++)
	{
		guard_unit& g = m_guard_units[i];

		bool snake_detected = game_math::is_point_in_cone(g.body.get_centre(), g.body.get_forward(), m_view_cone, m_snake.get_character().get_centre());
		bool snake_in_sight = m_level.get_collision_world().vector_intersect_boxes(g.body.get_centre(), m_snake.get_character().get_centre());

		buz::vec3 hear_pos = g.body.get_pos();
		if(input.was_key_pressed(buz::key::j)) { 
			hear_pos = m_snake.get_character().get_pos();
		}

		perception p{.sees_snake = snake_detected && snake_in_sight, .snake_feet_pos = m_snake.get_character().get_pos(), .hear_snake = input.was_key_pressed(buz::key::j), .last_heard_snake_pos = hear_pos, .path_points = m_level.get_paths_points()};
		g.brain.on_update(delta_seconds, g.body.get_pos(), p);

		const buz::vec3 guard_direction = g.brain.compute_direction(g.body.get_pos());
		g.body.on_update(delta_seconds, guard_direction, m_level.get_collision_world());

		if(g.brain.get_state() == guard_state::alert && 
		   collision_math::aabb_is_overlapping(collision_math::aabb_overlap(m_snake.get_character().get_centre(), 
																			m_snake.get_character().get_size(),
																			g.body.get_centre(),
																			g.body.get_size()
																			)
											)
		){
			set_next_scene_type(scene_type::game_over);
			set_invoke_next_scene(true);
		
		}
	}

	if (input.was_key_pressed(buz::key::e) && 
		collision_math::aabb_is_overlapping(collision_math::aabb_overlap(m_snake.get_character().get_centre(), 
																			m_snake.get_character().get_size(),
																			m_level.get_elevator_trigger_box().centre,
																			m_level.get_elevator_trigger_box().size
																		)))
	{
		m_elevator_called = true;
	}

	if(m_elevator_called){
		m_elevator_call_time_elasped_s += delta_seconds;
		if(m_elevator_call_time_elasped_s > m_elevator_call_time_s){
			m_elevator_arrived = true;
		}
	}

	if (m_elevator_arrived &&
		collision_math::aabb_is_overlapping(collision_math::aabb_overlap(m_snake.get_character().get_centre(), 
																			m_snake.get_character().get_size(),
																			m_level.get_elevator_floor_box().centre,
																			m_level.get_elevator_floor_box().size
																		)))
	{
		set_next_scene_type(scene_type::game_complete);
		set_invoke_next_scene(true);
	}

	m_camera.set_target(m_snake.get_character().get_pos());
}

void scene_mission::on_render_world(buz::engine& engine, buz::world_renderer_3d& world_3d)
{
	world_3d.set_camera(m_camera.get_view_matrix(), m_camera.get_projx_matrix(engine.get_window().get_size()));

	m_level.draw_3d(world_3d);

	m_snake.get_character().draw_3d(world_3d);

	for (int i = 0; i < m_guard_units.size(); i++)
	{
		guard_unit& g = m_guard_units[i];
		g.body.draw_3d(world_3d);

		buz::color cone_color{ 0.f, 0.f, 1.f, 1.f };

		if (g.brain.is_snake_in_sight())
		{
			cone_color = { 1.f, 0.f, 1.f, 1.f };
		}

		buz::debug_draw::cone(world_3d,
			g.body.get_centre(),
			g.body.get_forward(),
			m_view_cone.view_distance_m,
			buz::radians(m_view_cone.cone_full_angle_deg / 2.f),
			cone_color);

		buz::debug_draw::line(world_3d, g.body.get_centre(), m_snake.get_character().get_centre(), {1.f, 1.f, 0.f, 1.f});
		
		

	}
}

void scene_mission::on_render_screen(buz::engine& engine, buz::screen_renderer& screen)
{
	const buz::color text_color = { 1.0f, 1.0f, 1.0f, 0.8f };
	screen.draw_text(get_font(), "mission scene scene", { 16.0f, 16.0f }, 12.0f, text_color);

	buz::vec2 window_size = engine.get_window().get_size();
	float char_size = 48;
	for (int i = 0; i < m_guard_units.size(); i++)
	{
		guard_unit& g = m_guard_units[i];
		if (g.brain.get_state() == guard_state::alert ||g.brain.get_state() == guard_state::evasion)
		{
			// TODO: move them to a function draw_alert_mark
			buz::vec3 point = g.body.get_centre();
			point.y += g.body.get_size().y / 1.5f;
			buz::vec4 spot_mark = m_camera.get_projx_matrix(window_size) * m_camera.get_view_matrix() * buz::vec4{ point, 1.f };
			if (spot_mark.w <= 0)
			{
				continue;
			}

			spot_mark /= spot_mark.w;

			buz::vec2 text_pos{ game_math::remap(spot_mark.x, -1.f, 1.f, 0.f, window_size.x) - char_size / 2.f,
				game_math::remap(spot_mark.y, -1.f, 1.f, window_size.y, 0.f) };
			
			if(g.brain.get_state() == guard_state::alert){
				screen.draw_text(get_font(), "!", text_pos, char_size, { 1.f, 0.f, 0.f, 1.f });
				
			}else{
				screen.draw_text(get_font(), "$", text_pos, char_size, { 1.f, 0.f, 0.f, 1.f });

			}
		}
	}
}
