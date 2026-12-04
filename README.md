## First time running (if the build/ folder doesn't exist or after cloning the repo):
------------------------------------------------------------------------
cd opengl-sdl3-cmake
cmake -B build && cmake --build build --parallel --target run
------------------------------------------------------------------------
## Multiple runs (after the initial configuration):
------------------------------------------------------------------------
cd opengl-sdl3-cmake
cmake --build build --parallel --target run
------------------------------------------------------------------------
