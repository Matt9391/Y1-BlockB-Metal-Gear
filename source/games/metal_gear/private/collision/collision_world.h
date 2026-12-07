#pragma once

#include "collision/collider.h"
#include <vector>


class collision_world{
public:
    collision_world(const std::vector<collider::box> boxes, const float step_height_m);

    const std::vector<collider::box>& get_boxes() const;

    /// @brief interface to resolve a box based on its movement in the wolrd
    /// @param box 
    /// @param displacement 
    /// @return new centre of the box after collision resolution
    buz::vec3 resolve_move(const collider::box& box, buz::vec3 displacement) const;

    bool vector_intersect_boxes(buz::vec3 origin, buz::vec3 end) const;
private:
    const std::vector<collider::box> m_boxes;
    const float m_step_height_m;

};