#pragma once

#include "renderer_3d/model.h"

#include <vector>

class animator
{
public:
	animator(const std::vector<buz::node_transform>& rest_pose);
	~animator() = default;

    void set_animation(const buz::keyframe_clip* clip);
	const std::vector<buz::node_transform>& get_pose() const;

	void play_animation(float dt_s);
private:
	void set_pose(const std::vector<buz::node_transform>& new_pose);

	//raw since it only look and doesn't own
	const buz::keyframe_clip* m_clip;
	const buz::keyframe_clip* m_previous_clip;
	
	std::vector<buz::node_transform> m_pose;
	
	int m_current_frame;

    float m_clip_duration;
	float m_elapsed_time;

	bool m_blend_animations;
	float m_blend_time_s;
	float m_blend_elapsed_s;
	std::vector<buz::node_transform> m_blend_from_pose;
	
};
