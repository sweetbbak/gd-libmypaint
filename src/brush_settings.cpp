#include "brush_settings.hpp"
#include <libmypaint/mypaint-brush-settings.h>

List get_libmypaint_brush_settings() {
	List list;
	for (int i = 0; i < MYPAINT_BRUSH_SETTINGS_COUNT; i++) {
		MyPaintBrushSetting id = (MyPaintBrushSetting)i;

		const MyPaintBrushSettingInfo* inf = mypaint_brush_setting_info(id);
		if (!inf) {
			break;
		}

		ListEntry entry;

		entry["cname"] = inf->cname;
		entry["name"] = mypaint_brush_setting_info_get_name(inf);
		entry["constant"] = (bool)inf->constant;
		entry["min"] = inf->min;
		entry["default"] = inf->def;
		entry["max"] = inf->max;
		entry["tooltip"] = mypaint_brush_setting_info_get_tooltip(inf);

		list.push_back(entry);
	}

	return list;
}

List get_libmypaint_brush_inputs() {
	List list;
	for (int i = 0; i < MYPAINT_BRUSH_SETTINGS_COUNT; i++) {
		MyPaintBrushInput id = (MyPaintBrushInput)i;

		const MyPaintBrushInputInfo* inf = mypaint_brush_input_info(id);
		if (!inf) {
			break;
		}

		ListEntry entry;

		entry["name"] = inf->cname;
		entry["hard_min"] = inf->hard_min;
		entry["soft_min"] = inf->soft_min;
		entry["normal"] = inf->normal;
		entry["hard_max"] = inf->hard_max;
		entry["soft_max"] = inf->soft_max;
		entry["dname"] = mypaint_brush_input_info_get_name(inf);
		entry["tooltip"] = mypaint_brush_input_info_get_tooltip(inf);

		list.push_back(entry);
	}

	return list;
}
