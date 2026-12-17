#include "level.h"
#include "renderer_3d/mesh.h"
#include "renderer_3d/world_renderer_3d.h"
#include "renderer_3d/debug_draw.h"
#include "core/math.h"
#include "core/assert.h"
#include "core/aabb.h"
#include <algorithm>
#include "math/game_math.h"
#include "utils/utl.h"
#include "utils/colors.h"
namespace
{
	const std::string_view k_collision_node_name = "col_";
	const std::string_view k_collision_vertical_node_name = "col_crate";
	const std::string_view k_collision_vertical_2_node_name = "col_wall";
	const std::string_view k_path_node_name = "path_";
	const std::string_view k_snake_spawn_pos_name = "spawn_pos";
	const std::string_view k_elevator_trigger_pos_name = "trigger_elevator";
	const std::string_view k_elevator_floor_pos_name = "elevator_floor";
	const std::string_view k_camera_zone_name = "camera_zone";
	const std::string_view k_world_box_name = "world_box";
	const buz::vec3 k_path_point_size{ 0.1f, .1f, .1f };

	std::vector<collider::box> create_boxes(const buz::model& map_model)
	{
		std::vector<collider::box> boxes;
		for (const auto& node : map_model.nodes)
		{
			// DONE change "col_" with some k costant so you dont have 2 failure point in the code (here and draw)
			if (node.name.starts_with(k_collision_node_name))
			{
				boxes.emplace_back(utl::create_box(node));	
			}
		}

		return boxes;
	}

	std::vector<collider::box> create_vertical_boxes(const buz::model& map_model)
	{
		std::vector<collider::box> boxes;
		for (const auto& node : map_model.nodes)
		{
			// DONE change "col_" with some k costant so you dont have 2 failure point in the code (here and draw)
			if (node.name.starts_with(k_collision_vertical_node_name) || node.name.starts_with(k_collision_vertical_2_node_name))
			{
				boxes.emplace_back(utl::create_box(node));	
			}
		}

		return boxes;
	}
	
	std::vector<std::vector<buz::vec3>> create_paths(const buz::model& map_model)
	{
		std::vector<std::vector<buz::vec3>> paths;

		struct path_and_index
		{
			buz::vec3 point;
			size_t index;
		};

		std::vector<std::vector<path_and_index>> temp_paths;

		for (const auto& node : map_model.nodes)
		{
			if (node.name.starts_with(k_path_node_name))
			{
				buz::vec3 centre = node.local_transform.translation;

				std::string path_data = node.name.substr(k_path_node_name.size());

				const size_t divider = path_data.find('_');
				size_t guard_index = std::stoi(path_data.substr(0, divider));
				std::string path_point_str = path_data.substr(divider + 1);
				if (path_point_str.size() > 2) // No more than 99 path points
				{
					buz::fatal_error("something is wrong with the path_point of the guard index: {}. error caused by: {}", guard_index, path_point_str);
				}
				size_t path_point_index = std::stoi(path_point_str);

				if (temp_paths.size() <= guard_index)
				{
					temp_paths.resize(guard_index + 1);
				}

				temp_paths[guard_index].emplace_back(path_and_index{ centre, path_point_index });
			}
		}

		for (std::vector<path_and_index>& entry : temp_paths)
		{
			std::ranges::sort(entry, [](const path_and_index& a, const path_and_index& b) { return a.index < b.index; });
		}

		paths.resize(temp_paths.size());

		for (size_t i = 0; i < temp_paths.size(); i++)
		{
			for (path_and_index& entry : temp_paths[i])
			{
				paths[i].emplace_back(entry.point);
			}
		}

		return paths;
	}

	
	std::vector<buz::model_node> create_camera_zones(const buz::model& map_model){
		std::vector<buz::model_node> nodes;
			
		for (const auto& node : map_model.nodes)
		{
			// DONE change "col_" with some k costant so you dont have 2 failure point in the code (here and draw)
			if (node.name.starts_with(k_camera_zone_name))
			{
				nodes.emplace_back(node);
			}
		}

		return nodes;
	}
}

