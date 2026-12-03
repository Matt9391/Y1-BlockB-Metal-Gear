#include "collision_math.h"
#include <cmath>
#include "core/log.h"
#include "math/game_math.h"


namespace collision_math{   
    bool collision_disabled = false;
    const float k_epsilon = 0.0001f;

    buz::vec3 aabb_overlap(buz::vec3 a_centre, buz::vec3 a_size, buz::vec3 b_centre, buz::vec3 b_size){

        buz::vec3 overlap{0.f, 0.f, 0.f};

        buz::vec3 a_half_size = a_size / 2.f;
        buz::vec3 b_half_size = b_size / 2.f;
        
        overlap.x = std::fmin(a_centre.x + a_half_size.x, b_centre.x + b_half_size.x ) - std::fmax(a_centre.x - a_half_size.x, b_centre.x - b_half_size.x ) ;
        overlap.y = std::fmin(a_centre.y + a_half_size.y, b_centre.y + b_half_size.y ) - std::fmax(a_centre.y - a_half_size.y, b_centre.y - b_half_size.y ) ;
        overlap.z = std::fmin(a_centre.z + a_half_size.z, b_centre.z + b_half_size.z ) - std::fmax(a_centre.z - a_half_size.z, b_centre.z - b_half_size.z ) ;

        return overlap;
    }

    bool aabb_is_overlapping(buz::vec3 overlap){
        return (overlap.x > k_epsilon && overlap.y > k_epsilon && overlap.z > k_epsilon);
    }

    buz::vec3 resolve_boxes(buz::vec3 centre, const buz::vec3 size, buz::vec3 displacement, const std::vector<collider::box>& boxes, const float step_height_m){
        if(collision_math::collision_disabled) {
            buz::log::info("collision disabled");
            displacement.y = 0;
            return {centre + displacement};
        }
        
        const buz::vec3 old_centre = centre;
        buz::vec3 lifted_centre = centre; 
        buz::vec3 plain_centre = centre; 

        //TODO: replace 0,2 with axis::x, axis::z
        plain_centre = resolve_single_axis_over_boxes(0, plain_centre, size, displacement,boxes); //new x moved centre
        const float got_x = plain_centre.x;
        plain_centre = resolve_single_axis_over_boxes(2, plain_centre, size, displacement,boxes); //new z moved centre
        const float got_z = plain_centre.z;
        plain_centre = resolve_single_axis_over_boxes(1, plain_centre, size, displacement,boxes); //new y moved centre

        if(std::abs((got_x - old_centre.x) - displacement.x) > k_epsilon || std::abs((got_z - old_centre.z) - displacement.z) > k_epsilon){
            lifted_centre.y += step_height_m;
        }else{
            return plain_centre;
        }

        lifted_centre = resolve_single_axis_over_boxes(0, lifted_centre, size, displacement,boxes); //new x moved centre
        lifted_centre = resolve_single_axis_over_boxes(2, lifted_centre, size, displacement,boxes); //new z moved centre
        lifted_centre = resolve_single_axis_over_boxes(1, lifted_centre, size, -buz::vec3{0.f, step_height_m, 0.f}, boxes); //new z moved centre

        float flat_d = game_math::flat_distance(old_centre,lifted_centre);
        if(flat_d > game_math::flat_distance(old_centre,plain_centre)+ k_epsilon){
            return lifted_centre;
        }

        return plain_centre; //new centre 

    }

    buz::vec3 resolve_single_axis_over_boxes(int axis_index, buz::vec3 centre, buz::vec3 size, buz::vec3 displacement, const std::vector<collider::box>& boxes){
        assert((axis_index > - 1 && axis_index < 3) && "[collision.cpp] wrong axis indexed for collision resolution");

        if(displacement[axis_index] == 0) return centre;

        buz::vec3 half_size = size / 2.f;

        
        int sign = displacement[axis_index] < 0 ? -1 : 1;
        for(const collider::box& b : boxes){
            buz::vec3 centre_moved = centre;
            centre_moved[axis_index] += displacement[axis_index]; 
            buz::vec3 overlap = aabb_overlap(centre_moved, size, b.centre, b.size);
            buz::vec3 b_half_size = b.size / 2.f;
            if(aabb_is_overlapping(overlap)){
                
                displacement[axis_index] = 0;
                centre[axis_index] = b.centre[axis_index] - ((b_half_size[axis_index] + half_size[axis_index]) * sign);               
                
            }
        }

        centre[axis_index] += displacement[axis_index];

        return centre;
    }

}