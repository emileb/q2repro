/*
 * config.h - Android/NDK build configuration for q2repro.
 *
 * This is the hand-written equivalent of the file meson normally generates
 * via configure_file() in the top-level meson.build. The values here mirror
 * the feature set selected by the Android.mk files in this folder. If you
 * enable/disable a source group in the makefiles, update the matching
 * USE_* switch below (and vice-versa) or the build will not be consistent.
 *
 * Reference: opentouch/src/main/jni/Quake/q2repro/meson.build (config.set* calls)
 */
#ifndef Q2REPRO_ANDROID_CONFIG_H
#define Q2REPRO_ANDROID_CONFIG_H

/* ---- per-ABI identifier (meson cpuremap: aarch64 -> "arm64") ------------- */
#if defined(__aarch64__)
#define CPUSTRING       "arm64"
#elif defined(__arm__)
#define CPUSTRING       "arm"
#elif defined(__x86_64__)
#define CPUSTRING       "x86_64"
#elif defined(__i386__)
#define CPUSTRING       "x86"
#else
#define CPUSTRING       "unknown"
#endif

#define REVISION        4601
#define VERSION         "r4601~android"
#define BUILDSTRING     "Android"

#define BASEGAME        "baseq2"
#define DEFGAME         ""

#define DATADIR         "."
#define LIBDIR          "."
#define HOMEDIR         ""

#define R_TEXTURE_FORMATS   "tga png"
#define VID_GEOMETRY        "640x480"
#define VID_MODELIST        "640x480 800x600 1024x768"

/* Renderer runs against a GL ES1 context (through gl4es), like the other
 * OpenTouch Quake engines. */
#define DEFGLPROFILE        "es1"
/* USE_GLES intentionally NOT defined: indices are always 32-bit and the renderer
 * down-converts per-batch to 16-bit at draw time on contexts without UINT index
 * support (GLES1). See glIndex_t in gl.h and GL_DrawIndexed in tess.c. */

/* ---- features enabled for the Android client ---------------------------- */
#define USE_ZLIB            1
#define USE_PNG             1
/* USE_JPG left undefined: images.c's JPEG path requires libjpeg-turbo's
 * JCS_EXT_RGBA, which OpenTouch's classic jpeg8d does not provide. Quake 2
 * assets are pcx/wal/tga/png, so JPEG support is not needed. */
#define USE_TGA             1
/* USE_CURL left undefined: the prebuilt libcurl.a is built against a newer
 * OpenSSL than OpenTouch's ssl_static (missing SSL_CTX_set_ciphersuites etc.),
 * so HTTP asset downloads are disabled for now. Re-enable once a matching
 * OpenSSL is available; then restore http.c + curl/ssl/cert libs below. */
#define USE_SDL             USE_CLIENT  /* src/unix/video/sdl.c */
#define USE_OPENAL          1   /* src/client/sound/al.c, qal.c */
#define USE_SNDDMA          1   /* src/client/sound/dma.c, src/unix/sound/sdl.c */
#define USE_UI              1   /* src/client/ui menus + mobile/q2pro.menu.c */

#define USE_MD3             1
#define USE_MD5             1
#define USE_MVD_SERVER      1   /* src/server/mvd.c */
#define USE_MVD_CLIENT      1   /* src/server/mvd/{client,game,parse}.c */
#define USE_SAVEGAMES       1   /* src/server/save.c */
#define USE_AUTOREPLY       1
#define USE_PROTOCOL_EXTENSIONS 1

/* ---- features disabled for the Android client --------------------------- */
/* IMPORTANT: disabled features must be left UNDEFINED, not "#define ... 0".
 * q2pro mixes "#ifdef USE_X" and "#if USE_X" checks (matching meson, which
 * only emits the macro when the feature is on), so a 0 define would still
 * read as enabled under #ifdef. Listed here as comments for documentation:
 *   USE_DEBUG, USE_FPS, USE_ICMP, USE_SYSCON (no tty), USE_AVCODEC (no ffmpeg),
 *   USE_CLIENT_GTV, USE_TESTS, USE_MEMORY_TRACES, USE_PACKETDUP
 */

/* ---- endian / host capability probes ------------------------------------ */
#define USE_LITTLE_ENDIAN   1
#define HAVE_MALLOC_H       1
/* HAVE_BACKTRACE left undefined: execinfo.h only on very recent bionic */

/* bionic does not provide the glibc DTTOIF() dirent.h macro (used in
 * src/unix/system.c). It simply maps d_type to the st_mode type bits. */
#ifndef DTTOIF
#define DTTOIF(dirtype)     ((dirtype) << 12)
#endif

/* string.h helpers: leave undefined so q2pro uses its own portable
 * fallbacks. bionic availability varies with API level (minSdk is 19),
 * so don't rely on memccpy/strchrnul/strnlen being present. */
/* #undef HAVE_MEMCCPY  */
/* #undef HAVE_STRCHRNUL */
/* #undef HAVE_STRNLEN  */

#endif /* Q2REPRO_ANDROID_CONFIG_H */
