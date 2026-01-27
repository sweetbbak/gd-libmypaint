extends Node

func _ready() -> void:
	var example := ExampleClass.new()
	example.print_type(example)
	
	var cwidth: int = 1280;
	var cheight: int = 720;
	
	#var paint = GDPaintSurface.new()
	var paint := PaintSurface.new(cwidth, cheight)
	var width = paint.get_width()
	var height = paint.get_height()
	
	print(width, "x", height)
	
	var brush = GDBrush.new()
	print(brush.color)
	
	brush.color = Color.MEDIUM_TURQUOISE
	
	#brush.set_default()
	
	#print(GDBrush.BrushSetting.MYPAINT_BRUSH_SETTING_COLORIZE)
	brush.print_inputs = true
	
	var w: float = float(cwidth) / 5.0
	var h: float = float(cheight) / 5.0
	
	paint.begin_atomic()
	
	brush.stroke_to(paint, w, h, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, true)
	#brush.stroke_to(paint, 3 * w, h, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, true)
	#brush.stroke_to(paint, 3 * w, 3 * h, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, true)
	#brush.stroke_to(paint, w, 3 * h, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, true)
	#brush.stroke_to(paint, w, h, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, true)
	
	#brush.paint(paint, w, h)

	brush.paint(paint, 4 * w, h)

	brush.paint(paint, 4 * w, 4 * h)
	
	brush.paint(paint, w, 4 * h)
	
	brush.paint(paint, w, h)
	
	paint.end_atomic()
	
	paint.write_ppm("output.ppm")
	
	var img := paint.to_image()
	img.save_png("output.png")
	
	#var img := Image.new()
	#var output := img.create_from_data(cwidth, cheight, false, Image.FORMAT_ARGB32, paint.get_buffer())
	#output.save_png("output.png")
	
	
	
	
	
	
	
	
	
	
	
	
