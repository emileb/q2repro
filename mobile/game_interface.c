// game_interface.c - OpenTouch <-> q2repro glue (Android).
// Defines the Portable* entry points (Clibs_OpenTouch/game_interface.h), run on the
// touch thread. Engine-side draining/look lives in client/input.c (CL_AndroidMove);
// PortableGetScreenMode is there too as it needs cls.
//
// Gameplay actions become +/- console commands queued through a thread-safe FIFO and
// run on the engine thread, so q2pro's normal bind path (KeyDown/KeyUp) does the work.

#include "shared/shared.h"
#include "common/common.h"
#include "common/cmd.h"

#include "game_interface.h"   /* Clibs_OpenTouch - Portable* contract + LOGI */
#include "android_input.h"    /* cross-thread state shared with input.c */
#include "SmartToggle.h"

#include "SDL.h"

// q2pro's entry point, renamed to main_android on Android (see src/unix/system.c)
extern int main_android(int argc, char **argv);

// SDL internal: inject a keyboard event consumed by q2pro's SDL input loop.
extern int SDL_SendKeyboardKey(Uint8 state, SDL_Scancode scancode);

// ---- cross-thread state (declared extern in android_input.h) --------------
CStringFIFO android_cmd_fifo;
float android_fwd, android_side;
float android_look_pitch_mouse, android_look_pitch_joy;
float android_look_yaw_mouse, android_look_yaw_joy;

// Queue a console command for the engine thread to run.
static void queueCommand(const char *cmd)
{
    cstr_fifo_push(&android_cmd_fifo, cmd);
}

// Queue a +name / -name press/release command.
static void buttonCommand(int state, const char *name)
{
    char buf[64];
    Q_snprintf(buf, sizeof(buf), "%c%s", state ? '+' : '-', name);
    queueCommand(buf);
}

/* ------------------------------------------------------------------------- */
/* Engine boot. OpenTouch runs this on a dedicated engine thread and expects it
 * to block running the engine; main_android does Qcommon_Init + the frame loop. */
void PortableInit(int argc, const char **argv)
{
    LOGI("q2repro PortableInit");
    cstr_fifo_init(&android_cmd_fifo);
    main_android(argc, (char **)argv);
}

