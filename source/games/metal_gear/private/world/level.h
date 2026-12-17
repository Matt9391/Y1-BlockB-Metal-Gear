#pragma once

#include "renderer_3d/model.h"
#include "collision/collider.h"
#include "collision/collision_world.h"
#include "assets/textured_model.h"

#include <vector>

namespace buz{
    class world_renderer_3d;
    struct aabb;
}


class level{
    public:
    level(const textured_model& map, const float step_height_m);

    level() = delete;
    level(const level& other) = delete;
	level(level&& other) = delete;

	level& operator=(const level& other) = delete;
	level& operator=(level&& other) = delete;

    ~level() = default;
    
    const collision_world& get_collision_world() const;
    const std::vector<buz::vec3>& get_path(size_t guard_index) const;
    const std::vector<buz::vec3>& get_paths_points() const;
    const std::vector<buz::model_node>& get_camera_zones() const;
    size_t get_guard_number() const;
    const buz::vec3& get_snake_spawn_pos() const;
    const collider::box& get_elevator_trigger_box() const;
    const collider::box& get_elevator_floor_box() const;
    const buz::aabb get_aabb_world_box() const;


    void draw_3d(buz::world_renderer_3d& world_3d) const;
private:

    void draw_map(buz::world_renderer_3d& world_3d) const;
    void draw_debug_shapes(buz::world_renderer_3d& world_3d) const;
    const buz::model_node& get_node(const std::string_view& name) const;

    const textured_model& m_map;

    collision_world m_collision_world;
    std::vector<buz::mat4> m_local_m4s;
	std::vector<std::vector<buz::vec3>> m_guard_paths;
	std::vector<buz::vec3> m_path_points;

    buz::vec3 m_snake_spawn_pos;
    collider::box m_elevator_trigger_box;
    collider::box m_elevator_floor_box;

    std::vector<buz::model_node> m_camera_zones;

    collider::box m_world_box;

};