.PHONY: run
run: out/main
	out/main

.PHONY: bin
bin: out/main

.PHONY: cdb
cdb: scripts/compile-flags.zsh
	scripts/compile-flags.zsh | tr " " "\n" > .clang_complete

.PHONY: sdl
sdl:
	scripts/build-sdl.zsh

.PHONY: sdl-image
sdl-image:
	scripts/build-sdl-image.zsh

.PHONY: sdl-ttf
sdl-ttf:
	scripts/build-sdl-ttf.zsh

out:
	mkdir -p out

out/main: src/main.cpp scripts/compile-flags.zsh $(shell find local) out
	g++ -o out/main src/main.cpp $(shell scripts/compile-flags.zsh)
