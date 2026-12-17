#include "utl.h"
#include "collision/collider.h"
#include "renderer_3d/model.h"
#include "renderer_3d/mesh.h"

namespace utl
{
	collider::box create_box(const buz::model_node& node)
	{
		buz::vec3 centre;
		buz::vec3 size;
		if (node.shape)
		{
			centre = node.shape->get_bounds().center() + node.local_transform.translation;
			size = node.shape->get_bounds().size() * node.local_transform.scale;
		}
		else
		{
			centre = node.local_transform.translation;
			size = 2.f * node.local_transform.scale;
		}

		return collider::box{ centre, size };
	}

	buz::vec2 from_3d_to_2d(const buz::vec3& v)
	{
		return buz::vec2{ v.x, v.z };
	}
} // namespace utl
