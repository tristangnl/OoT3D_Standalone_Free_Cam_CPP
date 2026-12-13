/*
 *   This file is a modified part of Luma3DS
 *   Copyright (C) 2016-2019 Aurora Wright, TuxSH
 *   Modified 2020 Gamestabled
 *   Modified 2021 HylianFreddy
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

#pragma once

#include <stdbool.h>
#include "utils.h"

#define MIN(x, y) (x < y ? x : y)
#define MAX(x, y) (x > y ? x : y)

#define CORE_APPLICATION 0
#define CORE_SYSTEM 1

#define MENU_MAX_SHOW 17

typedef enum MenuItemAction {
    SPACE = 0,
    METHOD = 1,
    MENU = 2,
    INFO = 3,
    RADIO = 4,
    CHECKBOX = 5,
    CYCLE = 6,
    GAUGE = 7,
} MenuItemAction;

typedef struct MenuItem {
    char* title;

    MenuItemAction action_type;
    union {
        struct Menu* menu;
        void (*method)(void);
        struct {
            u8 on;
            void (*method)(void);
        } toggle; // should I remove it? cela dépendra de l'utilité, si j'ai besoin de faire la différence entre radio et checbox. çapeut être utile.
        char* (*getDynamicInfo)(u32* color);
        struct {
            const char** options;
            u8 size;
            u8 current;
            void (*method)(void);
        } cycle;
        struct {
            u16 max;
            u16 current;
        } gauge;
    };
    u8 unselectable;
} MenuItem;

typedef struct Menu {
    const char* title;

    u32 nbItems;
    u32 initialCursorPos;
    MenuItem items[0x40];
} Menu;

void menuShow(Menu* rootMenu);
const Menu* getCurrentMenu(void);
void setAlert(char* alertMessage, u32 alertFrames);
void drawAlert(void);
bool onMenuLoop();

extern bool menuOpen;
