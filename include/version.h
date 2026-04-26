#pragma once

// Overridden by release.yml on tag push; otherwise stays as -dev.
#ifndef FIRMWARE_VERSION
  #define FIRMWARE_VERSION "1.0.0-dev"
#endif

#ifndef FIRMWARE_BUILD_DATE
  #define FIRMWARE_BUILD_DATE __DATE__ " " __TIME__
#endif

#ifndef FIRMWARE_BOARD
  #define FIRMWARE_BOARD "unknown"
#endif
