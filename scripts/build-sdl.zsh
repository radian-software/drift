#!/usr/bin/env zsh

set -e
set -o pipefail

cd $0:A:h:h
prefix=$PWD/local

cd lib/SDL
mkdir -p build

cd build
../configure --prefix=$prefix
make
make install
