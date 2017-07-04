#!/usr/bin/env zsh

set -e
set -o pipefail

cd $0:A:h:h
prefix=$PWD/local

cd lib/SDL_image
./autogen.sh
CPPFLAGS="-I$prefix/include" LDFLAGS="-L$prefix/lib" ./configure --prefix=$prefix
make
make install
