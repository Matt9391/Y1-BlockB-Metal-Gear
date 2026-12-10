#pragma once
#include <string_view>
#include <vector>
#include "camera_data.h"
#include "core/math.h"
#include "collision/collider.h"
#include "renderer_3d/model.h"

class camera_director
{
public:
    camera_director(const std::vector<buz::model_node>& zones_camera, const std::vector<camera_data>& zones_camera_data);

    const camera_data& get_camera_zone_data(const collider::box& box) const;
private:
    std::string_view get_zone_name(const collider::box& box) const;
    const std::vector<buz::model_node>& m_zones_camera;
    const std::vector<camera_data>& m_zones_camera_data;
};
