// Cross-thread touch input state, shared between the OpenTouch glue (game_interface.c,
// touch thread) and the engine input loop (client/input.c, engine thread).
#pragma once

#include "CStringFifo.h"

// Console commands queued from the touch thread, drained in CL_AndroidMove().
extern CStringFIFO android_cmd_fifo;

// Analog stick, each in [-1, 1]. Folded into the move vector in CL_BaseMove().
extern float android_fwd, android_side;

// Look deltas, applied to cl.viewangles in CL_AndroidMove(). Mouse-mode values are
// per-swipe deltas (zeroed once applied); joystick-mode is a held magnitude.
extern float android_look_pitch_mouse, android_look_pitch_joy;
extern float android_look_yaw_mouse, android_look_yaw_joy;

// Drain queued commands + apply analog look. Called from CL_UpdateCmd (engine thread).
void CL_AndroidMove(int msec);
