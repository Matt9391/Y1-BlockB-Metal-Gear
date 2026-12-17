#include "camera_director.h"
#include "collision/collision_math.h"
#include "renderer_3d/mesh.h" //needed for the .shape
#include "core/assert.h"
#include "utils/utl.h"

namespace
{
	const size_t get_index_lean_camera(const buz::vec3& char_centre, const collision_math::box_and_dir& bd)
	{
		switch (bd.dir)
		{
		case utl::world_dir::neg_x:
		case utl::world_dir::pos_x:
		{
			const collider::box& b = bd.b;
			float left_d = std::fabs((b.centre.z + b.size.z * 0.5f) - char_centre.z);
			float right_d = std::fabs((b.centre.z - b.size.z * 0.5f) - char_centre.z);
			if (right_d < left_d)
			{
				return static_cast<size_t>(bd.dir) * 2 + 1;
			}
			else
			{
				return static_cast<size_t>(bd.dir) * 2;
			}
		}
		break;
		case utl::world_dir::neg_z:
		case utl::world_dir::pos_z:
		{
			const collider::box& b = bd.b;
			float left_d = std::fabs((b.centre.x + b.size.x * 0.5f) - char_centre.x);
			float right_d = std::fabs((b.centre.x - b.size.x * 0.5f) - char_centre.x);
			if (right_d < left_d)
			{
				return static_cast<size_t>(bd.dir) * 2 + 1;
			}
			else
			{
				return static_cast<size_t>(bd.dir) * 2;
			}
		}
		break;

		case utl::world_dir::null_dir:
			buz::fatal_error("[camera_director] tried to compute leaning on a null direction");
		}
		buz::fatal_error("[camera_director] tried to compute leaning on a null direction");
	}
}

camera_director::camera_director(const std::vector<buz::model_node>& zones_camera, const std::vector<camera_data>& zones_camera_data, const std::vector<camera_data>& lean_camera_data)
	: m_zones_camera(zones_camera)
	, m_zones_camera_data(zones_camera_data)
	, m_lean_camera_data(lean_camera_data)
{
	m_camera_lean_names.emplace_back("z_pos_lean_left_edge");
	m_camera_lean_names.emplace_back("z_pos_lean_right_edge");
	m_camera_lean_names.emplace_back("z_neg_lean_left_edge");
	m_camera_lean_names.emplace_back("z_neg_lean_right_edge");

	m_camera_lean_names.emplace_back("x_pos_lean_left_edge");
	m_camera_lean_names.emplace_back("x_pos_lean_right_edge");
	m_camera_lean_names.emplace_back("x_neg_lean_left_edge");
	m_camera_lean_names.emplace_back("x_neg_lean_right_edge");
}

const camera_data& camera_director::get_camera_data(const collider::box& box, const collision_math::box_and_dir& bd) const
{
	if (bd.dir == utl::world_dir::null_dir)
	{
		return get_camera_zone_data(box);
	}

	const size_t index = get_index_lean_camera(box.centre, bd);
	return get_camera_lean_data(m_camera_lean_names[index]);
}

const camera_data& camera_director::get_camera_lean_data(const std::string_view& name) const
{
	for (const camera_data& data : m_lean_camera_data)
	{
		if (name == data.name)
		{
			return data;
		}
	}

	buz::fatal_error("[camera_director] asked for a lean camera data that does not exist in the vector: {}", name);
}

const camera_data& camera_director::get_camera_zone_data(const collider::box& box) const
{
	std::string_view zone_name = get_zone_name(box);

	for (const camera_data& data : m_zones_camera_data)
	{
		if (zone_name == data.name)
		{
			return data;
		}
	}

	// buz::fatal_error("[camera_director] impossible to find a camera_data for the zone {} or zone not found", zone_name);

	return m_zones_camera_data[0];
}

std::string_view camera_director::get_zone_name(const collider::box& box) const
{
	for (const buz::model_node& zone : m_zones_camera)
	{
		collider::box node_box = utl::create_box(zone);
		buz::vec3 overlap = collision_math::aabb_overlap(node_box.centre, node_box.size, box.centre, box.size);
		if (collision_math::aabb_is_overlapping(overlap))
		{
			return zone.name;
		}
	}
	return "NOT-FOUND";
}
