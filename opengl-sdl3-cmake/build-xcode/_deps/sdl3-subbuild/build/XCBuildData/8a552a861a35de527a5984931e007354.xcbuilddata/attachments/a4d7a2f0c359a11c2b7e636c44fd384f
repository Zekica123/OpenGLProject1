#!/bin/sh
set -e
if test "$CONFIGURATION" = "Debug"; then :
  cd /Users/mihaelzec/Documents/OpenGLProject1/opengl-sdl3-cmake/build-xcode/_deps/sdl3-subbuild
  /opt/homebrew/bin/cmake -Dcfgdir=/$CONFIGURATION$EFFECTIVE_PLATFORM_NAME -P /Users/mihaelzec/Documents/OpenGLProject1/opengl-sdl3-cmake/build-xcode/_deps/sdl3-subbuild/sdl3-populate-prefix/tmp/sdl3-populate-mkdirs.cmake
  /opt/homebrew/bin/cmake -E touch /Users/mihaelzec/Documents/OpenGLProject1/opengl-sdl3-cmake/build-xcode/_deps/sdl3-subbuild/sdl3-populate-prefix/src/sdl3-populate-stamp/$CONFIGURATION$EFFECTIVE_PLATFORM_NAME/sdl3-populate-mkdir
fi

