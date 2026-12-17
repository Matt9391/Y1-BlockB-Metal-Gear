#pragma once

#include <vector>
#include "core/math.h"
#include "collider.h"
#include "utils/utl.h"

namespace collision_math{
    extern bool collision_disabled; //to remove

    struct box_and_dir{
        collider::box b;
        utl::world_dir dir;
    };


    /// @brief computes the AABB overlap on 2 boxes
    /// @param a_centre 
    /// @param a_size 
    /// @param b_centre 
    /// @param b_size 
    /// @return a vec3 of the overlap on each axis 
    buz::vec3 aabb_overlap(const buz::vec3& a_centre, const buz::vec3& a_size, const buz::vec3& b_centre, const buz::vec3& b_size);
        
    /// @brief check if the aabb_overlap return overlapping values or not
    /// @param overlap result of the aabb_overlap function
    /// @return bool true=overlap, false=no overlap
    bool aabb_is_overlapping(buz::vec3 overlap);
    bool aabb_is_overlapping(const buz::vec3& a_centre, const buz::vec3& a_size, const buz::vec3& b_centre, const buz::vec3& b_size);
    

    /// @brief resolve collision between one box(centre, size) its direction and the solid blocks
    /// @param centre centre of the moved box
    /// @param size size of the moved box
    /// @param displacement direction * speed of the moved box
    /// @param boxes solid blocks vector
    /// @return return the new centre of the moved box
    buz::vec3 resolve_boxes(buz::vec3 centre, 
                            const buz::vec3 size, 
                            buz::vec3 displacement,  
                            const std::vector<collider::box>& boxes,
                            const float step_height_m);
    
    /// @brief resolve collision between one box(centre, size) its direction and solid boxes on one single axis
    /// @param axis_index [x,y,z] = [0,1,2]
    /// @param centre centre of the moved box
    /// @param size size of the moved box
    /// @param displacement direction * speed of the moved box
    /// @param boxes  solid blocks vector
    /// @return return the new centre modified only on the `axis_index`
    buz::vec3 resolve_single_axis_over_boxes(int axis_index, buz::vec3 centre, buz::vec3 size, buz::vec3 displacement, const std::vector<collider::box>& boxes);

    
    bool vector_intersect_box(buz::vec3 origin, buz::vec3 end, const collider::box& box);
    
}