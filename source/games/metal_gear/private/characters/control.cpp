#include "control.h"

#include "engine/input.h"

namespace player_control{
    buz::vec3 compute_direction(const buz::input& input, const buz::vec3 forward, const buz::vec3 right){
        const int w = input.is_key_down(buz::key::w);
        const int s = input.is_key_down(buz::key::s);
        const int a = input.is_key_down(buz::key::a);
        const int d = input.is_key_down(buz::key::d);

        float z_direction = static_cast<float>(w - s);
        float x_direction = static_cast<float>(d - a);
        
        buz::vec3 dir = forward * z_direction + right * x_direction;

        if(buz::dot(dir, dir) != 0){ //DONE: remove the sqrt
            dir = buz::normalize(dir);
        }

        return dir;
    }
}