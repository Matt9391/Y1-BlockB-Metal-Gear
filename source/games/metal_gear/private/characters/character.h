#pragma once

#include "core/math.h"
#include "renderer_3d/model.h"
#include "animation/animator.h"

#include <vector>
#include <array>
#include <string>

namespace buz{

    class world_renderer_3d;
}

enum class animations{
	idle,
	walk,
	count
};

struct textured_model;
class collision_world;

class character{
public:

    character(const textured_model& textured_model, buz::vec3 pos, float turn_speed_deg_per_s, float walk_speed_m_per_s);
    ~character() = default;

    //DONE: remove private behaviour from public access
    
	/// @brief run the character update based on the direction and the world
	/// @param dt delta time seconds
	/// @param dir direction of movment (normalized)
	/// @param world store the boxes for collision
	void on_update(float dt, const buz::vec3& dir, const collision_world& world);

    
    void set_pos(buz::vec3 new_pos);
    void set_size(buz::vec3 new_size);
    
    
    buz::vec3 get_forward() const;
    float get_yaw() const;
    buz::vec3 get_pos() const;
    buz::vec3 get_centre() const;
    buz::vec3 get_size() const;
    const buz::model& get_model() const;
    animator& get_animator();
    
    void draw_3d(buz::world_renderer_3d& world_3d) const;
    
private:
    void set_yaw(float yaw);
    
    void set_animation(const animations& animation);
    void turn_toward(buz::vec3 intent, float dt);
    void move(buz::vec3 displacement, const collision_world& world);
    
    float m_yaw_degrees{0};
    float m_yaw_turn_speed_deg_per_s{1.f};
    float m_walk_speed_m_per_s;
    buz::vec3 m_pos;
    buz::vec3 m_size;

    const textured_model& m_textured_model;
    
	std::array<std::string, static_cast<std::size_t>(animations::count)> m_animation_names{"idle", "walk"};

    animator m_animator;
};