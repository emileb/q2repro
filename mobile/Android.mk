# ===========================================================================
# q2repro (Q2PRO-based Quake II port) - Android/NDK engine build
#
# Hand-translated from the upstream meson.build. Source groups below mirror
# the meson variables (common_src / client_src / refresh_src / ui_src) plus the
# conditional additions selected by mobile/config.h. Keep the two in sync.
#
# Game logic (baseq2) is built as a separate shared library - see
# Android_game.mk. The optional re-release C++ game lives in Android_rrgame.mk.
# ===========================================================================

LOCAL_PATH := $(call my-dir)/..

include $(CLEAR_VARS)

LOCAL_MODULE := q2repro

# HAVE_CONFIG_H pulls in mobile/config.h via inc/shared/shared.h.
# Q2PROTO_CONFIG_H points the vendored q2proto at inc/common/q2proto_config.h.
# USE_CLIENT/USE_REF match the meson executable('q2repro', ...) c_args.
LOCAL_CFLAGS := -DHAVE_CONFIG_H -D_GNU_SOURCE \
                -DQ2PROTO_CONFIG_H=\"common/q2proto_config.h\" \
                -DUSE_CLIENT=1 -DUSE_REF=1 \
                -DENGINE_NAME=\"q2repro\" \
                -fms-extensions -fsigned-char -Wno-microsoft-anon-tag

# q2repro's own headers MUST come first: the OpenTouch tree contains other
# config.h files (e.g. AudioLibs_OpenTouch/openal/include/config.h) that would
# otherwise shadow mobile/config.h for the quoted #include "config.h".
LOCAL_C_INCLUDES := $(LOCAL_PATH)/mobile \
                    $(LOCAL_PATH)/inc \
                    $(LOCAL_PATH)/q2proto/inc \
                    $(SDL_INCLUDE_PATHS) \
                    $(TOP_DIR) \
                    $(TOP_DIR)/MobileTouchControls \
                    $(TOP_DIR)/MobileTouchControls/libpng \
                    $(TOP_DIR)/Clibs_OpenTouch \
                    $(TOP_DIR)/Clibs_OpenTouch/jpeg8d \
                    $(TOP_DIR)/Clibs_OpenTouch/quake \
                    $(TOP_DIR)/Clibs_OpenTouch/curl/arm64-v8a/include \
                    $(TOP_DIR)/AudioLibs_OpenTouch/openal-soft/src/main/jni/openal/include \

# ---- common (engine core, shared by client + dedicated server) ------------
COMMON_SRC := \
    src/common/bsp.c \
    src/common/cmd.c \
    src/common/cmodel.c \
    src/common/common.c \
    src/common/crc.c \
    src/common/cvar.c \
    src/common/error.c \
    src/common/field.c \
    src/common/fifo.c \
    src/common/files.c \
    src/common/game3_convert.c \
    src/common/game3_pmove/new.c \
    src/common/game3_pmove/old.c \
    src/common/natsort.c \
    src/common/hash_map.c \
    src/common/loc.c \
    src/common/math.c \
    src/common/mdfour.c \
    src/common/msg.c \
    src/common/net/chan.c \
    src/common/net/net.c \
    src/common/pmove.c \
    src/common/prompt.c \
    src/common/q2proto_shared.c \
    src/common/sizebuf.c \
    src/common/steam.c \
    src/common/utils.c \
    src/common/zone.c \
    src/common/mapdb.c \
    src/common/q2proto-glue.c \
    src/common/q2proto-packing.c \
    src/shared/shared.c \
    src/unix/system.c \
    src/unix/hunk.c \

# USE_MVD_SERVER / USE_MVD_CLIENT / USE_SAVEGAMES
COMMON_SRC += \
    src/server/mvd.c \
    src/server/mvd/client.c \
    src/server/mvd/game.c \
    src/server/mvd/parse.c \
    src/server/save.c \

