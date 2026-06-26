/* config.h for the re-release (kex) C++ game DLL on Android.
 * Equivalent of the configure_file() at the end of
 * subprojects/rerelease-game/meson.build. */
#ifndef Q2REPRO_RERELEASE_CONFIG_H
#define Q2REPRO_RERELEASE_CONFIG_H

#if defined(__aarch64__)
#define CPUSTRING   "arm64"
#elif defined(__arm__)
#define CPUSTRING   "arm"
#else
#define CPUSTRING   "unknown"
#endif

#define REVISION    0
#define VERSION     "android"

#endif
