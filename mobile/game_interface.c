/*
 * game_interface.c - OpenTouch <-> q2repro glue (Android).
 *
 * This is the bridge between OpenTouch's touch/JNI input layer
 * (Clibs_OpenTouch/game_interface.h, implemented for the JNI side in
 * Clibs_OpenTouch/quake/android_jni.cpp) and the q2repro engine.
 *
 * STATUS: build scaffold. Every Portable* entry point required by
 * game_interface.h is defined here so the engine shared library links, and
 * the engine boot + console-command + simple key paths are wired to real
 * q2pro APIs (Qcommon_Init/Qcommon_Frame/Cbuf_AddText). The on-screen
 * touch-control input mapping (movement / look / mouse / actions) is left as
 * TODO - it needs q2pro client internals (cl.viewangles, usercmd, the key
 * binding system) and must be tuned on-device, exactly like the equivalent
 * file was developed for the other engines (see ironwail/mobile/game_interface.c
 * for the reference pattern).
 */

#include "shared/shared.h"
#include "common/common.h"
#include "common/cmd.h"

#include "game_interface.h"   /* Clibs_OpenTouch - Portable* contract + LOGI */

/* q2pro engine entry points (verified in inc/common/common.h, inc/common/cmd.h) */
extern void Qcommon_Init(int argc, char **argv);
extern void Qcommon_Frame(void);

/* ------------------------------------------------------------------------- */
/* Engine boot. OpenTouch runs this on a dedicated engine thread and expects
 * it to block running the game loop (matches main() in src/unix/system.c). */
void PortableInit(int argc, const char **argv)
{
    LOGI("q2repro PortableInit");
    Qcommon_Init(argc, (char **)argv);
    for (;;) {
        Qcommon_Frame();
    }
}

/* Inject a console command (used by menus, weapon wheel, quick actions...). */
void PortableCommand(const char *cmd)
{
    Cbuf_AddText(&cmd_buffer, cmd);
    Cbuf_AddText(&cmd_buffer, "\n");
}

void PortableBackButton(void)
{
    /* Q2 escape -> menu / back */
    PortableCommand("togglemenu");
}

/* ------------------------------------------------------------------------- */
/* Input bridge - TODO: implement against q2pro client input.
 * These are no-op stubs for now so the library links and boots. */

int PortableKeyEvent(int state, int code, int unitcode)
{
    /* TODO: forward to the SDL keyboard queue / q2pro Key_Event, like the
     * other engines' glue does. */
    (void)state; (void)code; (void)unitcode;
    return 0;
}

void PortableAction(int state, int action)
{
    /* TODO: map ACT_* (port_act_defs.h) to +attack/+jump/+use/etc. */
    (void)state; (void)action;
}

void PortableMove(float fwd, float strafe)      { (void)fwd; (void)strafe; }
void PortableMoveFwd(float fwd)                 { (void)fwd; }
void PortableMoveSide(float strafe)             { (void)strafe; }
void PortableLookPitch(int mode, float pitch)   { (void)mode; (void)pitch; }
void PortableLookYaw(int mode, float yaw)       { (void)mode; (void)yaw; }
void PortableMouse(float dx, float dy)          { (void)dx; (void)dy; }
void PortableMouseAbs(float x, float y)         { (void)x; (void)y; }
void PortableMouseButton(int state, int button, float dx, float dy)
{
    (void)state; (void)button; (void)dx; (void)dy;
}
/* PortableAutomapControl() and isPlayerRunning() are provided by the shared
 * Clibs_OpenTouch quake glue (touch_interface.cpp / android_jni_inc.cpp), so
 * they are intentionally NOT defined here. */

int PortableShowKeyboard(void)                  { return 0; }
bool PortableSetAlwaysRun(bool run)             { (void)run; return false; }

/* Tells the touch layer which control set to show. TODO: return TS_MENU /
 * TS_CONSOLE / TS_GAME based on q2pro client state (cls.key_dest). */
touchscreemode_t PortableGetScreenMode(void)
{
    return TS_GAME;
}
