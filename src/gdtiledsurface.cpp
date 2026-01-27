#include "gdtiledsurface.hpp"
#include "godot_cpp/classes/image.hpp"
#include "write_ppm.h"

/// GD Wrapper Class around PaintSurface

void GDPaintSurface::_bind_methods() {
	godot::ClassDB::bind_method(D_METHOD("get_height"), &GDPaintSurface::get_height);
	godot::ClassDB::bind_method(D_METHOD("get_width"), &GDPaintSurface::get_width);
	godot::ClassDB::bind_method(D_METHOD("_init"), &GDPaintSurface::_init);
	godot::ClassDB::bind_method(D_METHOD("write_ppm", "filepath"), &GDPaintSurface::write_ppm_image);
	godot::ClassDB::bind_method(D_METHOD("begin_atomic"), &GDPaintSurface::begin_atomic);
	godot::ClassDB::bind_method(D_METHOD("end_atomic"), &GDPaintSurface::end_atomic);
	godot::ClassDB::bind_method(D_METHOD("get_buffer"), &GDPaintSurface::get_buffer);
	godot::ClassDB::bind_method(D_METHOD("to_image"), &GDPaintSurface::to_image);
}

void GDPaintSurface::_init(int width, int height) {
	surface = surface_new(width, height);
	godot::UtilityFunctions::print_rich("[color=green]init paint surface[/color]");
}

void GDPaintSurface::write_ppm_image(String filepath) {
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

// begin atomic operations on the Paint Surface
void GDPaintSurface::begin_atomic() {
	this->surface->begin_atomic();
}

// end atomic operations on the Paint Surface
void GDPaintSurface::end_atomic() {
	this->surface->end_atomic();
}

// get the underlying mypaint buffer as a PackedByteArray
PackedByteArray GDPaintSurface::get_buffer() {
	PackedByteArray output;
	uint16_t* buf = surface->tile_buffer.get();

	auto image_total_size = surface->tile_n_elems;
	output.resize(image_total_size);

	uint8_t* write = output.ptrw();
	for (size_t i = 0; i < image_total_size; i++) {
		*write = *buf;
	}

	return output;
}

static void gd_write(uint16_t* chunk, int chunk_length, void* user_data) {
	PackedByteArray* output = (PackedByteArray*)user_data;

	uint8_t chunk_8bit[MYPAINT_TILE_SIZE * 4]; // 4 channels
	fix15_to_rgba8(chunk, chunk_8bit, chunk_length);

	for (int px = 0; px < chunk_length; px++) {
		uint8_t r = chunk_8bit[px * 4];
		uint8_t g = chunk_8bit[px * 4 + 1];
		uint8_t b = chunk_8bit[px * 4 + 2];
		uint8_t a = chunk_8bit[px * 4 + 3];

		output->append(r);
		output->append(g);
		output->append(b);
		output->append(a);
	}
}

// convert pixbuf data to rgba8 and create a refcounted Image
Ref<Image> GDPaintSurface::to_image() {
	const int width = surface->width;
	const int height = surface->height;

	PackedByteArray output;

	iterate_over_line_chunks((MyPaintTiledSurface*)surface->get_interface(), height, width, gd_write, &output);

	Ref<Image> imgf;
	imgf.instantiate();
	return imgf->create_from_data(width, height, false, Image::FORMAT_RGBA8, output);
}
