#include "gdtiledsurface.hpp"
#include "write_ppm.h"

/// GD Wrapper Class around PaintSurface

void GDPaintSurface::_bind_methods() {
	godot::ClassDB::bind_method(D_METHOD("get_height"), &GDPaintSurface::get_height);
	godot::ClassDB::bind_method(D_METHOD("get_width"), &GDPaintSurface::get_width);
	godot::ClassDB::bind_method(D_METHOD("_init"), &GDPaintSurface::_init);
	godot::ClassDB::bind_method(D_METHOD("write_image", "filepath"), &GDPaintSurface::write_image);
	godot::ClassDB::bind_method(D_METHOD("begin_atomic"), &GDPaintSurface::begin_atomic);
	godot::ClassDB::bind_method(D_METHOD("end_atomic"), &GDPaintSurface::end_atomic);
}

void GDPaintSurface::_init(int width, int height) {
	surface = surface_new(width, height);
	godot::UtilityFunctions::print_rich("[color=green]init paint surface[/color]");
}

void GDPaintSurface::write_image(String filepath) {
	godot::UtilityFunctions::print_rich("[color=green]writing out PPM image...[/color]");

	char* fpath = filepath.ascii().ptrw();
	write_ppm(this->surface, fpath);
}

int GDPaintSurface::get_height() {
	return surface->get_height();
}

int GDPaintSurface::get_width() {
	return surface->get_width();
}

void GDPaintSurface::begin_atomic() {
	this->surface->begin_atomic();
}

void GDPaintSurface::end_atomic() {
	this->surface->end_atomic();
}
