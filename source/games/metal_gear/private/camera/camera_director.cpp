#include "camera_director.h"
#include "collision/collision_math.h"
#include "renderer_3d/mesh.h" //needed for the .shape
#include "core/assert.h"
#include "utils/utl.h"

camera_director::camera_director(const std::vector<buz::model_node>& zones_camera, const std::vector<camera_data>& zones_camera_data)
	: m_zones_camera(zones_camera)
    , m_zones_camera_data(zones_camera_data)
{
}

const camera_data& camera_director::get_camera_zone_data(const collider::box& box) const{
        std::string_view zone_name = get_zone_name(box);

    	for (const camera_data& data : m_zones_camera_data)
        {   
            if(zone_name == data.name){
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
