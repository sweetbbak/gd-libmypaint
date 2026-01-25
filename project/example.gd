extends Node

func _ready() -> void:
	var example := ExampleClass.new()
	example.print_type(example)
	
	var cwidth: int = 300;
	var cheight: int = 300;
	
	#var paint = GDPaintSurface.new()
	var paint = PaintSurface.new(cwidth, cheight)
	var width = paint.get_width()
	var height = paint.get_height()
	
	print(width, "x", height)
	
	var brush = Brush.new()
	print(brush.color)
	brush.color = Color.AQUA
	print(brush.color)

	brush.set_default()
	
	var w: float = float(cwidth) / 5.0
	var h: float = float(cheight) / 5.0
	
	paint.begin_atomic()
	brush.stroke_to(paint, w, h, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, true)
	brush.stroke_to(paint, 3 * w, h, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, true)
	brush.stroke_to(paint, 3 * w, 3 * h, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, true)
	brush.stroke_to(paint, w, 3 * h, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, true)
	brush.stroke_to(paint, w, h, 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, true)
	paint.end_atomic()
	
	paint.write_image("output.ppm")
