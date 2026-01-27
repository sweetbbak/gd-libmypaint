#pragma once

#include "godot_cpp/classes/canvas_texture.hpp"
#include "godot_cpp/classes/ref_counted.hpp"
#include "godot_cpp/classes/wrapped.hpp"
#include "godot_cpp/variant/variant.hpp"
#include "tiledsurface.hpp"

#include <libmypaint/mypaint-tiled-surface.h>

using namespace godot;

class GDPaintSurface : public RefCounted {
	GDCLASS(GDPaintSurface, RefCounted)

protected:
	static void _bind_methods();

public:
	// GDPaintSurface() = default;
	// ~GDPaintSurface() override = default;

	PaintSurface* surface;

	// fake gd _init (apparently you cant use _init, new() or default arguments in constructor)
	void _init(int width, int height);

	// PaintSurface
	void free_surface();
	void reset_null_tile();
	int get_height();
	int get_width();
	void write_ppm_image(String filepath);
	void begin_atomic();
	void end_atomic();
	PackedByteArray get_buffer();
	Ref<Image> to_image();
};
