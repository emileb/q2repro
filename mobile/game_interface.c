// game_interface.c - OpenTouch <-> q2repro glue (Android).
// Defines the Portable* entry points (Clibs_OpenTouch/game_interface.h).
// Boot + console commands + menu input wired; game-action input still TODO.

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

// queue a console command
void PortableCommand(const char *cmd)
{
    Cbuf_AddText(&cmd_buffer, cmd);
    Cbuf_AddText(&cmd_buffer, "\n");
}

void PortableBackButton(void)
{
    // q2pro has no "togglemenu"; Escape opens/closes the menu
    PortableKeyEvent(1, SDL_SCANCODE_ESCAPE, 0);
    PortableKeyEvent(0, SDL_SCANCODE_ESCAPE, 0);
}

int PortableKeyEvent(int state, int code, int unitcode)
{
    (void)unitcode;
    SDL_SendKeyboardKey(state ? SDL_PRESSED : SDL_RELEASED, (SDL_Scancode)code);
    return 0;
}

void PortableAction(int state, int action)
{
    LOGI("PortableAction %d %d", state, action);

    // menu actions -> keys (order = PORT_ACT_MENU_UP..ABORT)
    if (action >= PORT_ACT_MENU_UP && action <= PORT_ACT_MENU_ABORT)
    {
        static const SDL_Scancode sdl_code[] = {
            SDL_SCANCODE_UP, SDL_SCANCODE_DOWN, SDL_SCANCODE_LEFT, SDL_SCANCODE_RIGHT,
            SDL_SCANCODE_RETURN, SDL_SCANCODE_ESCAPE, SDL_SCANCODE_Y, SDL_SCANCODE_N
        };
        PortableKeyEvent(state, sdl_code[action - PORT_ACT_MENU_UP], 0);
        return;
    }

    // hardware back button -> Escape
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
// PortableAutomapControl() and isPlayerRunning() come from the Clibs quake glue

int PortableShowKeyboard(void)                  { return 0; }
bool PortableSetAlwaysRun(bool run)             { (void)run; return false; }

// TODO: return TS_GAME/TS_CONSOLE based on cls.key_dest
touchscreemode_t PortableGetScreenMode(void)
{
    return TS_MENU;
}
