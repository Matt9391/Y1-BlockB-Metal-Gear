#pragma once
#include "core/math.h"

struct view_cone;

namespace game_math
{
    /// @brief return a y-flattened vector that points from start to end
    /// @param from start
    /// @param to end
    /// @return to - from, with y=0 
    buz::vec3 flat_vector_to(const buz::vec3& from, const buz::vec3& to); 

    /// @brief return a vector that points from start to end
    /// @param from start
    /// @param to end
    /// @return to - from, with y=0 
    buz::vec3 vector_to(const buz::vec3& from, const buz::vec3& to); 

    /// @brief check if a point is inside a view cone
    /// @param apex apex of the view cone, where it starts
    /// @param forward which direction is the forward of the view cone starting from its `apex`
    /// @param cone cone struct that holds `view_distance_m`, `cone_full_angle_deg` and `cosine_half_angle`
    /// @param point point against the cone is checked
    /// @return return wheter the point is in or out the cone
    bool is_point_in_cone(const buz::vec3& apex, const buz::vec3& forward, const view_cone& cone, const buz::vec3& point);

    /// @brief remap a value from a min/max to another min/max
    /// @param value value to map
    /// @param in_min starting min
    /// @param in_max starting max
    /// @param out_min ending min
    /// @param out_max ending max
    /// @return flaot return mapped value
    float remap(float value,float in_min,float in_max,float out_min,float out_max);

    /// @brief remap a 2d vector from a min/max to another min/max
    /// @param value vector to map
    /// @param in_min starting min
    /// @param in_max starting max
    /// @param out_min ending min
    /// @param out_max ending max
    /// @return vec2 return mapped value
    buz::vec2 remap_2d(const buz::vec2& value,const buz::vec2 in_min,const buz::vec2 in_max,const buz::vec2 out_min,const buz::vec2 out_max);

    /// @brief return the distance from a to b after zeroing the y difference 
    /// @param a buz::vec3
    /// @param b buz::vec3
    /// @return  float value of the distance
    float flat_distance(const buz::vec3& a, const buz::vec3& b);
    /// @brief return the distance squared from a to b after zeroing the y difference 
    /// @param a buz::vec3
    /// @param b buz::vec3
    /// @return  float value of the distance square
    float flat_distance_square(const buz::vec3& a, const buz::vec3& b);
    
    /// @brief return the distance from a to b 
    /// @param a buz::vec3
    /// @param b buz::vec3
    /// @return  float value of the distance
    float distance(const buz::vec3& a, const buz::vec3& b);
    /// @brief return the distance squared from a to b 
    /// @param a buz::vec3
    /// @param b buz::vec3
    /// @return  float value of the distance square
    float distance_square(const buz::vec3& a, const buz::vec3& b);


    buz::vec3 vec3_catmull_spline(const buz::vec3& p_0,const buz::vec3& p_1,const buz::vec3& p_2,const buz::vec3& p_3, float t);
    buz::quat quat_catmull_spline(const buz::quat& p_0,const buz::quat& p_1,const buz::quat& p_2,const buz::quat& p_3, float t);
    float catmull_spline(const float& p_0,const float& p_1,const float& p_2,const float& p_3, float t);

    int wrap_index(int index, int max_value);
} // namespace game_math
