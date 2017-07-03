.PHONY: run
run: out/main
	out/main

out/main: src/main.cpp out
	g++ -o out/main src/main.cpp $(shell local/bin/sdl2-config --cflags --libs)

out:
	mkdir -p out

.PHONY: cdb
cdb:
	local/bin/sdl2-config --cflags --libs | tr " " "\n" > .clang_complete

.PHONY: sdl
sdl:
	scripts/build-sdl.zsh
