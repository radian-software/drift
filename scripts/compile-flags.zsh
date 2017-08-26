#!/usr/bin/env zsh

set -e
set -o pipefail

cd $0:A:h:h

flags=()

flags+=$(local/bin/sdl2-config --cflags)
flags+=$(local/bin/sdl2-config --libs)
flags+=(-lSDL2_image)
flags+=(-lSDL2_ttf)

# The following warnings are taken from
# https://stackoverflow.com/a/9862800/3538165.
while read flag; do
    flags+=($flag)
done <<EOF
-Wall
-Wcast-align
-Wcast-qual
-Wctor-dtor-privacy
-Wdisabled-optimization
-Werror
-Wextra
-Wformat=2
-Winit-self
-Wmissing-declarations
-Wmissing-include-dirs
-Wno-unused
-Wold-style-cast
-Woverloaded-virtual
-Wredundant-decls
-Wshadow
-Wsign-conversion
-Wsign-promo
-Wstrict-overflow=5
-Wswitch-default
-Wundef
-pedantic
EOF

echo $flags
