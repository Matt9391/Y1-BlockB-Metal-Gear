#include "animator.h"
#include <cmath>
#include "math/game_math.h"

namespace
{
	// DONE: implement catmull spline
	
	//! start will be the one that gets edited and returned so it has to be copy
	/// @brief linear interpolation between 2 poses
	/// @param start_pose
	/// @param end_pose
	/// @param t value that represent how far into the interpolation
	/// @return result pose after interpolation
	std::vector<buz::node_transform> blend_pose(std::vector<buz::node_transform> start_pose, const std::vector<buz::node_transform>& end_pose, float t)
	{
		assert(start_pose.size() == end_pose.size() && "poses sizes mismatch");

		for (size_t i = 0; i < start_pose.size(); i++)
		{
			buz::node_transform& start_joint = start_pose[i];
			const buz::node_transform& end_joint = end_pose[i];

			start_joint.translation = glm::mix(start_joint.translation, end_joint.translation, t);
			start_joint.rotation = glm::slerp(start_joint.rotation, end_joint.rotation, t);
			start_joint.scale = glm::mix(start_joint.scale, end_joint.scale, t);
		}

		return start_pose;
	}

	std::vector<buz::node_transform> catmull_blend_pose(const std::vector<buz::node_transform>& previous_pose,std::vector<buz::node_transform> current_pose, const std::vector<buz::node_transform>& next_pose, const std::vector<buz::node_transform>& next_next_pose, float t)
	{
		assert(current_pose.size() == next_pose.size() && next_pose.size() == previous_pose.size() && previous_pose.size() == next_next_pose.size() &&
			"poses sizes mismatch"
		);

		for (size_t i = 0; i < current_pose.size(); i++)
		{
			buz::node_transform& current_joint = current_pose[i];
			const buz::node_transform& previous_joint = previous_pose[i];
			const buz::node_transform& next_joint = next_pose[i];
			const buz::node_transform& next_next_joint = next_next_pose[i];

			current_joint.translation = game_math::vec3_catmull_spline(previous_joint.translation, current_joint.translation, next_joint.translation, next_next_joint.translation, t);
			current_joint.rotation = game_math::quat_catmull_spline(previous_joint.rotation, current_joint.rotation, next_joint.rotation, next_next_joint.rotation, t);
			current_joint.scale = game_math::vec3_catmull_spline(previous_joint.scale, current_joint.scale, next_joint.scale, next_next_joint.scale, t);
		}

		return current_pose;
	}
}

animator::animator(const std::vector<buz::node_transform>& rest_pose)
	: m_clip{ nullptr }
	, m_previous_clip{ nullptr }
	, m_pose(rest_pose)
	, m_current_frame{ 0 }
	, m_clip_duration{ 0.0f }
	, m_elapsed_time{ 0.0f }
	, m_blend_animations(false)
	, m_blend_time_s(0.2f) //TODO? from settings
	, m_blend_elapsed_s(0.f)
{
}

void animator::set_pose(const std::vector<buz::node_transform>& new_pose)
{
	m_pose = new_pose;
}

void animator::set_animation(const buz::keyframe_clip* clip)
{
	assert(clip != nullptr && "selected clip does not exist");
	if (m_clip == clip)
	{
		return;
	}

	m_blend_from_pose = m_pose;
	m_clip = clip;
	m_current_frame = 0;
	m_elapsed_time = 0.f;
	m_blend_elapsed_s = 0.f;
	m_clip_duration = (m_clip->frames.size()) / m_clip->frames_per_second;

	m_blend_animations = true;
}

const std::vector<buz::node_transform>& animator::get_pose() const
{
	return m_pose;
}

void animator::play_animation(float dt_s)
{
	if (!m_clip)
	{
		return;
	}

	m_elapsed_time += dt_s;

	if(m_clip_duration == 0.f){
		m_elapsed_time = 0.f;
	}else{
		m_elapsed_time = std::fmod(m_elapsed_time, m_clip_duration);
	}

	m_current_frame = buz::clamp(int(m_elapsed_time * m_clip->frames_per_second), 0, int(m_clip->frames.size()) - 1);

	const float t = m_elapsed_time * m_clip->frames_per_second - m_current_frame;  // t = i.t - i
	


	int max_value = static_cast<int>(m_clip->frames.size());
	
	int previous_frame = game_math::wrap_index(m_current_frame - 1, max_value);
	int next_frame = game_math::wrap_index(m_current_frame + 1, max_value);
	int next_next_frame = game_math::wrap_index(m_current_frame + 2, max_value);
	
	
	if(m_blend_animations){
		m_blend_elapsed_s += dt_s;
		float w = m_blend_elapsed_s / m_blend_time_s;
		w = buz::clamp(w, 0.f,1.f);
		set_pose(blend_pose(m_blend_from_pose, m_clip->frames[m_current_frame], w)); // smooth animationnnn
		
		if(w >= 1.f){ m_blend_animations = false;}
	}else{

		set_pose(catmull_blend_pose(m_clip->frames[previous_frame], m_clip->frames[m_current_frame], m_clip->frames[next_frame], m_clip->frames[next_next_frame], t)); // smooth animationnnn
	}
	
	
	// set_pose(blend_pose(m_clip->frames[m_current_frame], m_clip->frames[next_frame], t)); // smooth animationnnn
		// set_pose(m_clip->frames[m_current_frame]);
}
