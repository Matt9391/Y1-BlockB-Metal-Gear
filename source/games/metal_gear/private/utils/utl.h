#pragma once
#include "core/math.h"

namespace collider{
    struct box;
}

namespace buz
{
    
    struct model_node;
    
} // namespace buz
namespace utl
{
    collider::box create_box(const buz::model_node& node);

    buz::vec2 from_3d_to_2d(const buz::vec3& v);

    enum class axis{
        x,
        y,
        z
    };

    enum class world_dir{
        pos_z,
        neg_z,
        pos_x,
        neg_x,
        null_dir
    };
} // namespace utl