# ---- vendored q2proto (in-tree subproject, always part of common) ---------
Q2PROTO_SRC := \
    q2proto/src/q2proto_client.c \
    q2proto/src/q2proto_coords.c \
    q2proto/src/q2proto_crc.c \
    q2proto/src/q2proto_error.c \
    q2proto/src/q2proto_internal_common.c \
    q2proto/src/q2proto_internal_debug.c \
    q2proto/src/q2proto_internal_download.c \
    q2proto/src/q2proto_internal_fmt.c \
    q2proto/src/q2proto_internal_maybe_zpacket.c \
    q2proto/src/q2proto_internal_packing.c \
    q2proto/src/q2proto_multicast.c \
    q2proto/src/q2proto_proto_kex.c \
    q2proto/src/q2proto_proto_q2pro_extdemo.c \
    q2proto/src/q2proto_proto_q2pro.c \
    q2proto/src/q2proto_proto_q2repro.c \
    q2proto/src/q2proto_proto_r1q2.c \
    q2proto/src/q2proto_proto_vanilla.c \
    q2proto/src/q2proto_protocol.c \
    q2proto/src/q2proto_server.c \
    q2proto/src/q2proto_solid.c \
    q2proto/src/q2proto_sound.c \
    q2proto/src/q2proto_string.c \

# ---- client (cl_*, server-as-listen, sound, ui, platform video) -----------
CLIENT_SRC := \
    src/client/ascii.c \
    src/client/cgame.c \
    src/client/cgame_classic.c \
    src/client/console.c \
    src/client/demo.c \
    src/client/download.c \
    src/client/effects.c \
    src/client/entities.c \
    src/client/input.c \
    src/client/keys.c \
    src/client/locs.c \
    src/client/main.c \
    src/client/newfx.c \
    src/client/parse.c \
    src/client/precache.c \
    src/client/predict.c \
    src/client/refresh.c \
    src/client/screen.c \
    src/client/sound/main.c \
    src/client/sound/mem.c \
    src/client/tent.c \
    src/client/view.c \
    src/client/wheel.c \
    src/common/async.c \
    src/common/gamedll.c \
    src/server/commands.c \
    src/server/entities.c \
    src/server/game.c \
    src/server/game3_proxy/game3_proxy.c \
    src/server/init.c \
    src/server/main.c \
    src/server/send.c \
    src/server/user.c \
    src/server/nav.c \
    src/server/world.c \
    src/shared/base85.c \
    src/shared/m_flash.c \

# USE_CURL disabled (see config.h) -> src/client/http.c omitted
# USE_SDL (video)
CLIENT_SRC += src/unix/video/sdl.c
# USE_OPENAL
CLIENT_SRC += src/client/sound/al.c src/client/sound/qal.c
# USE_SNDDMA (software mixer + SDL output)
CLIENT_SRC += src/client/sound/dma.c src/unix/sound/sdl.c

# USE_UI (menu system + embedded q2pro.menu, pre-generated by embed.py)
UI_SRC := \
    src/client/ui/demos.c \
    src/client/ui/menu.c \
    src/client/ui/playerconfig.c \
    src/client/ui/playermodels.c \
    src/client/ui/script.c \
    src/client/ui/servers.c \
    src/client/ui/mapdb.c \
    src/client/ui/ui.c \
    mobile/q2pro.menu.c \

# ---- refresh (GL renderer, runs on a GLES1 context via gl4es) -------------
REFRESH_SRC := \
    src/refresh/draw.c \
    src/refresh/hq2x.c \
    src/refresh/images.c \
    src/refresh/legacy.c \
    src/refresh/main.c \
    src/refresh/mesh.c \
    src/refresh/models.c \
    src/refresh/qgl.c \
    src/refresh/shader.c \
    src/refresh/sky.c \
    src/refresh/state.c \
    src/refresh/surf.c \
    src/refresh/tess.c \
    src/refresh/texture.c \
    src/refresh/world.c \
    src/refresh/debug.c \
    src/refresh/debug_text.c \

LOCAL_SRC_FILES := $(COMMON_SRC) $(Q2PROTO_SRC) $(CLIENT_SRC) $(UI_SRC) $(REFRESH_SRC) \
                   mobile/game_interface.c \
                   ../../Clibs_OpenTouch/quake/android_jni.cpp \
                   ../../Clibs_OpenTouch/quake/touch_interface.cpp \
                   ../../Clibs_OpenTouch/touch_interface_base.cpp \

# qal.c's default sound path binds the built-in OpenAL symbols directly
# (func->builtin = alGenBuffers ...), so OpenAL Soft is linked here rather
# than dlopen'd. It still falls back to Sys_LoadLibrary when al_device names
# a specific driver.
LOCAL_LDLIBS := -lEGL -ldl -llog -lOpenSLES -lz -lGLESv1_CM
LOCAL_STATIC_LIBRARIES := sigc libzip libpng logwritter libjpeg
LOCAL_SHARED_LIBRARIES := touchcontrols SDL2 SDL2_mixer core_shared saffal openal-soft

include $(BUILD_SHARED_LIBRARY)
