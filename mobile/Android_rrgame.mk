# ===========================================================================
# q2repro - Quake II RE-RELEASE (kex) game DLL  [OPTIONAL / NOT IN DEFAULT BUILD]
#
# Translated from subprojects/rerelease-game/meson.build. This is the large
# C++ game logic (baseq2 + rogue + xatrix + ctf + bots) that provides the
# modern re-release gameplay. The engine prefers it: gamedll.c tries
# "game_<CPUSTRING>.so" before falling back to "game<CPUSTRING>.so".
#
# !!! PREREQUISITES - this module will NOT build until these are satisfied:
#   1. The rerelease game depends on two external libraries that ship only as
#      meson .wrap files (subprojects/rerelease-game/subprojects/fmt.wrap and
#      jsoncpp.wrap) and are NOT present in the cloned tree. Vendor fmt and
#      jsoncpp sources (or add prebuilt static libs) and point the include
#      paths / static libs below at them.
#   2. It is C++17 and pulls libc++; confirm APP_STL := c++_shared in the app
#      Application.mk.
#
# Because of (1) this makefile is intentionally left OUT of the default
# include list in opentouch/src/main/jni/Android.mk. Enable it there only
# after the dependencies are in place.
# ===========================================================================

LOCAL_PATH := $(call my-dir)/../subprojects/rerelease-game

include $(CLEAR_VARS)

LOCAL_MODULE := q2repro_rrgame

LOCAL_CFLAGS   := -DHAVE_CONFIG_H -DNO_FMT_SOURCE
LOCAL_CPPFLAGS := -std=c++17 -fms-extensions \
                  -Wno-narrowing -Wno-sign-compare -Wno-class-memaccess

LOCAL_C_INCLUDES := $(LOCAL_PATH)/rerelease \
                    $(call my-dir) \
                    # TODO: add fmt and jsoncpp include dirs once vendored:
                    # $(LOCAL_PATH)/subprojects/fmt/include \
                    # $(LOCAL_PATH)/subprojects/jsoncpp/include \

# config.h for this module lives in mobile/ as rerelease_config.h; expose it
# under the name the sources expect.
LOCAL_CFLAGS += -include $(call my-dir)/rerelease_config.h

RR_SRC := \
    rerelease/cg_main.cpp rerelease/cg_screen.cpp \
    rerelease/g_ai.cpp rerelease/g_chase.cpp rerelease/g_cmds.cpp \
    rerelease/g_combat.cpp rerelease/g_func.cpp rerelease/g_items.cpp \
    rerelease/g_main.cpp rerelease/g_misc.cpp rerelease/g_monster.cpp \
    rerelease/g_phys.cpp rerelease/g_save.cpp rerelease/g_spawn.cpp \
    rerelease/g_svcmds.cpp rerelease/g_target.cpp rerelease/g_trigger.cpp \
    rerelease/g_turret.cpp rerelease/g_utils.cpp rerelease/g_weapon.cpp \
    rerelease/m_actor.cpp rerelease/m_arachnid.cpp rerelease/m_berserk.cpp \
    rerelease/m_boss2.cpp rerelease/m_boss3.cpp rerelease/m_boss31.cpp \
    rerelease/m_boss32.cpp rerelease/m_brain.cpp rerelease/m_chick.cpp \
    rerelease/m_flipper.cpp rerelease/m_float.cpp rerelease/m_flyer.cpp \
    rerelease/m_gladiator.cpp rerelease/m_guardian.cpp rerelease/m_guncmdr.cpp \
    rerelease/m_gunner.cpp rerelease/m_hover.cpp rerelease/m_infantry.cpp \
    rerelease/m_insane.cpp rerelease/m_medic.cpp rerelease/m_move.cpp \
    rerelease/m_mutant.cpp rerelease/m_parasite.cpp rerelease/m_shambler.cpp \
    rerelease/m_soldier.cpp rerelease/m_supertank.cpp rerelease/m_tank.cpp \
    rerelease/p_client.cpp rerelease/p_hud.cpp rerelease/p_move.cpp \
    rerelease/p_trail.cpp rerelease/p_view.cpp rerelease/p_weapon.cpp \
    rerelease/q_std.cpp \
    rerelease/bots/bot_debug.cpp rerelease/bots/bot_exports.cpp \
    rerelease/bots/bot_think.cpp rerelease/bots/bot_utils.cpp \
    rerelease/ctf/g_ctf.cpp rerelease/ctf/p_ctf_menu.cpp \
    rerelease/rogue/g_rogue_combat.cpp rerelease/rogue/g_rogue_func.cpp \
    rerelease/rogue/g_rogue_items.cpp rerelease/rogue/g_rogue_misc.cpp \
    rerelease/rogue/g_rogue_monster.cpp rerelease/rogue/g_rogue_newai.cpp \
    rerelease/rogue/g_rogue_newdm.cpp rerelease/rogue/g_rogue_newfnc.cpp \
    rerelease/rogue/g_rogue_newtarg.cpp rerelease/rogue/g_rogue_newtrig.cpp \
    rerelease/rogue/g_rogue_newweap.cpp rerelease/rogue/g_rogue_phys.cpp \
    rerelease/rogue/g_rogue_spawn.cpp rerelease/rogue/g_rogue_sphere.cpp \
    rerelease/rogue/g_rogue_utils.cpp rerelease/rogue/m_rogue_carrier.cpp \
    rerelease/rogue/m_rogue_stalker.cpp rerelease/rogue/m_rogue_turret.cpp \
    rerelease/rogue/m_rogue_widow.cpp rerelease/rogue/m_rogue_widow2.cpp \
    rerelease/rogue/p_rogue_weapon.cpp rerelease/rogue/rogue_dm_ball.cpp \
    rerelease/rogue/rogue_dm_tag.cpp \
    rerelease/xatrix/g_xatrix_func.cpp rerelease/xatrix/g_xatrix_items.cpp \
    rerelease/xatrix/g_xatrix_misc.cpp rerelease/xatrix/g_xatrix_monster.cpp \
    rerelease/xatrix/g_xatrix_target.cpp rerelease/xatrix/g_xatrix_weapon.cpp \
    rerelease/xatrix/m_xatrix_fixbot.cpp rerelease/xatrix/m_xatrix_gekk.cpp \
    rerelease/xatrix/p_xatrix_weapon.cpp \

LOCAL_SRC_FILES := $(RR_SRC)

# TODO: link vendored fmt / jsoncpp once available:
# LOCAL_STATIC_LIBRARIES := fmt jsoncpp
LOCAL_LDLIBS := -ldl -llog

include $(BUILD_SHARED_LIBRARY)
