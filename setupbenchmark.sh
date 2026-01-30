#!/bin/bash

cd benchmark

mkdir -p build
cd build

cmake -DBENCHMARK_DOWNLOAD_DEPENDENCIES=ON -DBENCHMARK_ENABLE_GTEST_TESTS=OFF -DCMAKE_BUILD_TYPE=Release ..
cmake --build . --config Release
sudo cmake --build . --config Release --target install

cd ..
cd ..

cd QuEST
mkdir -p build
cd build
cmake ..
cmake --build .

cd ..
cd ..
