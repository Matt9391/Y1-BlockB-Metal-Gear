#pragma once

#include "core/math.h"

namespace collider
{
    //TODO: if at the end of the project there arent other colliders rename to box

    /// @brief vec3 centre, vec3 size
    struct box{
        buz::vec3 centre;
        buz::vec3 size;
    };

    
} // namespace collider
