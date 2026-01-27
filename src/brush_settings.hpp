#ifndef BRUSHSETTINGS_HPP
#define BRUSHSETTINGS_HPP

#include <map>
#include <string>
#include <variant>
#include <vector>

using namespace std;
using SettingType = variant<string, bool, float>;
using ListEntry = map<std::string, SettingType>;
using List = vector<ListEntry>;

// Get information about brush settings known to libmypaint.
// Return value is a list of dicts reflecting all "MyPaintBrushSettingInfo"s.
// Only difference: tooltips and names in the result are pre-translated.
List get_libmypaint_brush_settings();

// Get information about brush inputs known to libmypaint.
// Return value is a list of dicts reflecting all "MyPaintBrushInputInfo"s.
// Only difference: tooltips and names in the result are pre-translated.
List get_libmypaint_brush_inputs();

#endif // BRUSHSETTINGS.HPP
