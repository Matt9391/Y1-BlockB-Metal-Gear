#include "collision_world.h"
#include "collision_math.h"
#include <algorithm>

								//passed by value because it needs to become the owner and not have a reference
collision_world::collision_world(std::vector<collider::box> boxes, std::vector<collider::box> vertical_boxes, const float step_height_m)
	: m_boxes(std::move(boxes))
	, m_vertical_boxes(std::move(vertical_boxes))
	, m_step_height_m(step_height_m)
{
}

const std::vector<collider::box>& collision_world::get_boxes() const
{
	return m_boxes;
}

const std::vector<collider::box>& collision_world::get_vertical_boxes() const
{
	return m_vertical_boxes;
}

buz::vec3 collision_world::resolve_move(const collider::box& box, buz::vec3 displacement) const{
    return collision_math::resolve_boxes(box.centre, box.size, displacement, m_boxes, m_step_height_m);
}

bool collision_world::vector_intersect_boxes(buz::vec3 origin, buz::vec3 end) const
{
    return std::ranges::any_of(m_boxes, [&](const collider::box& b) {
        return collision_math::vector_intersect_box(origin, end, b);
    });
}

const collision_math::box_and_dir collision_world::get_box_intersecting_vector(const buz::vec3& centre, float vector_length) const{
	buz::vec3 fwd{centre + buz::vec3{0.f, 0.f, vector_length}};
	buz::vec3 bwd{centre - buz::vec3{0.f, 0.f, vector_length}};
	buz::vec3 right{centre + buz::vec3{vector_length, 0.f, 0.f}};
	buz::vec3 left{centre - buz::vec3{vector_length, 0.f, 0.f}};

	for(const collider::box& b : m_boxes){
		if(collision_math::vector_intersect_box(centre, fwd, b)){
			return collision_math::box_and_dir{
				b, utl::world_dir::pos_z
			};
		}
		if(collision_math::vector_intersect_box(centre, bwd, b)){
			return collision_math::box_and_dir{
				b, utl::world_dir::neg_z
			};
		}
		if(collision_math::vector_intersect_box(centre, left, b)){
			return collision_math::box_and_dir{
				b, utl::world_dir::neg_x
			};
		}
		if(collision_math::vector_intersect_box(centre, right, b)){
			return collision_math::box_and_dir{
				b, utl::world_dir::pos_x
			};
		}

	}
	return collision_math::box_and_dir{.b{.centre = {0.f, 0.f,0.f}, .size = {0.f, 0.f,0.f}}, .dir = utl::world_dir::null_dir};

}