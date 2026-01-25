#include "brush.hpp"
#include "libmypaint/mypaint-brush-settings-gen.h"
#include "tiledsurface.hpp"
#include "write_ppm.h"
#include <cstdio>

int main() {
	Brush* brush = new Brush();
	// int w = 300;
	// int h = 150;

	int w = 1280;
	int h = 720;
	float wq = (float)w / 5;
	float hq = (float)h / 5;

	/* Create an instance of the simple and naive fixed_tile_surface to draw on. */
	PaintSurface* surface = surface_new(w, h);
	// blue
	brush->set_color(0.606, 1.0, 1.0);

	// aqua
	brush->set_color(0.469, 1.0, 1.0);

	brush->set_print_inputs(true);

	mypaint_surface_begin_atomic(surface->get_interface());
	brush->stroke_tos(surface, wq, hq);
	brush->stroke_tos(surface, 4 * wq, hq);
	brush->stroke_tos(surface, 4 * wq, 4 * hq);
	brush->stroke_tos(surface, wq, 4 * hq);
	brush->stroke_tos(surface, wq, hq);

	/* Finalize the surface operation, passing one or more invalidation
	   rectangles to get information about which areas were affected by
	   the operations between ``surface_begin_atomic`` and ``surface_end_atomic.``
	*/
	MyPaintRectangle roi;
	MyPaintRectangles rois;
	rois.num_rectangles = 1;
	rois.rectangles = &roi;
	mypaint_surface_end_atomic((MyPaintSurface*)surface, &rois);

	/* Write the surface pixels to a ppm image file */
	fprintf(stdout, "Writing output\n");
	// char * fpath
	write_ppm(surface, "output.ppm");

	// mypaint_brush_unref(brush);
	mypaint_surface_unref((MyPaintSurface*)surface);
}