void PortableCommand(const char *cmd)
{
    queueCommand(cmd);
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
    // Custom buttons (quick-commands) -> letter keys, like the other Q2 ports.
    if (action >= PORT_ACT_CUSTOM_0 && action <= PORT_ACT_CUSTOM_17)
    {
        PortableKeyEvent(state, SDL_SCANCODE_H + action - PORT_ACT_CUSTOM_0, 0);
        return;
    }

    // In a menu/console: drive it like a keyboard rather than as game actions.
    touchscreemode_t mode = PortableGetScreenMode();
    if (mode == TS_MENU || mode == TS_CONSOLE || mode == TS_BLANK)
    {
        if (action >= PORT_ACT_MENU_UP && action <= PORT_ACT_MENU_ABORT)
        {
            static const SDL_Scancode sdl_code[] = {
                SDL_SCANCODE_UP, SDL_SCANCODE_DOWN, SDL_SCANCODE_LEFT, SDL_SCANCODE_RIGHT,
                SDL_SCANCODE_RETURN, SDL_SCANCODE_ESCAPE, SDL_SCANCODE_Y, SDL_SCANCODE_N
            };
            PortableKeyEvent(state, sdl_code[action - PORT_ACT_MENU_UP], 0);
        }
        else if (action == PORT_ACT_MENU_SHOW)
        {
            PortableKeyEvent(state, SDL_SCANCODE_ESCAPE, 0);
        }
        else if (action == PORT_ACT_CONSOLE && state)
        {
            queueCommand("toggleconsole");
        }
        return;
    }

    // Direct weapon select: q2pro binds number keys 1-9,0 to weapons by default.
    if (action >= PORT_ACT_WEAP0 && action <= PORT_ACT_WEAP9)
    {
        SDL_Scancode code = (action == PORT_ACT_WEAP0)
                          ? SDL_SCANCODE_0 : SDL_SCANCODE_1 + (action - PORT_ACT_WEAP1);
        PortableKeyEvent(state, code, 0);
        return;
    }

    switch (action)
    {
        // --- continuous (+/-) movement and combat ---
        case PORT_ACT_FWD:          buttonCommand(state, "forward");   break;
        case PORT_ACT_BACK:         buttonCommand(state, "back");      break;
        case PORT_ACT_MOVE_LEFT:    buttonCommand(state, "moveleft");  break;
        case PORT_ACT_MOVE_RIGHT:   buttonCommand(state, "moveright"); break;
        case PORT_ACT_LEFT:         buttonCommand(state, "left");      break;
        case PORT_ACT_RIGHT:        buttonCommand(state, "right");     break;
        case PORT_ACT_LOOK_UP:      buttonCommand(state, "lookup");    break;
        case PORT_ACT_LOOK_DOWN:    buttonCommand(state, "lookdown");  break;
        case PORT_ACT_STRAFE:       buttonCommand(state, "strafe");    break;
        case PORT_ACT_USE:          buttonCommand(state, "use");       break;
        case PORT_ACT_ATTACK:       buttonCommand(state, "attack");    break;
        case PORT_ACT_HOLSTER_WEAPON: buttonCommand(state, "holster"); break;
        case PORT_ACT_USE_WEAPON_WHEEL: buttonCommand(state, "wheel"); break;
        case PORT_ACT_SPEED:
        case PORT_ACT_SPRINT:
        case PORT_ACT_SMART_TOGGLE_RUN: buttonCommand(state, "speed"); break;
        case PORT_ACT_JUMP:
        case PORT_ACT_UP:           buttonCommand(state, "moveup");    break;

        // Crouch supports smart-toggle (tap = toggle, hold = hold), like yquake2.
        case PORT_ACT_DOWN:
        case PORT_ACT_CROUCH:
        case PORT_ACT_TOGGLE_CROUCH:
        {
            static SmartToggle_t crouch;
            static int crouchDown;
            int activate = SmartToggleAction(&crouch, state, crouchDown);
            crouchDown = activate;
            buttonCommand(activate, "movedown");
            break;
        }

        // --- one-shot commands (on press) ---
        case PORT_ACT_NEXT_WEP:  if (state) queueCommand("cl_weapnext"); break;
        case PORT_ACT_PREV_WEP:  if (state) queueCommand("cl_weapprev"); break;
        case PORT_ACT_INVEN:     if (state) queueCommand("inven");       break;
        case PORT_ACT_INVUSE:    if (state) queueCommand("invuse");      break;
        case PORT_ACT_INVDROP:   if (state) queueCommand("invdrop");     break;
        case PORT_ACT_INVPREV:   if (state) queueCommand("invprev");     break;
        case PORT_ACT_INVNEXT:   if (state) queueCommand("invnext");     break;
        case PORT_ACT_HELPCOMP:  if (state) queueCommand("cmd help");    break;
        case PORT_ACT_QUICKSAVE: if (state) queueCommand("save quick");  break;
        case PORT_ACT_QUICKLOAD: if (state) queueCommand("load quick");  break;
        case PORT_ACT_CONSOLE:   if (state) queueCommand("toggleconsole"); break;
        default: break;
    }
}

void PortableMoveFwd(float fwd)
{
    android_fwd = Q_clipf(fwd, -1, 1);
}

void PortableMoveSide(float strafe)
{
    android_side = Q_clipf(strafe, -1, 1);
}

void PortableMove(float fwd, float strafe)
{
    PortableMoveFwd(fwd);
    PortableMoveSide(strafe);
}

void PortableLookPitch(int mode, float pitch)
{
    if (mode == LOOK_MODE_JOYSTICK)
        android_look_pitch_joy = pitch;
    else
        android_look_pitch_mouse += pitch;
}

void PortableLookYaw(int mode, float yaw)
{
    if (mode == LOOK_MODE_JOYSTICK)
        android_look_yaw_joy = yaw;
    else
        android_look_yaw_mouse += yaw;
}

// A direct touch/swipe drag in game -> mouse-mode look.
void PortableMouse(float dx, float dy)
{
    android_look_yaw_mouse   += dx;
    android_look_pitch_mouse += dy;
}

void PortableMouseAbs(float x, float y)          { (void)x; (void)y; }
void PortableMouseButton(int state, int button, float dx, float dy)
{
    (void)state; (void)button; (void)dx; (void)dy;
}
// PortableAutomapControl() and isPlayerRunning() come from the Clibs quake glue

int PortableShowKeyboard(void)                   { return 0; }

bool PortableSetAlwaysRun(bool run)
{
    queueCommand(run ? "cl_run 1" : "cl_run 0");
    return false;
}
