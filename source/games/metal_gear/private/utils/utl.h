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
} // namespace utl
