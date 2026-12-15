#pragma once

#include "core/math.h"

namespace buz{
    class screen_renderer;
}

class world_2d;

namespace radar{
    struct radar_data{
        buz::vec2 origin;
        buz::vec2 size;
        buz::vec2 world_origin;
        buz::vec2 world_size;
    };

    void draw(buz::screen_renderer& screen, const radar::radar_data& data, const world_2d& world);

};