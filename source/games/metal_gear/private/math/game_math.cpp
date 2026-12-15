#include "game_math.h"

#include "view_cone.h"

namespace game_math
{
	buz::vec3 flat_vector_to(const buz::vec3& from, const buz::vec3& to)
	{
		buz::vec3 from_to = to - from;
		from_to.y = 0;
		return from_to;
	}
	
	buz::vec3 vector_to(const buz::vec3& from, const buz::vec3& to)
	{
		buz::vec3 from_to = to - from;
		return from_to;
	}

	bool is_point_in_cone(const buz::vec3& apex, const buz::vec3& forward, const view_cone& cone, const buz::vec3& point)
	{
		buz::vec3 apex_to_point = flat_vector_to(apex, point);

		// distance test
		// DONE: store the dot product and avoid sqrt
		const float d_square = buz::dot(apex_to_point, apex_to_point);
		if ( d_square > (cone.view_distance_m * cone.view_distance_m))
			return false;

		// angle test
		if (d_square == 0.f)
			return true; // you're on the guard man
			
		float dot = buz::dot(forward, apex_to_point);

		if (dot < 0.f)
			return false;


		if (dot * dot < d_square * cone.cosine_half_angle * cone.cosine_half_angle)
        	return false;

    return true;
	}

	float remap(float value, float in_min, float in_max, float out_min, float out_max)
	{
		return out_min + (value - in_min) / (in_max - in_min) * (out_max - out_min);
	}

    buz::vec2 remap_2d(const buz::vec2& value,const buz::vec2 in_min,const buz::vec2 in_max,const buz::vec2 out_min,const buz::vec2 out_max){
		return buz::vec2{ out_min.x + (value.x - in_min.x) / (in_max.x - in_min.x) * (out_max.x - out_min.x),
						 out_min.y + (value.y - in_min.y) / (in_max.y - in_min.y) * (out_max.y - out_min.y)};
	}

	float flat_distance(const buz::vec3& a, const buz::vec3& b)
	{
		buz::vec3 from_to = flat_vector_to(a, b);

		return buz::length(from_to);
	}

	float flat_distance_square(const buz::vec3& a, const buz::vec3& b)
	{
		buz::vec3 from_to = flat_vector_to(a, b);
		return (from_to.x * from_to.x + from_to.z * from_to.z);
	}

	float distance(const buz::vec3& a, const buz::vec3& b)
	{
		buz::vec3 from_to = vector_to(a, b);

		return buz::length(from_to);
	}

	float distance_square(const buz::vec3& a, const buz::vec3& b)
	{
		buz::vec3 from_to = vector_to(a, b);
		return buz::dot(from_to, from_to);
	}

	buz::vec3 vec3_catmull_spline(const buz::vec3& p_0, const buz::vec3& p_1, const buz::vec3& p_2, const buz::vec3& p_3, float t)
	{
		buz::vec3 blended_vec;
		blended_vec.x = catmull_spline(p_0.x, p_1.x, p_2.x, p_3.x, t);
		blended_vec.y = catmull_spline(p_0.y, p_1.y, p_2.y, p_3.y, t);
		blended_vec.z = catmull_spline(p_0.z, p_1.z, p_2.z, p_3.z, t);
		return blended_vec;
	}

	buz::quat quat_catmull_spline(const buz::quat& p_0, const buz::quat& p_1, const buz::quat& p_2, const buz::quat& p_3, float t)
	{
        auto negate = [](buz::quat q) {
            return buz::quat{
                -q.w,
                -q.x,
                -q.y,
                -q.z
            };
        };

		buz::quat blended_quat(1,0,0,0);

        buz::quat new_p_0 = p_0;
        buz::quat new_p_2 = p_2;
        buz::quat new_p_3 = p_3;
        if(buz::dot(p_0, p_1) < 0) { new_p_0 = negate(p_0);}
        if(buz::dot(p_2, p_1) < 0) { new_p_2 = negate(p_2);}
        if(buz::dot(p_3, new_p_2) < 0) { new_p_3 = negate(p_3);}

		blended_quat.x = catmull_spline(new_p_0.x, p_1.x, new_p_2.x, new_p_3.x, t);
		blended_quat.y = catmull_spline(new_p_0.y, p_1.y, new_p_2.y, new_p_3.y, t);
		blended_quat.z = catmull_spline(new_p_0.z, p_1.z, new_p_2.z, new_p_3.z, t);
		blended_quat.w = catmull_spline(new_p_0.w, p_1.w, new_p_2.w, new_p_3.w, t);

        blended_quat = buz::normalize(blended_quat);

		return blended_quat;
	}

	float catmull_spline(const float& p_0, const float& p_1, const float& p_2, const float& p_3, float t)
	{
		// cat-mull rom formula from wikipedia
		/// https://en.wikipedia.org/wiki/Catmull–Rom_spline
		float result = 0.5f * (2 * p_1 + (-p_0 + p_2) * t + (2 * p_0 - 5 * p_1 + 4 * p_2 - p_3) * (t * t) + (-p_0 + 3 * p_1 - 3 * p_2 + p_3) * (t * t * t));
		return result;
	}

	int wrap_index(int index, int max_value)
	{
		if (index >= 0)
		{
			return index % max_value;
		}
		// index < 0
		index = max_value - (-index);

		return index % max_value;
	}
}
