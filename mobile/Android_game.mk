# ===========================================================================
# q2repro - baseq2 game logic (the classic C game DLL)
#
# Translated from the meson shared_library('game' + cpu, game_src, ...).
# Built as a standalone shared object that the engine loads at runtime via
# Sys_LoadLibrary(). q2repro looks for "game<CPUSTRING>.so" (e.g. gamearm64.so)
# in the game directory, so the launcher is responsible for placing/renaming
# this module's output (libq2repro_game.so) accordingly - same pattern the
# other engines use for their game DLLs.
# ===========================================================================

LOCAL_PATH := $(call my-dir)/..

include $(CLEAR_VARS)

LOCAL_MODULE := q2repro_game

# Game DLL is built without USE_CLIENT/USE_REF and against the old game API.
LOCAL_CFLAGS := -DHAVE_CONFIG_H -D_GNU_SOURCE \
                -DQ2PROTO_CONFIG_H=\"common/q2proto_config.h\" \
                -fms-extensions -fsigned-char -Wno-microsoft-anon-tag

LOCAL_C_INCLUDES := $(LOCAL_PATH)/inc \
                    $(LOCAL_PATH)/q2proto/inc \
                    $(LOCAL_PATH)/mobile \

GAME_SRC := \
    src/game/g_ai.c \
    src/game/g_chase.c \
    src/game/g_cmds.c \
    src/game/g_combat.c \
    src/game/g_func.c \
    src/game/g_items.c \
    src/game/g_main.c \
    src/game/g_misc.c \
    src/game/g_monster.c \
    src/game/g_phys.c \
    src/game/g_ptrs.c \
    src/game/g_save.c \
    src/game/g_spawn.c \
    src/game/g_svcmds.c \
    src/game/g_target.c \
    src/game/g_trigger.c \
    src/game/g_turret.c \
    src/game/g_utils.c \
    src/game/g_weapon.c \
    src/game/m_actor.c \
    src/game/m_berserk.c \
    src/game/m_boss2.c \
    src/game/m_boss31.c \
    src/game/m_boss32.c \
    src/game/m_boss3.c \
    src/game/m_brain.c \
    src/game/m_chick.c \
    src/game/m_flipper.c \
    src/game/m_float.c \
    src/game/m_flyer.c \
    src/game/m_gladiator.c \
    src/game/m_gunner.c \
    src/game/m_hover.c \
    src/game/m_infantry.c \
    src/game/m_insane.c \
    src/game/m_medic.c \
    src/game/m_move.c \
    src/game/m_mutant.c \
    src/game/m_parasite.c \
    src/game/m_soldier.c \
    src/game/m_supertank.c \
    src/game/m_tank.c \
    src/game/p_client.c \
    src/game/p_hud.c \
    src/game/p_trail.c \
    src/game/p_view.c \
    src/game/p_weapon.c \
    src/shared/base85.c \
    src/shared/m_flash.c \
    src/shared/shared.c \

LOCAL_SRC_FILES := $(GAME_SRC)

LOCAL_LDLIBS := -ldl -llog -lz

include $(BUILD_SHARED_LIBRARY)
