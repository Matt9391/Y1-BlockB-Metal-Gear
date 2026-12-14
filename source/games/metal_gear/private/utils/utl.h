#pragma once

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
