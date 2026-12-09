#pragma once

#include "core/math.h"
#include <string>

struct camera_data {
    std::string name;
    float fov;
    buz::vec3 offset;
    buz::vec3 target_offset;

     bool operator==(const camera_data& other) const {
        return fov == other.fov &&
               glm::all(glm::equal(offset, other.offset)) &&
               glm::all(glm::equal(target_offset, other.target_offset));
    }
};