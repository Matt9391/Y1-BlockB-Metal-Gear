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
	// TODO: review changes since I vibe-coded this, they are not hard but boring to do, review and improve/remove.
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
		else
		{
			cam.add_offset(delta);
		}

		if (input.was_key_pressed(buz::key::h))
		{
			const buz::vec3& offset = cam.get_offset();
			const buz::vec3& target_offset = cam.get_target_offset();
			buz::log::info("camera fov: {} offset: {}, {}, {} target offset: {}, {}, {}", cam.get_fov(), offset.x, offset.y, offset.z, target_offset.x, target_offset.y, target_offset.z);
			buz::log::info("{{ \"fov\": {:.2f}, \"offset\": [{:.2f}, {:.2f}, {:.2f}], \"target_offset\": [{:.2f}, {:.2f}, {:.2f}] }}", cam.get_fov(), offset.x, offset.y, offset.z, target_offset.x, target_offset.y, target_offset.z);
		}
	}
}

scene_mission::scene_mission(buz::engine& engine, scene_type this_scene, scene_type next_scene, asset_cache& asset_cache_, audio_player& audio_player_, const game_settings& settings)
	: scene(this_scene, next_scene, asset_cache_)
	, m_camera(engine.get_window().get_size(), settings.get_camera().zone_set[0], settings.get_camera().transition_time_s) // DONE: camera offset array in the JSON
	, m_level(get_asset_cache().get_textured_model("models/dock_v15.glb"), settings.get_world().step_height_m)
	, m_snake(get_asset_cache().get_textured_model("models/soldier.glb"), m_level.get_snake_spawn_pos(), settings.get_snake(), settings.get_world().fall_speed_m_per_s)
	, m_camera_director(m_level.get_camera_zones(), settings.get_camera().zone_set, settings.get_camera().lean_set)
	, m_view_cone(settings.get_cone().view_distance_m, settings.get_cone().cone_full_angle_deg, std::cos(buz::radians(settings.get_cone().cone_full_angle_deg / 2.f)))
	, m_elevator_call_time_elasped_s(0.f)
	, m_elevator_call_time_s(settings.get_world().elevator_call_time_s) // DONE: move this to settings
	, m_elevator_called(false)
	, m_elevator_arrived(false)
	, m_audio_player(audio_player_)
	, m_excalamtion(get_asset_cache().get_textured_model("models/exclamation_red.glb"))
	, m_question(get_asset_cache().get_textured_model("models/question_orange.glb"))
	//TODO: MOVE the world origin and world size in blender with an empty. move origin and size in the settings radar
	, m_radar_data{.origin{1100.f, 50.f}, .size{200, 200}, .world_origin{-10.f, -29.f}, .world_size{ buz::vec2{8.f, 3.f} - buz::vec2{-10.f, -29.f}}}
{
	// DONE: change guard number to some variable or settings
	for (size_t i = 0; i < m_level.get_guard_number(); i++)
	{
		m_guard_units.emplace_back(
			guard_brain(m_level.get_path(i), settings.get_guard()),
			character(
				get_asset_cache().get_textured_model("models/soldier.glb"),
				m_level.get_path(i).at(0),
				settings.get_guard().turn_speed_deg_per_s,
				settings.get_guard().walk_speed_m_per_s,
				settings.get_world().fall_speed_m_per_s));
	}

	m_audio_player.play_music(audio_file::main_theme);

	m_world_2d.reset_static_world();

	for(const collider::box& b : m_level.get_collision_world().get_vertical_boxes()){
		m_world_2d.add_rect(b.centre, b.size);
	}
}

