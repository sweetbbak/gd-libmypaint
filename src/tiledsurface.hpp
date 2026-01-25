#pragma once
#include <libmypaint/mypaint-surface.h>
#include <libmypaint/mypaint-tiled-surface.h>
#include <cassert>
#include <cstddef>
#include <memory>
#include <vector>

class PaintSurface : public MyPaintTiledSurface {
public:
	// MyPaintTiledSurface parent;

	// PaintSurface() = default;
	// ~PaintSurface() = default;

	// size_t tile_size;
	// uint16_t* tile_buffer; // Stores tiles in a linear chunk of memory (16bpc RGBA)
	// uint16_t* null_tile; // Single tile that we hand out and ignore writes to
	// int tiles_width; // width in tiles
	// int tiles_height; // height in tiles
	// int width; // width in pixels
	// int height; // height in pixels

	// Size (in bytes) of single tile.
	std::size_t surface_tile_size;
	// Size (in elements) of single tile.
	std::size_t tile_n_elems;
	// Stores tiles in a linear chunk of memory (16bpc RGBA).
	std::unique_ptr<uint16_t[]> tile_buffer;
	// Single tile that we hand out and ignore writes to.
	std::unique_ptr<uint16_t[]> null_tile;
	// Background color value.
	uint16_t background_value;
	// Width in tiles.
	int tiles_width;
	// Height in tiles.
	int tiles_height;
	// Width in pixels.
	int width;
	// Height in pixels
	int height;

	static void free_simple(MyPaintSurface* surface);
	void reset_null_tile();
	int get_height();
	int get_width();
	std::vector<int> get_dimensions();
	MyPaintSurface* get_interface();
	void begin_atomic();
	void end_atomic();
};

PaintSurface* surface_new(int width, int height);
