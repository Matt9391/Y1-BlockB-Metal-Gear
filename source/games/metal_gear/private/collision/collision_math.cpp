#include "collision_math.h"
#include <cmath>
#include "core/log.h"
#include "math/game_math.h"
#include "utils/utl.h"
#include <algorithm>

namespace collision_math{   
    bool collision_disabled = false;
    const float k_epsilon = 0.0001f;

    //TODO: pass by const reference 
    buz::vec3 aabb_overlap(const buz::vec3& a_centre, const buz::vec3& a_size, const buz::vec3& b_centre, const buz::vec3& b_size){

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

    bool aabb_is_overlapping(const buz::vec3& a_centre, const buz::vec3& a_size, const buz::vec3& b_centre, const buz::vec3& b_size){
        buz::vec3 overlap = aabb_overlap(a_centre, a_size, b_centre, b_size);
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

        //DONE: replace 0,2 with axis::x, axis::z
        plain_centre = resolve_single_axis_over_boxes(static_cast<int>(utl::axis::x), plain_centre, size, displacement,boxes); //new x moved centre
        const float got_x = plain_centre.x;
        plain_centre = resolve_single_axis_over_boxes(static_cast<int>(utl::axis::z), plain_centre, size, displacement,boxes); //new z moved centre
        const float got_z = plain_centre.z;
        plain_centre = resolve_single_axis_over_boxes(static_cast<int>(utl::axis::y), plain_centre, size, displacement,boxes); //new y moved centre

        if(std::abs((got_x - old_centre.x) - displacement.x) > k_epsilon || std::abs((got_z - old_centre.z) - displacement.z) > k_epsilon){
            lifted_centre.y += step_height_m;
        }else{
            return plain_centre;
        }

        lifted_centre = resolve_single_axis_over_boxes(static_cast<int>(utl::axis::x), lifted_centre, size, displacement,boxes); //new x moved centre
        lifted_centre = resolve_single_axis_over_boxes(static_cast<int>(utl::axis::z), lifted_centre, size, displacement,boxes); //new z moved centre
        lifted_centre = resolve_single_axis_over_boxes(static_cast<int>(utl::axis::y), lifted_centre, size, -buz::vec3{0.f, step_height_m, 0.f}, boxes); //new z moved centre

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
    
//DONE:  make them near_far_plane_planes maybe
    struct near_far_plane{
        float near_plane{0.f};
        float far_plane{0.f};
    };

    near_far_plane get_near_far_plane_per_axis(int axis,buz::vec3 origin, buz::vec3 end, const collider::box& box){
            float divisor = (end[axis] - origin[axis]);

            near_far_plane nf;
            if(divisor != 0.f){
                nf.near_plane = ((box.centre[axis] - box.size[axis] * 0.5f) - origin[axis]) / divisor; 
                nf.far_plane =  ((box.centre[axis] + box.size[axis] * 0.5f) - origin[axis]) / divisor; 
            }else{
                nf.near_plane = -1e+10;
                nf.far_plane = 1e+10;
                
                if(origin[axis] < (box.centre[axis] - box.size[axis] * 0.5f) || origin[axis] > (box.centre[axis] + box.size[axis] * 0.5f)) 
                {
                    nf.near_plane = NAN;
                    nf.far_plane = NAN;
                }
            }   

            return nf;
        }

    bool vector_intersect_box(buz::vec3 origin, buz::vec3 end, const collider::box& box){        

        near_far_plane nf_x = get_near_far_plane_per_axis(0, origin, end, box);
        if(std::isnan(nf_x.near_plane)) return false;
        near_far_plane nf_y = get_near_far_plane_per_axis(1, origin, end, box);
        if(std::isnan(nf_y.near_plane)) return false;
        near_far_plane nf_z = get_near_far_plane_per_axis(2, origin, end, box);
        if(std::isnan(nf_z.near_plane)) return false;

        const float entry_x = std::min(nf_x.near_plane, nf_x.far_plane);
        const float exit_x  = std::max(nf_x.near_plane, nf_x.far_plane);
        const float entry_y = std::min(nf_y.near_plane, nf_y.far_plane);
        const float exit_y  = std::max(nf_y.near_plane, nf_y.far_plane);
        const float entry_z = std::min(nf_z.near_plane, nf_z.far_plane);
        const float exit_z  = std::max(nf_z.near_plane, nf_z.far_plane);

        float min_range = std::max({entry_x, entry_y, entry_z});
        float max_range = std::min({exit_x, exit_y, exit_z});

        if(max_range < 0 || min_range > 1)
            return false;

        return min_range < max_range;
    }

    
    
}