void scene_mission::on_update(buz::engine& engine, float delta_seconds)
{	
	m_world_2d.reset_dynamic_world();

	const buz::input& input = engine.get_input();

	update_camera_controls(m_camera, input, delta_seconds);

	//TODO: fix this ass ugly lineP and add key toggle
	m_camera.set_desired_data(m_camera_director.get_camera_data({ m_snake.get_character().get_centre(), m_snake.get_character().get_size() }, m_level.get_collision_world().get_box_intersecting_vector(m_snake.get_character().get_centre(), 0.4f)));
	if (input.was_key_pressed(buz::key::space)) { set_invoke_next_scene(true); }
	if (input.was_key_pressed(buz::key::b))
	{
		collision_math::collision_disabled = !collision_math::collision_disabled;
		buz::log::info("coll {}", collision_math::collision_disabled);
	}
	m_camera.on_update(delta_seconds);

	const buz::vec3 snake_direction = player_control::compute_direction(input, m_camera.get_forward(), m_camera.get_right());
	m_snake.on_update(delta_seconds, snake_direction, m_level.get_collision_world());

	m_world_2d.set_focus_dot(m_snake.get_character().get_pos());
	buz::log::info("x: {} , z: {}", m_snake.get_character().get_pos().x, m_snake.get_character().get_pos().z);

	for (guard_unit& g : m_guard_units)
	{
		bool snake_detected = game_math::is_point_in_cone(g.body.get_centre(), g.body.get_forward(), m_view_cone, m_snake.get_character().get_centre());
		bool snake_in_sight = !m_level.get_collision_world().vector_intersect_boxes(g.body.get_centre(), m_snake.get_character().get_centre());

		buz::vec3 hear_pos = g.body.get_pos();
		if (input.was_key_pressed(buz::key::j))
		{
			hear_pos = m_snake.get_character().get_pos();
		}

		perception p{ .sees_snake = snake_detected && snake_in_sight,
			 .snake_feet_pos = m_snake.get_character().get_pos(), 
			 .hear_snake = input.was_key_pressed(buz::key::j), 
			 .last_heard_snake_pos = hear_pos, .path_points = m_level.get_paths_points() };
		g.brain.on_update(delta_seconds, g.body.get_pos(), p);

		const buz::vec3 guard_direction = g.brain.compute_direction(g.body.get_pos());
		g.body.on_update(delta_seconds, guard_direction, m_level.get_collision_world());

		if (g.brain.get_state() == guard_state::alert && collision_math::aabb_is_overlapping(collision_math::aabb_overlap(m_snake.get_character().get_centre(), m_snake.get_character().get_size(), g.body.get_centre(), g.body.get_size())))
		{
			set_next_scene_type(scene_type::game_over);
			set_invoke_next_scene(true);
		}

		m_world_2d.add_dot(g.body.get_pos());
		m_world_2d.add_cone(g.body.get_pos(), g.body.get_forward(), m_view_cone.view_distance_m, m_view_cone.cone_full_angle_deg);
	}

	if (input.was_key_pressed(buz::key::e) && collision_math::aabb_is_overlapping(collision_math::aabb_overlap(m_snake.get_character().get_centre(), m_snake.get_character().get_size(), m_level.get_elevator_trigger_box().centre, m_level.get_elevator_trigger_box().size)))
	{
		m_elevator_called = true;
	}

	if (m_elevator_called)
	{
		m_elevator_call_time_elasped_s += delta_seconds;
		if (m_elevator_call_time_elasped_s > m_elevator_call_time_s)
		{
			m_elevator_arrived = true;
		}
	}

	if (m_elevator_arrived && collision_math::aabb_is_overlapping(collision_math::aabb_overlap(m_snake.get_character().get_centre(), m_snake.get_character().get_size(), m_level.get_elevator_floor_box().centre, m_level.get_elevator_floor_box().size)))
	{
		set_next_scene_type(scene_type::game_complete);
		set_invoke_next_scene(true);
	}

	m_camera.set_target(m_snake.get_character().get_pos());
}

void scene_mission::on_render_world(buz::engine&, buz::world_renderer_3d& world_3d)
{
	world_3d.set_camera(m_camera.get_view_matrix(), m_camera.get_projx_matrix());

	m_level.draw_3d(world_3d);

	m_snake.get_character().draw_3d(world_3d);

	for (guard_unit& g : m_guard_units)
	{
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

		buz::debug_draw::line(world_3d, g.body.get_centre(), m_snake.get_character().get_centre(), { 1.f, 1.f, 0.f, 1.f });
		buz::debug_draw::sphere(world_3d, g.body.get_centre(), g.brain.get_hearing_radius(), { 1.f, 1.f, 0.f, 1.f });
		if(g.brain.get_state() == guard_state::alert){
			m_excalamtion.draw_3d(world_3d, m_camera.get_view_matrix(), g.body.get_overhead());
		}
		if(g.brain.get_state() == guard_state::suspicious){
			m_question.draw_3d(world_3d, m_camera.get_view_matrix(), g.body.get_overhead());
		}
	}

}

void scene_mission::on_render_screen(buz::engine&, buz::screen_renderer& screen)
{
	const buz::color text_color = { 1.0f, 1.0f, 1.0f, 0.8f };
	screen.draw_text(get_font(), "mission scene scene", { 16.0f, 16.0f }, 12.0f, text_color);

	radar::draw(screen, m_radar_data, m_world_2d);
	
	// buz::vec2 window_size = engine.get_window().get_size();
	// float char_size = 48;
	// for (guard_unit& g : m_guard_units)
	// {
	// 	if (g.brain.get_state() == guard_state::alert || g.brain.get_state() == guard_state::evasion)
	// 	{
	// 		// TODO: move them to a function draw_alert_mark
	// 		buz::vec3 point = g.body.get_centre();
	// 		point.y += g.body.get_size().y / 1.5f;
	// 		buz::vec4 spot_mark = m_camera.get_projx_matrix() * m_camera.get_view_matrix() * buz::vec4{ point, 1.f };
	// 		if (spot_mark.w <= 0)
	// 		{
	// 			continue;
	// 		}

	// 		spot_mark /= spot_mark.w;

	// 		buz::vec2 text_pos{ game_math::remap(spot_mark.x, -1.f, 1.f, 0.f, window_size.x) - char_size / 2.f,
	// 			game_math::remap(spot_mark.y, -1.f, 1.f, window_size.y, 0.f) };

	// 		if (g.brain.get_state() == guard_state::alert)
	// 		{
	// 			screen.draw_text(get_font(), "!", text_pos, char_size, { 1.f, 0.f, 0.f, 1.f });
	// 		}
	// 		else
	// 		{
	// 			screen.draw_text(get_font(), "$", text_pos, char_size, { 1.f, 0.f, 0.f, 1.f });
	// 		}
	// 	}
	// }
}
