#pragma once
#include "core/math.h"


namespace utl
{
    namespace color{
    //level 
	inline constexpr buz::color k_red = { 1.f, 0.0f, 0.0f, 1.0f };
	inline constexpr buz::color k_green = { 0.f, 1.f, 0.f, 1.f };
	inline constexpr buz::color k_blue = { 0.f, 0.f, 1.f, 1.f };
	inline constexpr buz::color k_magenta = { 1.f, 0.f, 1.f, 1.f };
	inline constexpr buz::color k_yellow = { 1.f, 1.f, 0.f, 1.f };
    //radar
	inline constexpr buz::color k_gray = { 0.5f, 0.5f, 0.5f, 0.4f };
	inline constexpr buz::color k_dark_gray = { 0.1f, 0.1f, 0.1f, 1.f };

	inline constexpr buz::color k_cone_color = { 0.1f, 0.1f, 0.8f, 0.3f };
    }
} // namespace utl
