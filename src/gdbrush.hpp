#include "gdtiledsurface.hpp"
#include "godot_cpp/variant/dictionary.hpp"
#include "tiledsurface.hpp"
#include <libmypaint/mypaint-brush-settings-gen.h>
#include <libmypaint/mypaint-brush.h>
// tiledsurface had a wrapper
// here I am going to experiment with just embedding
// godot stuff directly

using namespace godot;
/** Brush:
 *
 * C++ wrapper around MyPaintBrush. */
class GDBrush : public RefCounted {
public:
	GDCLASS(GDBrush, RefCounted)

	GDBrush() {
		const int num_buckets = 256;
		c_brush = mypaint_brush_new_with_buckets(num_buckets);
		mypaint_brush_from_defaults(c_brush);
	}

	~GDBrush() {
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
	}

	bool gd_stroke_to(GDPaintSurface* surface, float x, float y, float pressure, float xtilt, float ytilt, double dtime, float viewzoom, float viewrotation, float barrel_rotation, bool linear) {
	}

	double get_total_stroke_painting_time() {
		return mypaint_brush_get_total_stroke_painting_time(c_brush);
	}

	void set_print_inputs(bool enabled) {
		mypaint_brush_set_print_inputs(c_brush, enabled);
	}

	void set_color(Color color) {
		UtilityFunctions::print_rich("[color=pink]set_color", color);
		mypaint_brush_set_base_value(c_brush, MYPAINT_BRUSH_SETTING_COLOR_H, color.get_h());
		mypaint_brush_set_base_value(c_brush, MYPAINT_BRUSH_SETTING_COLOR_S, color.get_s());
		mypaint_brush_set_base_value(c_brush, MYPAINT_BRUSH_SETTING_COLOR_V, color.get_v());
		this->color = color;
	}

	// todo figure out alpha
	Color get_color() {
		// or return
		return this->color;
		// const float h = mypaint_brush_get_base_value(c_brush, MYPAINT_BRUSH_SETTING_COLOR_H);
		// const float s = mypaint_brush_get_base_value(c_brush, MYPAINT_BRUSH_SETTING_COLOR_S);
		// const float v = mypaint_brush_get_base_value(c_brush, MYPAINT_BRUSH_SETTING_COLOR_V);
		// return godot::Color::from_hsv(h, s, v, 1.0);
	}

	Color color;

protected:
	static void _bind_methods() {
		godot::ClassDB::bind_method(D_METHOD("set_color", "color"), &GDBrush::set_color);
		godot::ClassDB::bind_method(D_METHOD("get_color"), &GDBrush::get_color);
		godot::ClassDB::add_property("Brush", PropertyInfo(Variant::COLOR, "color"), "set_color", "get_color");

		godot::ClassDB::bind_method(D_METHOD("set_default"), &GDBrush::set_defaults);
		godot::ClassDB::bind_method(D_METHOD("reset"), &GDBrush::reset);
		godot::ClassDB::bind_method(D_METHOD("stroke_to", "x", "y", "pressure", "xtilt", "ytilt", "dtime", "viewzoom", "viewrotation", "barrel_rotation", "linear"), &GDBrush::gd_stroke_to);
	}

private:
	MyPaintBrush* c_brush;
};
