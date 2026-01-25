#include "tiledsurface.hpp"
#include <libmypaint/mypaint-surface.h>
#include <libmypaint/mypaint-tiled-surface.h>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <vector>

static const int TILE_SIZE = MYPAINT_TILE_SIZE;
static const int MAX_MIPMAP_LEVEL = MYPAINT_MAX_MIPMAP_LEVEL;

extern "C" {

static void free_simple_tiledsurf(MyPaintSurface* surface) {
	auto* tiled_surface =
			reinterpret_cast<MyPaintTiledSurface*>(surface);
	mypaint_tiled_surface_destroy(tiled_surface);
	delete static_cast<PaintSurface*>(tiled_surface);
}

static void tile_request_start(
		MyPaintTiledSurface* tiled_surface,
		MyPaintTileRequest* request) {
	PaintSurface* self = static_cast<PaintSurface*>(tiled_surface);

	const int tx = request->tx;
	const int ty = request->ty;

	uint16_t* tile_pointer = nullptr;

	if (tx >= self->tiles_width || ty >= self->tiles_height || tx < 0 || ty < 0) {
		// Give it a tile which we will ignore writes to.
		tile_pointer = self->null_tile.get();
	} else {
		// Compute the offset for the tile into our linear memory buffer of tiles.
		size_t rowstride = self->tiles_width * self->surface_tile_size;
		size_t x_offset = tx * self->surface_tile_size;
		size_t tile_offset = (rowstride * ty) + x_offset;

		tile_pointer =
				self->tile_buffer.get() + tile_offset / sizeof(uint16_t);
	}

	request->buffer = tile_pointer;
}

static void tile_request_end(
		MyPaintTiledSurface* tiled_surface,
		MyPaintTileRequest* request) {
	PaintSurface* self = static_cast<PaintSurface*>(tiled_surface);

	const int tx = request->tx;
	const int ty = request->ty;

	if (tx >= self->tiles_width || ty >= self->tiles_height || tx < 0 || ty < 0) {
		// Wipe any changes done to the null tile.
		std::fill_n(
				self->null_tile.get(),
				self->tile_n_elems,
				self->background_value);
	} else {
		// We hand out direct pointers to our buffer, so for the normal
		// case nothing needs to be done.
	}
}
} // extern "C"

static void tiled_surface_area_changed(MyPaintTiledSurface* self, int bb_x, int bb_y, int bb_w, int bb_h) {
}

// This implementation is good enough for our purposes.
inline int CeilOfRatio(int a, int b) {
	return (a + b - 1) / b;
}

PaintSurface* surface_new(int width, int height) {
	assert(width > 0);
	assert(height > 0);

	PaintSurface* self = new PaintSurface();
	// PaintSurface* self = (PaintSurface*)malloc(sizeof(PaintSurface));

	// mypaint_tiled_surface_init(&self->parent, tile_request_start, tile_request_end);
	mypaint_tiled_surface_init(self, tile_request_start, tile_request_end);
	self->tile_size = 64; // WHAT??? WHY is that being optimized OUT???

	assert(&self->parent != NULL);
	assert(self->tile_size == 64);

	// const int tile_size_pixels = self->tile_size;
	const int tile_size_pixels = self->tile_size;
	// const int tile_size_pixels = self->tile_size;
	assert(tile_size_pixels != 0);

	// MyPaintSurface vfuncs.
	// self->parent.parent.destroy = free_simple;
	// self->parent.parent.destroy = &PaintSurface::free_simple;
	self->parent.destroy = free_simple_tiledsurf;

	// const int tiles_width = CeilOfRatio(width, tile_size_pixels);
	// const int tiles_height = CeilOfRatio(height, tile_size_pixels);

	const int tiles_width = ceil((float)width / tile_size_pixels);
	const int tiles_height = ceil((float)height / tile_size_pixels);

	const size_t tile_n_elems = tile_size_pixels * tile_size_pixels * 4;
	const size_t buffer_n_elems = tiles_width * tiles_height * tile_n_elems;

	const size_t tile_size = tile_size_pixels * tile_size_pixels * 4 * sizeof(uint16_t);
	const size_t buffer_size = tiles_width * tiles_height * tile_size;

	assert(tile_size_pixels * tiles_width >= width);
	assert(tile_size_pixels * tiles_height >= height);
	// assert(buffer_size >= width * height * 4 * sizeof(uint16_t));
	assert(buffer_n_elems >= width * height * 4);

	uint16_t background_value = 1 << 15;
	// background color (pass it in)
	self->background_value = background_value;

	uint16_t* buffer = new uint16_t[buffer_n_elems];
	if (!buffer)
		std::cout << "Unable to allocate enough memory: "
				  << buffer_n_elems << " elements";

	std::fill_n(buffer, buffer_n_elems, background_value);
	// uint16_t *buffer = new uint16_t[buffer_size];
	// uint16_t* buffer = (uint16_t*)malloc(buffer_size);
	// if (!buffer) {
	// 	mypaint_tiled_surface_destroy((MyPaintTiledSurface*)&self);
	// 	free(self);
	// 	return NULL;
	// }

	// fill buffer with white
	// memset(buffer, 255, buffer_size);

	self->tile_buffer = std::unique_ptr<uint16_t[]>(buffer);
	self->tile_n_elems = tile_n_elems;
	self->surface_tile_size = tile_n_elems * sizeof(uint16_t);
	self->null_tile = std::make_unique<uint16_t[]>(tile_n_elems);
	self->tiles_width = tiles_width;
	self->tiles_height = tiles_height;
	self->width = width;
	self->height = height;

	std::fill_n(self->null_tile.get(), tile_n_elems, background_value);

	// self->tile_buffer = buffer;
	// self->tile_size = tile_size;
	// self->null_tile = (uint16_t*)malloc(tile_size);
	// self->tiles_width = tiles_width;
	// self->tiles_height = tiles_height;
	// self->height = height;
	// self->width = width;

	// memset(self->null_tile, 0, self->tile_size);
	// self->reset_null_tile();

	return self;
}

// void PaintSurface::free_simple(MyPaintSurface* surface) {
// 	auto* self = reinterpret_cast<PaintSurface*>(surface);
// 	// mypaint_tiled_surface_destroy(&self->parent);
// 	mypaint_tiled_surface_destroy((MyPaintTiledSurface*)self);
// 	free(self->tile_buffer);
// 	free(self->null_tile);
// 	free(self);
// }

// void PaintSurface::reset_null_tile() {
// 	memset(this->null_tile, 0, this->tile_size);
// }

int PaintSurface::get_height() {
	return this->height;
}

int PaintSurface::get_width() {
	return this->width;
}

MyPaintSurface* PaintSurface::get_interface() {
	// return reinterpret_cast<MyPaintSurface*>(this);
	return (MyPaintSurface*)this;
}

std::vector<int> PaintSurface::get_dimensions() {
	return {
		this->tiles_height,
		this->tiles_width,
		static_cast<int>(this->tile_size),
		static_cast<int>(this->tile_size),
		4
	};
}

void PaintSurface::begin_atomic() {
	mypaint_surface_begin_atomic(this->get_interface());
}

void PaintSurface::end_atomic() {
	MyPaintRectangle roi;
	MyPaintRectangles rois;
	rois.num_rectangles = 1;
	rois.rectangles = &roi;
	mypaint_surface_end_atomic(this->get_interface(), &rois);
}
