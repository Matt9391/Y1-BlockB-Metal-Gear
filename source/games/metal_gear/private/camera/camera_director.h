#pragma once
#include <string_view>
#include <vector>
#include "camera_data.h"
#include "core/math.h"
#include "collision/collider.h"
#include "renderer_3d/model.h"

namespace collision_math{
    struct box_and_dir;
}

class camera_director
{
public:

    camera_director(const std::vector<buz::model_node>& zones_camera, const std::vector<camera_data>& zones_camera_data, const std::vector<camera_data>& lean_camera_data);
    const camera_data& get_camera_data(const collider::box& box,const collision_math::box_and_dir& bd) const;
private:
    const camera_data& get_camera_zone_data(const collider::box& box) const;
    std::string_view get_zone_name(const collider::box& box) const;
    const size_t get_index_lean_camera(const buz::vec3& char_centre, const collision_math::box_and_dir& bd) const;
    const camera_data& get_camera_lean_data(const std::string_view& name) const;
    const std::vector<buz::model_node>& m_zones_camera;
    const std::vector<camera_data>& m_zones_camera_data;
    const std::vector<camera_data>& m_lean_camera_data;
    std::vector<std::string> m_camera_lean_names;
};
