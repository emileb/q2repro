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

#include "SDL.h"

// q2pro's entry point, renamed to main_android on Android (see src/unix/system.c)
extern int main_android(int argc, char **argv);

// SDL internal: inject a keyboard event into the SDL event queue, which q2pro's
// SDL input loop consumes on the engine thread (same approach as the other engines).
extern int SDL_SendKeyboardKey(Uint8 state, SDL_Scancode scancode);

/* ------------------------------------------------------------------------- */
/* Engine boot. OpenTouch runs this on a dedicated engine thread and expects
 * it to block running the engine. Just call q2pro's (renamed) main, which does
 * Qcommon_Init and the Qcommon_Frame loop itself. */
void PortableInit(int argc, const char **argv)
{
    LOGI("q2repro PortableInit");
    main_android(argc, (char **)argv);
}

/* Inject a console command (used by menus, weapon wheel, quick actions...). */
void PortableCommand(const char *cmd)
{
    Cbuf_AddText(&cmd_buffer, cmd);
    Cbuf_AddText(&cmd_buffer, "\n");
}

void PortableBackButton(void)
{
    /* Escape: q2pro opens the menu when none is up, and backs out otherwise.
     * There is no "togglemenu" command in q2pro, so send the key instead. */
    PortableKeyEvent(1, SDL_SCANCODE_ESCAPE, 0);
    PortableKeyEvent(0, SDL_SCANCODE_ESCAPE, 0);
}

/* ------------------------------------------------------------------------- */
/* Input bridge - TODO: implement against q2pro client input.
 * These are no-op stubs for now so the library links and boots. */

int PortableKeyEvent(int state, int code, int unitcode)
{
    (void)unitcode;
    SDL_SendKeyboardKey(state ? SDL_PRESSED : SDL_RELEASED, (SDL_Scancode)code);
    return 0;
}

void PortableAction(int state, int action)
{
    LOGI("PortableAction %d %d", state, action);

    // Menu navigation: translate the menu actions to the keyboard keys q2pro's
    // menu system expects. Order matches PORT_ACT_MENU_UP .. PORT_ACT_MENU_ABORT.
    if (action >= PORT_ACT_MENU_UP && action <= PORT_ACT_MENU_ABORT)
    {
        static const SDL_Scancode sdl_code[] = {
            SDL_SCANCODE_UP, SDL_SCANCODE_DOWN, SDL_SCANCODE_LEFT, SDL_SCANCODE_RIGHT,
            SDL_SCANCODE_RETURN, SDL_SCANCODE_ESCAPE, SDL_SCANCODE_Y, SDL_SCANCODE_N
        };
        PortableKeyEvent(state, sdl_code[action - PORT_ACT_MENU_UP], 0);
        return;
    }

    // Hardware "back"/menu button: ESCAPE toggles the q2pro menu.
    if (action == PORT_ACT_MENU_SHOW)
    {
        PortableKeyEvent(state, SDL_SCANCODE_ESCAPE, 0);
        return;
    }

    /* TODO: game actions (movement / attack / weapons / etc.) not wired yet. */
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
    return TS_MENU;
}
