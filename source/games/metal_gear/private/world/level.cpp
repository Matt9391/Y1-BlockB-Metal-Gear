#include "level.h"
#include "renderer_3d/mesh.h"
#include "renderer_3d/world_renderer_3d.h"
#include "renderer_3d/debug_draw.h"
#include "core/math.h"
#include "core/assert.h"
#include <algorithm>

namespace
{
	const std::string_view k_collision_node_name = "col_";
	const std::string_view k_path_node_name = "path_";
	const std::string_view k_snake_spawn_pos_name = "spawn_pos";
	const std::string_view k_elevator_trigger_pos_name = "trigger_elevator";
	const buz::vec3 k_path_point_size{ 0.1f, .1f, .1f };
	const buz::color k_path_point_color = { 1.f, 0.0f, 0.0f, 1.0f };
	const buz::color k_collider_color = { 0.2f, 1.0f, 0.2f, 1.0f };

	std::vector<collider::box> create_boxes(const buz::model& map_model)
	{
		std::vector<collider::box> boxes;
		for (const auto& node : map_model.nodes)
		{
			// DONE change "col_" with some k costant so you dont have 2 failure point in the code (here and draw)
			if (node.name.starts_with(k_collision_node_name))
			{
				buz::vec3 centre;
				buz::vec3 size;
				if(node.shape){

					centre = node.shape->get_bounds().center() + node.local_transform.translation;
					size = node.shape->get_bounds().size() * node.local_transform.scale;
				}else{
					centre = node.local_transform.translation;
					size = 2.f * node.local_transform.scale;
				}

				boxes.emplace_back(collider::box{ centre, size });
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
			int index;
		};

		std::vector<std::vector<path_and_index>> temp_paths;

		for (const auto& node : map_model.nodes)
		{
			if (node.name.starts_with(k_path_node_name))
			{
				buz::vec3 centre = node.local_transform.translation;

				std::string path_data = node.name.substr(k_path_node_name.size());

				std::size_t divider = path_data.find('_');
				int guard_index = std::stoi(path_data.substr(0, divider));
				std::string path_point_str = path_data.substr(divider + 1);
				if (path_point_str.size() > 2)
				{
					buz::fatal_error("something is wrong with the path_point of the guard index: {}. error caused by: {}", guard_index, path_point_str);
				}
				int path_point_index = std::stoi(path_point_str);

				if (temp_paths.size() <= guard_index)
				{
					temp_paths.resize(guard_index + 1);
				}

				temp_paths[guard_index].emplace_back(path_and_index{ centre, path_point_index });
			}
		}

		for (size_t i = 0; i < temp_paths.size(); i++)
		{
			std::ranges::sort(temp_paths[i], [](const path_and_index& a, const path_and_index& b) { return a.index < b.index; });
		}

		paths.resize(temp_paths.size());

		for (size_t i = 0; i < temp_paths.size(); i++)
		{
			for (size_t j = 0; j < temp_paths[i].size(); j++)
			{
				paths[i].emplace_back(temp_paths[i][j].point);
			}
		}

		return paths;
	}
}

level::level(const textured_model& map, const float step_height_m)
	: m_map(map)
	, m_collision_world(create_boxes(m_map.model), step_height_m)
	, m_guard_paths(create_paths(m_map.model))
	, m_snake_spawn_pos(get_node(k_snake_spawn_pos_name).local_transform.translation)
	, m_elevator_trigger_pos(get_node(k_elevator_trigger_pos_name).local_transform.translation)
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

const std::vector<buz::vec3>& level::get_path(int guard_index) const
{
	assert(guard_index < m_guard_paths.size() && "[level] guard index is above paths size");

	return m_guard_paths[guard_index];
}


const std::vector<buz::vec3>& level::get_paths_points() const{
	return m_path_points;	
}

int level::get_guard_number() const
{
	return static_cast<int>(m_guard_paths.size());
}

const buz::vec3& level::get_snake_spawn_pos() const
{
	return m_snake_spawn_pos;
}
const buz::vec3& level::get_elevator_trigger_pos() const
{
	return m_elevator_trigger_pos;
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

	for (size_t i = 0; i < boxes.size(); i++)
	{
		buz::debug_draw::box(world_3d,
			buz::aabb_from_center_size(boxes[i].centre,
				boxes[i].size),
			k_collider_color);
	}

	for (size_t i = 0; i < m_guard_paths.size(); i++)
	{
		for (size_t j = 0; j < m_guard_paths[i].size(); j++)
		{
			buz::debug_draw::box(world_3d,
				buz::aabb_from_center_size(m_guard_paths[i][j],
					k_path_point_size),
				k_path_point_color);
		}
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
