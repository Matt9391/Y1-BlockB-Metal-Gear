#include "collision_world.h"
#include "collision_math.h"

								//passed by value because it needs to become the owner and not have a reference
collision_world::collision_world(const std::vector<collider::box> boxes, const float step_height_m)
	: m_boxes(boxes)
	, m_step_height_m(step_height_m)
{
}

const std::vector<collider::box>& collision_world::get_boxes() const
{
	return m_boxes;
}

buz::vec3 collision_world::resolve_move(const collider::box& box, buz::vec3 displacement) const{
    return collision_math::resolve_boxes(box.centre, box.size, displacement, m_boxes, m_step_height_m);
}

bool collision_world::vector_intersect_boxes(buz::vec3 origin, buz::vec3 end) const{
	for(const collider::box& b : m_boxes){
		if(collision_math::vector_intersect_box(origin, end, b))
			return false;
	}
	return true;
}