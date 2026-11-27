#!/bin/sh
set -e
if test "$CONFIGURATION" = "Debug"; then :
  cd /Users/mihaelzec/Documents/OpenGLProject1/opengl-sdl3-cmake/build-xcode/_deps/sdl3-src
  /opt/homebrew/bin/cmake -Dcan_fetch=NO -DCMAKE_MESSAGE_LOG_LEVEL=VERBOSE -P /Users/mihaelzec/Documents/OpenGLProject1/opengl-sdl3-cmake/build-xcode/_deps/sdl3-subbuild/sdl3-populate-prefix/tmp/sdl3-populate-gitupdate.cmake
  /opt/homebrew/bin/cmake -E touch /Users/mihaelzec/Documents/OpenGLProject1/opengl-sdl3-cmake/build-xcode/_deps/sdl3-subbuild/sdl3-populate-prefix/src/sdl3-populate-stamp/$CONFIGURATION$EFFECTIVE_PLATFORM_NAME/sdl3-populate-update_disconnected
fi