level::level(const textured_model& map, const float step_height_m)
	: m_map(map)
	, m_collision_world(std::move(create_boxes(m_map.model)),std::move(create_vertical_boxes(m_map.model)), step_height_m)
	, m_guard_paths(std::move(create_paths(m_map.model)))
	, m_snake_spawn_pos(get_node(k_snake_spawn_pos_name).local_transform.translation)
	, m_elevator_trigger_box(utl::create_box(get_node(k_elevator_trigger_pos_name)))
	, m_elevator_floor_box(utl::create_box(get_node(k_elevator_floor_pos_name)))
	, m_camera_zones(std::move(create_camera_zones(m_map.model)))
	, m_world_box(utl::create_box(get_node(k_world_box_name)))
	{
	for (const auto& node : m_map.model.nodes)
	{
		buz::mat4 move = glm::translate(glm::mat4(1.0f), node.local_transform.translation);
		buz::mat4 turn = glm::mat4_cast(node.local_transform.rotation);
		buz::mat4 grow = glm::scale(glm::mat4(1.0f), node.local_transform.scale);
		buz::mat4 local_m4 = move * turn * grow;
		m_local_m4s.push_back(local_m4);
	}

	for(const std::vector<buz::vec3>& v : m_guard_paths){
		for(const buz::vec3& p : v){
			m_path_points.push_back(p);			
		}
	}
}

const collision_world& level::get_collision_world() const
{
	return m_collision_world;
}

const std::vector<buz::vec3>& level::get_path(size_t guard_index) const
{
	assert(guard_index < m_guard_paths.size() && "[level] guard index is above paths size");

	return m_guard_paths[guard_index];
}


const std::vector<buz::vec3>& level::get_paths_points() const{
	return m_path_points;	
}

const std::vector<buz::model_node>& level::get_camera_zones() const{
	return m_camera_zones;
}

size_t level::get_guard_number() const
{
	return m_guard_paths.size();
}

const buz::vec3& level::get_snake_spawn_pos() const
{
	return m_snake_spawn_pos;
}
const collider::box& level::get_elevator_trigger_box() const
{
	return m_elevator_trigger_box;
}
const collider::box& level::get_elevator_floor_box() const
{
	return m_elevator_floor_box;
}

const buz::aabb level::get_aabb_world_box() const
{
	return buz::aabb{m_world_box.centre - m_world_box.size * 0.5f, m_world_box.centre + m_world_box.size * 0.5f};
}

void level::draw_3d(buz::world_renderer_3d& world_3d) const
{
	
	draw_map(world_3d);
	draw_debug_shapes(world_3d);
	
}

void level::draw_map(buz::world_renderer_3d& world_3d) const {
	for (size_t i = 0; i < m_map.model.nodes.size(); i++)
	{
		auto& node = m_map.model.nodes.at(i);
		auto& texture = m_map.textures[i];

		if (!node.shape)
		{
			continue;
		}

		if (texture)
		{
			world_3d.draw(*node.shape, node.look, *texture, m_local_m4s.at(i));
		}
		else
		{
			world_3d.draw(*node.shape, node.look, m_local_m4s.at(i));
		}
	}
}

void level::draw_debug_shapes(buz::world_renderer_3d& world_3d) const {
	const std::vector<collider::box>& boxes = m_collision_world.get_boxes();

	for (const collider::box& b : boxes)
	{

		buz::debug_draw::box(world_3d,
			buz::aabb_from_center_size(b.centre,
				b.size),
			utl::color::k_green);
	}

	for (const std::vector<buz::vec3>& path : m_guard_paths)
	{
		for (const buz::vec3& point : path)
		{
			buz::debug_draw::box(world_3d,
				buz::aabb_from_center_size(point,
					k_path_point_size),
				utl::color::k_red);
		}
	}

	for (const std::vector<buz::vec3>& path : m_guard_paths){
		
		const int points = int(path.size());
	for(int j = 0; j <= points; j++){
			
			const buz::vec3 previous_point = path[game_math::wrap_index(j - 1, points)];
			const buz::vec3 current_point = path[game_math::wrap_index(j, points)];
			const buz::vec3 next_point = path[game_math::wrap_index(j + 1, points)];
			const buz::vec3 next_next_point = path[game_math::wrap_index(j + 2, points)];
			
			
			buz::vec3 last_res = current_point;
			for(int f = 0; f <= 20; f++){
				float t = game_math::remap(float(f),0.f,20.f, 0.f, 1.f);
				buz::vec3 res = game_math::vec3_catmull_spline(previous_point, current_point, next_point, next_next_point, t);
				
				buz::debug_draw::line(world_3d,last_res, res, utl::color::k_red);
				
				last_res = res;
			}
		}
	}

	for(const buz::model_node& node : m_camera_zones){
		collider::box b = utl::create_box(node);
		buz::debug_draw::box(world_3d,buz::aabb_from_center_size(b.centre,b.size), utl::color::k_green);
	}

}
const buz::model_node& level::get_node(const std::string_view& name) const
{
	auto node = std::ranges::find(m_map.model.nodes, name, &buz::model_node::name);
	if (node == m_map.model.nodes.end())
	{
		buz::fatal_error("[level] you searched for a node name that was not found {}", name);
	}

	return *node;
}
