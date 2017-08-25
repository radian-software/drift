#!/usr/bin/env zsh

set -e
set -o pipefail

cd $0:A:h:h

flags=()

flags+=$(local/bin/sdl2-config --cflags)
flags+=$(local/bin/sdl2-config --libs)
flags+=(-lSDL2_image)
flags+=(-lSDL2_ttf)

echo $flags
