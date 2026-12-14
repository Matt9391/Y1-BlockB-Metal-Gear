#pragma once
#include "textured_model.h"

namespace buz{
    class world_renderer_3d;
}

class billboard{
public:
    billboard(const textured_model& textured_model);
    void draw_3d(buz::world_renderer_3d& world_3d, const buz::mat4& view_matrix, const buz::vec3& pos) const;
private:
    const textured_model& m_textured_model;
};  