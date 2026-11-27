#!/bin/sh
set -e
if test "$CONFIGURATION" = "Debug"; then :
  cd /Users/mihaelzec/Documents/OpenGLProject1/opengl-sdl3-cmake/build-xcode/_deps/sdl3-subbuild
  /opt/homebrew/bin/cmake -E echo_append
  /opt/homebrew/bin/cmake -E touch /Users/mihaelzec/Documents/OpenGLProject1/opengl-sdl3-cmake/build-xcode/_deps/sdl3-subbuild/sdl3-populate-prefix/src/sdl3-populate-stamp/$CONFIGURATION$EFFECTIVE_PLATFORM_NAME/sdl3-populate-patch_disconnected
fi

