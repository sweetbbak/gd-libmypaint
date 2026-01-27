#include "gdtiledsurface.hpp"
#include "godot_cpp/core/binder_common.hpp"
#include "godot_cpp/variant/dictionary.hpp"
#include "tiledsurface.hpp"
#include <libmypaint/mypaint-brush-settings-gen.h>
#include <libmypaint/mypaint-brush.h>
#include <meta/meta.hpp>

#include "brush.hpp"

// tiledsurface had a wrapper
// here I am going to experiment with just embedding
// godot stuff directly

using namespace godot;
/** Brush:
 *
 * C++ wrapper around MyPaintBrush. */
class GDBrush : public RefCounted {
	GDCLASS(GDBrush, RefCounted)

public:
	using BrushSetting = MyPaintBrushSetting;
	using BrushState = MyPaintBrushState;
	using BrushInput = MyPaintBrushInput;

	Brush* brush;

	GDBrush() {
		brush = new Brush();
		if (!brush->c_brush)
			assert(false);
	}

	~GDBrush() {}

	void reset() {
		brush->reset();
	}

	void set_defaults() {
		brush->set_defaults();
	}

	void new_stroke() {
		brush->new_stroke();
	}

	void set_base_value(BrushSetting id, float value) {
		// mypaint_brush_set_base_value(c_brush, (MyPaintBrushSetting)id, value);
		brush->set_base_value(id, value);
	}

	void set_mapping_n(BrushSetting id, BrushInput input, int n) {
		brush->set_mapping_n((MyPaintBrushSetting)id, (MyPaintBrushInput)input, n);
	}

	// void set_mapping_point(int id, int input, int index, float x, float y) {
	void set_mapping_point(BrushSetting id, BrushInput input, int index, float x, float y) {
		return brush->set_mapping_point((MyPaintBrushSetting)id, (MyPaintBrushInput)input, index, x, y);
	}

	float get_state(int i) {
		return brush->get_state((MyPaintBrushState)i);
	}

	void set_state(MyPaintBrushState i, float value) {
		brush->set_state(i, value);
	}

	bool stroke_to(GDPaintSurface* surface, float x, float y, float pressure, float xtilt, float ytilt, double dtime, float viewzoom, float viewrotation, float barrel_rotation, bool linear) {
		return brush->stroke_to((PaintSurface*)surface, x, y, pressure, xtilt, ytilt, dtime, viewzoom, viewrotation, barrel_rotation, linear);
	}

	bool paint(GDPaintSurface* surface, float x, float y) {
		// return brush->stroke_tos((PaintSurface*)surface, x, y);
		return brush->stroke_tos(surface->surface, x, y);
	}

	double get_total_stroke_painting_time() {
		return brush->get_total_stroke_painting_time();
	}

	void set_print_inputs(bool enabled) {
		// brush->set_print_inputs(print_inputs);
		brush->set_print_inputs(enabled);
	}

	bool get_print_inputs() {
		return print_inputs;
	}

	void set_color(Color color) {
		// UtilityFunctions::print_rich("[color=%s]set_color", vformat("#%x%x%x", color.r, color.g, color.b), color);
		brush->set_color(color.get_h(), color.get_s(), color.get_v());
		this->color = color;
	}

	// todo figure out alpha
	Color get_color() {
		return this->color;
	}

	// print inputs
	bool print_inputs;
	// brush color
	Color color;

protected:
	static void _bind_methods() {
		// set color
		godot::ClassDB::bind_method(D_METHOD("set_color", "color"), &GDBrush::set_color);
		godot::ClassDB::bind_method(D_METHOD("get_color"), &GDBrush::get_color);
		godot::ClassDB::add_property("GDBrush", PropertyInfo(Variant::COLOR, "color"), "set_color", "get_color");

		// set print inputs
		godot::ClassDB::bind_method(D_METHOD("set_print_inputs", "print_inputs"), &GDBrush::set_print_inputs);
		godot::ClassDB::bind_method(D_METHOD("get_print_inputs"), &GDBrush::get_print_inputs);
		godot::ClassDB::add_property("GDBrush", PropertyInfo(Variant::BOOL, "print_inputs"), "set_print_inputs", "get_print_inputs");

		// methods
		godot::ClassDB::bind_method(D_METHOD("set_default"), &GDBrush::set_defaults);
		godot::ClassDB::bind_method(D_METHOD("reset"), &GDBrush::reset);
		godot::ClassDB::bind_method(D_METHOD("stroke_to", "surface", "x", "y", "pressure", "xtilt", "ytilt", "dtime", "viewzoom", "viewrotation", "barrel_rotation", "linear"), &GDBrush::stroke_to);
		godot::ClassDB::bind_method(D_METHOD("paint", "surface", "x", "y"), &GDBrush::paint);

// annoying but I'm just going to use a macro to generate a header for binding enum members to godot
#include "enum.hpp"
	}
};

// move to global?
VARIANT_ENUM_CAST(GDBrush::BrushSetting)
VARIANT_ENUM_CAST(GDBrush::BrushState)
VARIANT_ENUM_CAST(GDBrush::BrushInput)
