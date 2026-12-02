#!/bin/sh
set -e
if test "$CONFIGURATION" = "Debug"; then :
  cd /Users/mihaelzec/Documents/OpenGLApp/opengl-sdl3-cmake/build-xcode/_deps/sdl3-src
  /opt/homebrew/bin/cmake -Dcan_fetch=YES -DCMAKE_MESSAGE_LOG_LEVEL=VERBOSE -P /Users/mihaelzec/Documents/OpenGLApp/opengl-sdl3-cmake/build-xcode/_deps/sdl3-subbuild/sdl3-populate-prefix/tmp/sdl3-populate-gitupdate.cmake
fi

