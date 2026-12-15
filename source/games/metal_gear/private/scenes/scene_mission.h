#pragma once
#include "scene.h"
#include "camera/camera.h"
#include "characters/snake.h"
#include "characters/guard_unit.h"
#include "world/level.h"
#include "math/view_cone.h"
#include "audio/audio_player.h"
#include "camera/camera_director.h"
#include "assets/billboard.h"
#include "world/world_2d.h"
#include "radar/radar.h"

class game_settings;


class scene_mission : public scene
{
public:
	scene_mission(buz::engine& engine, scene_type this_scene, scene_type next_scene, asset_cache& asset_cache_, audio_player& audio_player_, const game_settings& settings);
	~scene_mission() = default;
	//----------------------------------------------------------
	/// update logic
	void on_update(buz::engine& engine, float delta_seconds) override;

	/// draw object in the world
	void on_render_world(buz::engine& engine, buz::world_renderer_3d& world_3d) override;

	/// draws the HUD on top.
	void on_render_screen(buz::engine& engine, buz::screen_renderer& screen) override;

private:
	camera m_camera;
	level m_level;
	snake m_snake;
	std::vector<guard_unit> m_guard_units;
	camera_director m_camera_director;

	//TODO: move outside the class
	view_cone m_view_cone;
	

	float m_elevator_call_time_elasped_s;
	const float m_elevator_call_time_s;
	bool m_elevator_called;
	bool m_elevator_arrived;

	audio_player& m_audio_player;

	billboard m_excalamtion;
	billboard m_question;

	world_2d m_world_2d;

	radar::radar_data m_radar_data;
};