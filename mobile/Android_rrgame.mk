# q2repro - re-release (kex) C++ game DLL (libq2repro_rrgame.so), engine-preferred.
# Deps vendored in mobile/: fmt 11.0.2 (header-only), jsoncpp 1.9.5 (compiled in).

LOCAL_RRMK_DIR := $(call my-dir)
LOCAL_PATH     := $(LOCAL_RRMK_DIR)/../subprojects/rerelease-game

include $(CLEAR_VARS)

LOCAL_MODULE := q2repro_rrgame

# FMT_HEADER_ONLY+NO_FMT_SOURCE: fmt inline, no format.cc. KEX_*: export GetGameAPI.
LOCAL_CFLAGS := -DNO_FMT_SOURCE -DFMT_HEADER_ONLY \
                -DKEX_Q2_GAME -DKEX_Q2GAME_EXPORTS -DKEX_Q2GAME_DYNAMIC

# exceptions + RTTI: the game and jsoncpp need them; NDK disables both by default
LOCAL_CPPFLAGS := -std=c++17 -fms-extensions -fexceptions -frtti \
                  -Wno-narrowing -Wno-sign-compare -Wno-class-memaccess -Wno-array-bounds

LOCAL_C_INCLUDES := $(LOCAL_PATH)/rerelease \
                    $(LOCAL_RRMK_DIR)/fmt/include \
                    $(LOCAL_RRMK_DIR)/jsoncpp/include \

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

# jsoncpp lives under mobile/ (one level up from subprojects/rerelease-game)
JSONCPP_SRC := \
    ../../mobile/jsoncpp/src/json_reader.cpp \
    ../../mobile/jsoncpp/src/json_value.cpp \
    ../../mobile/jsoncpp/src/json_writer.cpp \

LOCAL_SRC_FILES := $(RR_SRC) $(JSONCPP_SRC)

LOCAL_LDLIBS := -ldl -llog

include $(BUILD_SHARED_LIBRARY)
