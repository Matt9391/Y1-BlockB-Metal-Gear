#include "camera_director.h"
#include "collision/collision_math.h"
#include "renderer_3d/mesh.h" //needed for the .shape
#include "core/assert.h"

namespace
{
	collider::box create_box(const buz::model_node& node) // TODO THIS needs to be moved in a shared namespace since its currently duplicated in level
	{
		buz::vec3 centre;
		buz::vec3 size;
		if (node.shape)
		{
			centre = node.shape->get_bounds().center() + node.local_transform.translation;
			size = node.shape->get_bounds().size() * node.local_transform.scale;
		}
		else
		{
			centre = node.local_transform.translation;
			size = 2.f * node.local_transform.scale;
		}

		return collider::box{ centre, size };
	}
};

camera_director::camera_director(const std::vector<buz::model_node>& zones_camera, const std::vector<camera_data>& zones_camera_data)
	: m_zones_camera(zones_camera)
    , m_zones_camera_data(zones_camera_data)
{
}

const camera_data& camera_director::get_camera_zone_data(const collider::box& box) const{
        std::string_view zone_name = get_zone_name(box);

    	for (size_t i = 0; i < m_zones_camera_data.size(); i++)
        {   
            const camera_data& data{m_zones_camera_data[i]};
            if(zone_name == data.name){
                return data;
            }
        }
    
        // buz::fatal_error("[camera_director] impossible to find a camera_data for the zone {} or zone not found", zone_name);
        
        return m_zones_camera_data[0];
}

std::string_view camera_director::get_zone_name(const collider::box& box) const
{
	for (size_t i = 0; i < m_zones_camera.size(); i++)
	{
		const buz::model_node& zone{ m_zones_camera[i] };
		collider::box node_box = create_box(zone);
		buz::vec3 overlap = collision_math::aabb_overlap(node_box.centre, node_box.size, box.centre, box.size);
		if (collision_math::aabb_is_overlapping(overlap))
		{
			return zone.name;
		}
	}
	return "NOT-FOUND";
}
