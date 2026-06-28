// config.h - Android/NDK build config for q2repro (hand-written equivalent of
// meson's generated config). Keep USE_* in sync with the Android.mk source groups.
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

#define DEFGLPROFILE        "es1"   // default; EngineOptions spinner overrides via gl_profile
// USE_GLES left undefined: 32-bit indices, down-converted to 16-bit on GLES1 at draw time

/* ---- features enabled for the Android client ---------------------------- */
#define USE_ZLIB            1
#define USE_PNG             1
#define USE_JPG             1   /* libjpeg-turbo (JCS_EXT_RGBA); see Clibs_OpenTouch/libjpeg-turbo */
#define USE_TGA             1
// USE_CURL undefined: prebuilt libcurl.a vs older ssl_static mismatch (HTTP disabled)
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
#define USE_AVCODEC         1   /* src/client/cin.c: FFmpeg cinematics (.ogv/.cin) */

// Disabled features must stay UNDEFINED, never "#define X 0" (q2pro uses #ifdef X).
// Off here: USE_DEBUG, USE_FPS, USE_ICMP, USE_SYSCON, USE_CLIENT_GTV,
// USE_TESTS, USE_MEMORY_TRACES, USE_PACKETDUP

/* ---- endian / host capability probes ------------------------------------ */
#define USE_LITTLE_ENDIAN   1
#define HAVE_MALLOC_H       1
/* HAVE_BACKTRACE left undefined: execinfo.h only on very recent bionic */

// bionic lacks glibc's DTTOIF() (used in src/unix/system.c)
#ifndef DTTOIF
#define DTTOIF(dirtype)     ((dirtype) << 12)
#endif

// HAVE_MEMCCPY/STRCHRNUL/STRNLEN left undefined: use q2pro fallbacks (vary by API level)

#endif /* Q2REPRO_ANDROID_CONFIG_H */
