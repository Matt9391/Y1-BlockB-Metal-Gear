#include "game_math.h"

#include "view_cone.h"

namespace game_math
{
    buz::vec3 flat_vector_to(const buz::vec3& from, const buz::vec3& to) {
        buz::vec3 from_to = to - from;
        from_to.y = 0;
        return from_to;
    }

    bool is_point_in_cone(const buz::vec3& apex, const buz::vec3& forward, const view_cone& cone, const buz::vec3& point){
        buz::vec3 apex_to_point = flat_vector_to(apex, point);
        
        //distance test
        //TODO: store the dot product
        if(buz::dot(apex_to_point, apex_to_point) > (cone.view_distance_m * cone.view_distance_m))
            return false;

        //angle test
        float length = buz::length(apex_to_point);
        if(length == 0.f)
            return true; //you're on the guard man

        if(buz::dot(forward, apex_to_point) / length < cone.cosine_half_angle)
            return false;

        return true;
    }

    float remap(float value,float in_min,float in_max,float out_min,float out_max){
        return out_min + (value - in_min) / (in_max - in_min) * (out_max - out_min);
    }

    
    float flat_distance(const buz::vec3& a, const buz::vec3& b){
        buz::vec3 from_to = flat_vector_to(a,b);
        
        return buz::length(from_to);
    }
    // float distance_square(const buz::vec3& a, const buz::vec3& b){
    //     buz::vec3 from_to = flat_vector_to(a,b);
    //     return (from_to.x * from_to.x + from_to.y * from_to.y + from_to.z * from_to.z);
    // }

} 