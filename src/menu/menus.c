/*
 *   This file is a modified part of Luma3DS
 *   Copyright (C) 2016-2019 Aurora Wright, TuxSH
 *   Modified 2020 Gamestabled
 *   Modified 2026 Tristan.gnl
 *
 *   This program is free software: you can redistribute it and/or modify
 *   it under the terms of the GNU General Public License as published by
 *   the Free Software Foundation, either version 3 of the License, or
 *   (at your option) any later version.
 *
 *   This program is distributed in the hope that it will be useful,
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *   GNU General Public License for more details.
 *
 *   You should have received a copy of the GNU General Public License
 *   along with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 *   Additional Terms 7.b and 7.c of GPLv3 apply to this file:
 *       * Requiring preservation of specified reasonable legal notices or
 *         author attributions in that material or in the Appropriate Legal
 *         Notices displayed by works containing it.
 *       * Prohibiting misrepresentation of the origin of that material,
 *         or requiring that modified versions of such material be marked in
 *         reasonable ways as different from the original version.
 */

#include "3ds/os.h"
#include "menu/menus.h"
#include "menu/menu.h"
#include "draw.h"
#include "z3D/z3D.h"
#include "input.h"
#include "common.h"

#include "menu/rs_zrzl.h"
#include "menu/dpad.h"

Menu gz3DMenu = {
    .title = "OoT3D Enhancements",
    .nbItems          = 3,
    .initialCursorPos = 0,
    {
        { "Right Stick & ZR/ZL...", MENU, .menu = &Rs_zrzlMenu },
        {},
        { "D-pad...", MENU, .menu = &DpadMenu },
    },
};


void initializeDynamicMenus(bool isNew3ds){
    if (isNew3ds) {
        gz3DMenu.items[0].title = "C-Stick & ZR/ZL...";
    }
    else {
        gz3DMenu.items[0].title = "Circle Pad Pro & ZR/ZL...";
    }
    initializeRs_zrzlMenu(isNew3ds);
}