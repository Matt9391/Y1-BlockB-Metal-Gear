#pragma once

#include "renderer_3d/model.h"

namespace buz{
	class texture;
}

#include <vector>
#include <memory>

struct textured_model{
	buz::model model;
	std::vector<const buz::texture*> textures;
};
