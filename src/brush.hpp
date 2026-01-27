#include "tiledsurface.hpp"
#include <libmypaint/mypaint-brush.h>

// tiledsurface had a wrapper
// here I am going to experiment with just embedding
// godot stuff directly

/** Brush:
 * C++ wrapper around MyPaintBrush. */
class Brush {
public:
	Brush() {
		const int num_buckets = 256;
		c_brush = mypaint_brush_new_with_buckets(num_buckets);
		// c_brush = mypaint_brush_new_with_buckets(0);
		mypaint_brush_from_defaults(c_brush);
	}

	~Brush() {
		mypaint_brush_unref(c_brush);
	}

	void reset() {
		mypaint_brush_reset(c_brush);
	}

	void set_defaults() {
		mypaint_brush_from_defaults(c_brush);
	}

	void new_stroke() {
		mypaint_brush_new_stroke(c_brush);
	}

	void set_base_value(int id, float value) {
		mypaint_brush_set_base_value(c_brush, (MyPaintBrushSetting)id, value);
	}

	void set_mapping_n(int id, int input, int n) {
		mypaint_brush_set_mapping_n(c_brush, (MyPaintBrushSetting)id, (MyPaintBrushInput)input, n);
	}

	void set_mapping_point(int id, int input, int index, float x, float y) {
		mypaint_brush_set_mapping_point(c_brush, (MyPaintBrushSetting)id, (MyPaintBrushInput)input, index, x, y);
	}

	float get_state(int i) {
		return mypaint_brush_get_state(c_brush, (MyPaintBrushState)i);
	}

	void set_state(int i, float value) {
		mypaint_brush_set_state(c_brush, (MyPaintBrushState)i, value);
	}

	bool stroke_to(PaintSurface* surface, float x, float y, float pressure, float xtilt, float ytilt, double dtime, float viewzoom, float viewrotation, float barrel_rotation, bool linear) {
		MyPaintSurface* c_surface = surface->get_interface();
		bool stroke_finished_or_empty;
		// stroke_finished_or_empty = mypaint_brush_stroke_to(c_brush, c_surface, x, y, pressure, xtilt, ytilt, dtime);
		// stroke_finished_or_empty = mypaint_brush_stroke_to(c_brush, c_surface, x, y, pressure, xtilt, ytilt, dtime);

		stroke_to_helper(c_brush, c_surface, x, y);
		return stroke_finished_or_empty;
	}

	bool stroke_tos(PaintSurface* surface, float x, float y) {
		MyPaintSurface* c_surface = surface->get_interface();

		if (!c_surface)
			assert(false);

		bool stroke_finished_or_empty;
		stroke_to_helper(c_brush, c_surface, x, y);
		return stroke_finished_or_empty;
	}

	double get_total_stroke_painting_time() {
		return mypaint_brush_get_total_stroke_painting_time(c_brush);
	}

	void set_print_inputs(bool enabled) {
		mypaint_brush_set_print_inputs(c_brush, enabled);
	}

	void set_color(float h, float s, float v) {
		mypaint_brush_set_base_value(c_brush, MYPAINT_BRUSH_SETTING_COLOR_H, h);
		mypaint_brush_set_base_value(c_brush, MYPAINT_BRUSH_SETTING_COLOR_S, s);
		mypaint_brush_set_base_value(c_brush, MYPAINT_BRUSH_SETTING_COLOR_V, v);
	}

	void stroke_to_helper(MyPaintBrush* brush, MyPaintSurface* surface, float x, float y) {
		float viewzoom = 1.0, viewrotation = 0.0, barrel_rotation = 0.0;
		float pressure = 1.0, ytilt = 0.0, xtilt = 0.0, dtime = 1.0 / 10;
		bool linear = FALSE;
		mypaint_brush_stroke_to(brush, surface, x, y, pressure, xtilt, ytilt, dtime, viewzoom, viewrotation, barrel_rotation, linear);
	}

	// todo figure out alpha
	// Color get_color() {
	// const float h = mypaint_brush_get_base_value(c_brush, MYPAINT_BRUSH_SETTING_COLOR_H);
	// const float s = mypaint_brush_get_base_value(c_brush, MYPAINT_BRUSH_SETTING_COLOR_S);
	// const float v = mypaint_brush_get_base_value(c_brush, MYPAINT_BRUSH_SETTING_COLOR_V);
	// return godot::Color::from_hsv(h, s, v, 1.0);
	// }

	// private:
	MyPaintBrush* c_brush;
};
