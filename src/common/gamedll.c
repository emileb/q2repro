/*
Copyright (C) 1997-2001 Id Software, Inc.

This program is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License along
with this program; if not, write to the Free Software Foundation, Inc.,
51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
*/

#include "shared/shared.h"
#include "common/gamedll.h"
#include "system/system.h"
#include "common/common.h"

#include <errno.h>

extern cvar_t   *fs_game;

#if defined(_WIN64)
// Official remaster game DLL is named "game_x64.dll"
#define RERELEASE_CPUSTRING     "_x64"
#else
#define RERELEASE_CPUSTRING     "_" CPUSTRING
#endif

static void *LoadGameLibraryFrom(const char *path)
{
    void *gamelib;

    Sys_LoadLibrary(path, NULL, &gamelib);
    if (!gamelib)
        Com_EPrintf("Failed to load game library: %s\n", Com_GetLastError());
    else
        Com_Printf("Loaded game library from %s\n", path);

    return gamelib;
}

static void *TryLoadGameLibrary(const char *libdir, const char *gamedir, const char *cpustring)
{
    char path[MAX_OSPATH];

    if (Q_concat(path, sizeof(path), libdir,
                 PATH_SEP_STRING, gamedir, PATH_SEP_STRING,
                 "game", cpustring, LIBSUFFIX) >= sizeof(path)) {
        Com_EPrintf("Game library path length exceeded\n");
        return NULL;
    }

    if (os_access(path, X_OK)) {
        Com_Printf("Can't access %s: %s\n", path, strerror(errno));
        return NULL;
    }

    return LoadGameLibraryFrom(path);
}

static void *LoadGameLibrary(const char *libdir, const char *gamedir)
{
    // Try rerelease game first
    void *rerelease_game = TryLoadGameLibrary(libdir, gamedir, RERELEASE_CPUSTRING);
    if (rerelease_game)
        return rerelease_game;
    // Fallback to vanilla game
    return TryLoadGameLibrary(libdir, gamedir, CPUSTRING);
}

#ifdef __ANDROID__
// On Android the game DLLs are shipped as the app's extracted native libraries
// and can only be dlopen'd from nativeLibsPath (data-dir libraries are not
// loadable). Mirror the other OpenTouch Quake engines (see yquake2
// Sys_GetGameAPI) and load by their real installed names from there, preferring
// the re-release game DLL and falling back to the classic baseq2 game.
extern const char *nativeLibsPath;

static void *TryLoadAndroidGameLibrary(const char *libname)
{
    char path[MAX_OSPATH];

    if (Q_concat(path, sizeof(path), nativeLibsPath, PATH_SEP_STRING, libname) >= sizeof(path)) {
        Com_EPrintf("Game library path length exceeded\n");
        return NULL;
    }

    // quietly skip a DLL that isn't packaged (e.g. the optional re-release game)
    if (os_access(path, X_OK))
        return NULL;

    return LoadGameLibraryFrom(path);
}

static void *LoadGameLibraryAndroid(void)
{
    void *gamelib = TryLoadAndroidGameLibrary("libq2repro_rrgame.so");
    if (gamelib)
        return gamelib;
    return TryLoadAndroidGameLibrary("libq2repro_game.so");
}
#endif


void *GameDll_Load(void)
{
    void *gamelib = NULL;

    // for debugging or `proxy' mods
    if (sys_forcegamelib->string[0])
        gamelib = LoadGameLibraryFrom(sys_forcegamelib->string);

#ifdef __ANDROID__
    if (!gamelib)
        gamelib = LoadGameLibraryAndroid();
    return gamelib;
#endif

    // try game first
    if (!gamelib && fs_game->string[0]) {
        if (sys_homedir->string[0])
            gamelib = LoadGameLibrary(sys_homedir->string, fs_game->string);
        if (!gamelib)
            gamelib = LoadGameLibrary(sys_libdir->string, fs_game->string);
    }

    // then try baseq2
    if (!gamelib) {
        if (sys_homedir->string[0])
            gamelib = LoadGameLibrary(sys_homedir->string, BASEGAME);
        if (!gamelib)
            gamelib = LoadGameLibrary(sys_libdir->string, BASEGAME);
    }

    return gamelib;
}
