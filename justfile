# https://just.systems

default: debug
	@echo

godot:
	(cd project && godot -e)

release:
	scons target=template_release symbols_visibility=hidden optimize=speed generate_bindings=yes precision=double

debug:
	# scons debug=0
	scons target=template_debug symbols_visibility=visible debug_symbols=yes optimize=debug
	# scons target=template_debug symbols_visibility=visible optimize=debug generate_bindings=yes precision=double

compiledb:
	scons compiledb=yes
	sed -i 's/-fno-gnu-unique //g' compile_commands.json

