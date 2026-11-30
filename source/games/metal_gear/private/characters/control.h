#pragma once

#include "core/math.h"

namespace buz{
    class input;
}

namespace player_control{
    /// @brief given player input and camera axis computes a normalized direction from it 
    /// @param input class that can check for key pressed
    /// @param forward camera forward vector
    /// @param right comera right vector
    /// @return buz::vec3 return a normalized direction 
    buz::vec3 compute_direction(const buz::input& input, const buz::vec3 forward, const buz::vec3 right);
}