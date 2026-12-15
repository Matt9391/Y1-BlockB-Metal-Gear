#pragma once

#include "collision/collider.h"
#include <vector>

namespace collision_math{
    struct box_and_dir;
}


class collision_world{
public:
    collision_world(const std::vector<collider::box> boxes, const std::vector<collider::box> vertical_boxes, const float step_height_m);

    const std::vector<collider::box>& get_boxes() const;
    const std::vector<collider::box>& get_vertical_boxes() const;

    /// @brief interface to resolve a box based on its movement in the wolrd
    /// @param box 
    /// @param displacement 
    /// @return new centre of the box after collision resolution
    buz::vec3 resolve_move(const collider::box& box, buz::vec3 displacement) const;

    bool vector_intersect_boxes(buz::vec3 origin, buz::vec3 end) const;
    const collision_math::box_and_dir get_box_intersecting_vector(const buz::vec3& centre, float vector_length) const;
private:
    const std::vector<collider::box> m_boxes;
    const std::vector<collider::box> m_vertical_boxes;
    const float m_step_height_m;

};