#include "radar.h"
#include "renderer_2d/screen_renderer.h"
#include "world/world_2d.h"
#include "math/game_math.h"
#include <vector>

namespace
{
	constexpr float k_dot_radius = 2.f;
	constexpr buz::color k_red_dot = { 1.f, 0.f, 0.f, 1.f };
	constexpr buz::color k_blue_dot = { 0.f, 0.f, 1.f, 1.f };
	constexpr buz::color k_gray_rect = { 0.5f, 0.5f, 0.5f, 0.4f };
	constexpr buz::color k_dark_gray_rect = { 0.1f, 0.1f, 0.1f, 1.f };
	constexpr buz::color k_cone_color = { 0.1f, 0.1f, 0.8f, 0.3f };
}

namespace
{
	float radar_scale(const radar::radar_data& data)
	{
		return std::min(data.size.x / data.world_size.x, data.size.y / data.world_size.y);
	}

	buz::vec2 map_position(const buz::vec2& position, const radar::radar_data& data)
	{
		const float scale = radar_scale(data);

		const buz::vec2 offset = (data.size - data.world_size * scale) * 0.5f;

		return data.origin + offset + (position - data.world_origin) * scale;
	}

	buz::vec2 map_size(const buz::vec2& size, const radar::radar_data& data)
	{
		return size * radar_scale(data);
	}

	buz::vec2 map_to_radar(const buz::vec2& vec, const radar::radar_data& data)
	{
		return game_math::remap_2d(vec, data.world_origin, data.world_size, data.origin, data.size);
	}

	void draw_focus_dot(buz::screen_renderer& screen, const radar::radar_data& data, const buz::vec2& dot)
	{
		buz::vec2 mapped_vec = map_position(dot, data);

		screen.draw_circle(mapped_vec, k_dot_radius, k_red_dot);
	}
	void draw_dots(buz::screen_renderer& screen, const radar::radar_data& data, const std::vector<buz::vec2>& dots)
	{
		for (const buz::vec2& dot : dots)
		{
			buz::vec2 mapped_vec = map_position(dot, data);

			screen.draw_circle(mapped_vec, k_dot_radius, k_blue_dot);
		}
	}
	void draw_rects(buz::screen_renderer& screen, const radar::radar_data& data, const std::vector<world_2d::rect>& rects)
	{
        buz::vec2 mapped_centre = map_position(data.world_origin + data.world_size / 2.f, data);
        buz::vec2 mapped_size = map_size(data.world_size, data);

        screen.draw_rect(buz::rect_from_center_size(mapped_centre, mapped_size), k_gray_rect);
        screen.draw_rect_outline(buz::rect_from_center_size(mapped_centre, mapped_size), 1.f, k_dark_gray_rect);
		for (const world_2d::rect& rect : rects)
		{
			mapped_centre = map_position(rect.centre, data);
			mapped_size = map_size(rect.size, data);

			screen.draw_rect(buz::rect_from_center_size(mapped_centre, mapped_size), k_gray_rect);
			screen.draw_rect_outline(buz::rect_from_center_size(mapped_centre, mapped_size), 1.f, k_dark_gray_rect);
		}
	}
	void draw_cones(buz::screen_renderer& screen, const radar::radar_data& data, const std::vector<world_2d::cone>& cones)
	{
		const float scale = std::min(
			data.size.x / data.world_size.x,
			data.size.y / data.world_size.y);

		for (const world_2d::cone& cone : cones)
		{
			// Map apex into radar coordinates
			buz::vec2 apex = map_position(cone.apex, data);

			buz::vec2 dir = buz::normalize(cone.dir);

            buz::vec2 perp = { -dir.y, dir.x };

			// Convert length to screen-space pixels
			float length = cone.length * scale;

			// Half-angle in radians
			float half_angle = buz::radians(cone.full_angle_deg * 0.5f);

			// Calculate triangle geometry
			float base_distance = length * std::cos(half_angle);
			float half_width = length * std::sin(half_angle);

			buz::vec2 base_center = apex + dir * base_distance;

			buz::vec2 left = base_center + perp * half_width;
			buz::vec2 right = base_center - perp * half_width;

			screen.draw_triangle(apex, left, right, k_cone_color);
		}
	}
}

namespace radar
{

	void draw(buz::screen_renderer& screen, const radar::radar_data& data, const world_2d& world)
	{
		draw_rects(screen, data, world.get_rects());
		draw_dots(screen, data, world.get_dots());
		draw_cones(screen, data, world.get_cones());
		draw_focus_dot(screen, data, world.get_focus_dot());
	}

}
