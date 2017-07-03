#!/usr/bin/env zsh

set -e
set -o pipefail

cd $0:A:h:h
prefix=$PWD/local

pushd lib/SDL
rm -rf build
mkdir build

pushd build
../configure --prefix=$prefix
make
rm -rf $prefix
make install

popd
rm -rf build
