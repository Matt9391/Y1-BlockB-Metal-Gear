#include "billboard.h"
#include "renderer_3d/world_renderer_3d.h"
#include "core/math.h"
#include "core/log.h"

namespace {
    buz::mat4 compute_rotation(const buz::mat4& view_matrix) {
        buz::mat3 inverse_rot = buz::mat3(view_matrix);
        inverse_rot = buz::transpose(inverse_rot);

        buz::mat4 rot = buz::mat4(inverse_rot);
        return rot;
    }
}

billboard::billboard(const textured_model& textured_model)
	: m_textured_model(textured_model)
{
}

void billboard::draw_3d(buz::world_renderer_3d& world_3d, const buz::mat4& view_matrix, const buz::vec3& pos) const
{
	buz::mat4 root_m4 = glm::translate(glm::mat4(1.0f), pos);
	root_m4 *= compute_rotation(view_matrix);

	for (std::size_t i = 0; i < m_textured_model.model.nodes.size(); i++)
	{
		const buz::model_node& node = m_textured_model.model.nodes[i];
		const buz::node_transform& n = node.local_transform;
		buz::mat4 move = glm::translate(glm::mat4(1.0f), n.translation);
		buz::mat4 rotate = glm::mat4_cast(n.rotation);
		buz::mat4 scale = glm::scale(glm::mat4(1.0f), n.scale);
		buz::mat4 local_m4 = move * rotate * scale;

		if (node.shape == nullptr)
		{
			buz::log::info("[character] shape not found for {}", node.name);
			continue;
		}

		if (m_textured_model.textures[i])
		{
			world_3d.draw(*m_textured_model.model.nodes[i].shape, m_textured_model.model.nodes[i].look, *m_textured_model.textures[i], root_m4 * local_m4);
		}
		else
		{
			world_3d.draw(*m_textured_model.model.nodes[i].shape, m_textured_model.model.nodes[i].look, root_m4 * local_m4);
		}
	}
}
