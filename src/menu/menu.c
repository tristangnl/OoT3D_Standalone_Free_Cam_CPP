/*
 *   This file is a modified part of Luma3DS
 *   Copyright (C) 2016-2019 Aurora Wright, TuxSH
 *   Modified 2020 Gamestabled
 *   Modified 2021 HylianFreddy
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

#include "3ds/srv.h"
#include "menu/menu.h"
#include "draw.h"
#include "menu/menus.h"
#include "z3D/z3D.h"
#include "utils.h"
#include "input.h"
#include "common.h"
#include <stdio.h>
#include <string.h>

static u32 sAlertFrames    = 0;
static char* sAlertMessage = "";
static u32 sAlertPosX;

static Menu* currentMenu = NULL;

const Menu* getCurrentMenu(void) {
    return currentMenu;
}

void setAlert(char* alertMessage, u32 alertFrames) {
    // todo
    // if (SETTING_ENABLED(SETTINGS_HIDE_ALERT_DISPLAY)) {
    //     sAlertFrames = 0;
    //     return;
    // }

    // Clear old message if present
    Draw_DrawFormattedStringTop(sAlertPosX, 220, COLOR_WHITE, "%*s", strlen(sAlertMessage), "");

    u32 newLen    = strlen(alertMessage);
    sAlertPosX    = newLen <= 20 ? 280 : (SCREEN_TOP_WIDTH - newLen * SPACING_X);
    sAlertMessage = alertMessage;
    sAlertFrames  = alertFrames;
}

void drawAlert(void) {
    if (sAlertFrames > 0) {
        Draw_DrawStringTop(sAlertPosX, 220, COLOR_WHITE, sAlertMessage);
        Draw_FlushFramebufferTop();
        sAlertFrames--;
    } else if (strlen(sAlertMessage) > 0) {
        setAlert("", 0);
    }
}

bool onMenuLoop(void) {
    sAlertFrames -= MIN(30, sAlertFrames);
    drawAlert();
    return menuOpen;
};

static void menuDrawSetPixel(u32 x, u32 y, u32 color)
{
    if (x >= SCREEN_BOT_WIDTH || y >= SCREEN_BOT_HEIGHT)
        return;

    volatile u8 *fb0 = (u8*)Z3D_BOTTOM_SCREEN_1;
    volatile u8 *fb1 = (u8*)Z3D_BOTTOM_SCREEN_2;

    u32 pos = x * SCREEN_BOT_HEIGHT + (SCREEN_BOT_HEIGHT - y - 1);

    for (u8 i = 0; i < 2; i++)
    {
        volatile u8 *fb = i == 0 ? fb0 : fb1;

        fb[pos * 3]     = color & 0xFF;
        fb[pos * 3 + 1] = (color >> 8) & 0xFF;
        fb[pos * 3 + 2] = (color >> 16) & 0xFF;
    }
}

static void menuDrawGauge(u32 posX, u32 posY,u32 color, u16 current, u16 max, u8 stepSize, u8 cursorHeight){
    if (max == 0) return;
    if (current > max) current = max;
    cursorHeight = (cursorHeight < 3) ? 3 : ((cursorHeight > 10) ? 10 : cursorHeight);
    u32 end = posX + max * stepSize;
    u32 centerY = posY + 4;
    u32 cursor = posX + current * stepSize;
    u32 startY = centerY - (cursorHeight - 1) / 2;

    for (u32 px = posX; px <= end; px++) {
        for (u32 py = posY; py < posY + 10; py++) {
            bool isCursor = (px == cursor && py >= startY && py < startY + cursorHeight);
            bool isLine = (py == centerY);

            menuDrawSetPixel(px, py, (isCursor || isLine) ? color : COLOR_BLACK);
        }
    }
}

static void menuDraw(Menu* menu, u32 selected) {
    u32 page = selected / MENU_MAX_SHOW;
    Draw_DrawString(10, 10, COLOR_TITLE, menu->title);
    for (u32 i = 0; i < MENU_MAX_SHOW && page * MENU_MAX_SHOW + i < menu->nbItems; i++) {
        u32 j = page * MENU_MAX_SHOW + i;
        u32 colorItem = COLOR_WHITE;
        if(menu->items[j].unselectable == 1){
            colorItem = COLOR_GRAY;
        }
        switch (menu->items[j].action_type)
        {
        case SPACE:
            continue;
        case CHECKBOX:
            const char* checkbox = (menu->items[j].toggle.on ? "[x] " : "[ ] ");
            Draw_DrawFormattedString(30, 30 + i * SPACING_Y, colorItem, "%s%s", checkbox, menu->items[j].title);
            break;
        case RADIO:
            const char* radio = (menu->items[j].toggle.on ? "(x) " : "( ) ");
            Draw_DrawFormattedString(30, 30 + i * SPACING_Y, colorItem, "%s%s", radio, menu->items[j].title);
            break;
        case INFO:
            if (menu->items[j].getDynamicInfo != NULL){
                char* info = menu->items[j].getDynamicInfo(&colorItem);
                if (info != NULL) Draw_DrawString(30, 30 + i * SPACING_Y, colorItem, info);
            } else if (menu->items[j].title != NULL){
                Draw_DrawString(30, 30 + i * SPACING_Y, colorItem,menu->items[j].title);
            }
            break;
        case CYCLE:
            u8 maxLen = 0;
            for (u8 i = 0; i < menu->items[j].cycle.size; i++) {
                u8 len = strlen(menu->items[j].cycle.options[i]);
                if (len > maxLen) maxLen = len;
            }
            const char* option = menu->items[j].cycle.options[menu->items[j].cycle.current];
            u32 padding = maxLen- strlen(option);

            if(j == selected) Draw_DrawFormattedString(30, 30 + i * SPACING_Y, colorItem,"%s: \x11 %*s%s%*s \x10",menu->items[j].title, padding/2, "", option, padding - padding/2, "");
            else Draw_DrawFormattedString(30, 30 + i * SPACING_Y, colorItem,"%s: %s%*s%*s    ",menu->items[j].title, option, padding/2, "", padding - padding/2, "");
            break;
        // green <> ?
        case GAUGE: {
            Draw_DrawFormattedString(30, 30 + i * SPACING_Y,colorItem,"%s:",menu->items[j].title);
            if(j == selected) menuDrawGauge(30 + strlen(menu->items[j].title)*6 + 12, 30 + i * SPACING_Y, colorItem, menu->items[j].gauge.current, menu->items[j].gauge.max, 4, 9);
            else menuDrawGauge(30 + strlen(menu->items[j].title)*6 + 12, 30 + i * SPACING_Y, colorItem, menu->items[j].gauge.current, menu->items[j].gauge.max, 4, 5);
            break;
        }
        default: //METHOD
            Draw_DrawString(30, 30 + i * SPACING_Y, colorItem, menu->items[j].title);
            break;
        }
        Draw_DrawCharacter(10, 30 + i * SPACING_Y, COLOR_TITLE, j == selected ? '\x10' : ' ');
    }

    Draw_DrawFormattedString(10, SCREEN_BOT_HEIGHT - 20, COLOR_TITLE, "%s", new3dsFlag ? "new 3DS" : "old 3DS");

    
    Draw_FlushFramebuffer();
}

void menuShow(Menu* rootMenu) {
    if (rootMenu == NULL || rootMenu->nbItems == 0) {
        menuOpen = false;
        return;
    }
    currentMenu   = rootMenu;
    u32 selectedItem    = currentMenu->initialCursorPos;
    u32 currentPage = selectedItem / MENU_MAX_SHOW;
    u32 pagePrev = currentPage;
    u32 nbPreviousMenus = 0;
    Menu* previousMenus[0x80];
    u32 previousSelectedItems[0x80];

    // if (SETTING_ENABLED(SETTINGS_RESET_CURSOR)) {
    //     selectedItem = 0;
    // }

    Draw_Lock();
    Draw_ClearFramebuffer();
    Draw_FlushFramebuffer();
    menuDraw(currentMenu, selectedItem);
    Draw_Unlock();

    do {
        u32 pressed = Input_WaitWithTimeout(1000);

        if (pressed & BUTTON_A) {
            switch (currentMenu->items[selectedItem].action_type) {
                case METHOD:
                    if (currentMenu->items[selectedItem].method != NULL)
                        currentMenu->items[selectedItem].method();
                    break;
                case MENU:
                    if (currentMenu->items[selectedItem].menu == NULL || currentMenu->items[selectedItem].menu->nbItems == 0) break;
                    previousSelectedItems[nbPreviousMenus] = selectedItem;
                    previousMenus[nbPreviousMenus++]       = currentMenu;
                    currentMenu                            = currentMenu->items[selectedItem].menu;
                    selectedItem                           = currentMenu->initialCursorPos;        
                    Draw_Lock();
                    Draw_ClearFramebuffer();
                    Draw_FlushFramebuffer();
                    Draw_Unlock();
                    // if (SETTING_ENABLED(SETTINGS_RESET_CURSOR)) {
                    //     selectedItem = 0;
                    // }
                    // These lines would keep the page tracking variables in sync when changing menus.
                    // But this is unnecessary because their only purpose is to clear the screen
                    // when scrolling between pages, and the screen is already cleared when switching menus.
                    // currentPage = selectedItem / MENU_MAX_SHOW; not really useful since the 
                    // pagePrev = currentPage;
                    break;
                case RADIO:
                    if (currentMenu->items[selectedItem].toggle.method != NULL) {
                        currentMenu->items[selectedItem].toggle.method(); // the method will handle swapping on/off
                    }
                    break;
                case CYCLE:
                    currentMenu->items[selectedItem].cycle.current = (currentMenu->items[selectedItem].cycle.current + 1) % currentMenu->items[selectedItem].cycle.size;
                    if (currentMenu->items[selectedItem].cycle.method != NULL) {
                        currentMenu->items[selectedItem].cycle.method();
                    }
                    break;
                default:
                    break;
            }
        } else if (pressed & BUTTON_B) {
            while (nbPreviousMenus == 0 && (rInputCtx.cur.val & BUTTON_B)) { // Wait for B to be released to prevent the input from being interpreted in-game
                Input_Update();
                svcSleepThread(1 * 1000 * 1000LL);
            }
            Draw_Lock();
            Draw_ClearFramebuffer();
            Draw_FlushFramebuffer();
            Draw_Unlock();

            if (nbPreviousMenus > 0) {
                currentMenu  = previousMenus[--nbPreviousMenus];
                selectedItem = previousSelectedItems[nbPreviousMenus];
                // These following lines would keep the page tracking variables in sync when changing menus.
                // But this is unnecessary because the only purpose of these variables is to clear the screen
                // when scrolling between pages, and the screen is already cleared when switching menus.
                // currentPage = selectedItem / MENU_MAX_SHOW;
                // pagePrev = currentPage;
            } else {
                break;
            }
        } else if (pressed & (BUTTON_L1 | BUTTON_R1)) {
            s32 pageStartIndex = selectedItem / MENU_MAX_SHOW * MENU_MAX_SHOW;
            s32 pageEndIndex = MIN(pageStartIndex + MENU_MAX_SHOW, (s32)currentMenu->nbItems) - 1;
            if (pressed & BUTTON_L1) {
                for (s32 i = pageStartIndex; i <= pageEndIndex; i++) {
                    if (currentMenu->items[i].action_type != SPACE && currentMenu->items[i].action_type != INFO && currentMenu->items[i].unselectable != 1) {
                        selectedItem = i;
                        break;
                    }
                }
            } else {
                for (s32 i = pageEndIndex; i >= pageStartIndex; i--) {
                    if (currentMenu->items[i].action_type != SPACE && currentMenu->items[i].action_type != INFO && currentMenu->items[i].unselectable != 1) {
                        selectedItem = i;
                        break;
                    }
                }
            }
        } else if (pressed & (DPAD_ANY | CPAD_ANY)){
            if (pressed & (PAD_DOWN | PAD_UP)) {
                s32 n = (pressed & PAD_DOWN) ? 1 : -1;

                for (u32 i = 0; i < currentMenu->nbItems; i++) {//to avoid infinite loop when only spaces
                    selectedItem = (selectedItem + currentMenu->nbItems + n) % currentMenu->nbItems;

                    if (currentMenu->items[selectedItem].action_type != SPACE && currentMenu->items[selectedItem].action_type != INFO && currentMenu->items[selectedItem].unselectable != 1)
                        break;
                }
            } else {
                bool right = (pressed & PAD_RIGHT) != 0;
                if(currentMenu->items[selectedItem].action_type == CYCLE){
                    s32 direction = right ? 1 : -1;
                    currentMenu->items[selectedItem].cycle.current = (currentMenu->items[selectedItem].cycle.current + currentMenu->items[selectedItem].cycle.size + direction) % currentMenu->items[selectedItem].cycle.size;
                    
                    if (currentMenu->items[selectedItem].cycle.method != NULL) {
                        currentMenu->items[selectedItem].cycle.method();
                    }
                }
                else if(currentMenu->items[selectedItem].action_type == GAUGE){
                    s32 direction = right ? 1 : -1;
                    if ((right && currentMenu->items[selectedItem].gauge.current < currentMenu->items[selectedItem].gauge.max) || (!right && currentMenu->items[selectedItem].gauge.current > 0)) 
                    {
                        currentMenu->items[selectedItem].gauge.current += direction;
                    }
                }
                else{
                    u32 lastPageStartIndex = (currentMenu->nbItems - 1) / MENU_MAX_SHOW * MENU_MAX_SHOW;

                    if (right) {
                        if (selectedItem + MENU_MAX_SHOW < currentMenu->nbItems) selectedItem += MENU_MAX_SHOW;
                        else if (selectedItem >= lastPageStartIndex) selectedItem %= MENU_MAX_SHOW;
                        else selectedItem = currentMenu->nbItems - 1;
                    } else {
                        if (selectedItem >= MENU_MAX_SHOW) selectedItem -= MENU_MAX_SHOW;
                        else if (lastPageStartIndex + selectedItem < currentMenu->nbItems) selectedItem += lastPageStartIndex;
                        else selectedItem = lastPageStartIndex;
                    }
                    //avoid Space and Info items when changing page
                    s32 currentPageStartIndex = selectedItem / MENU_MAX_SHOW * MENU_MAX_SHOW;
                    s32 currentPageEndIndex = MIN(currentPageStartIndex + MENU_MAX_SHOW, (s32)currentMenu->nbItems) -1;
                    s32 step = right ? 1 : -1;

                    for (s32 pass = 0; pass < 2; pass++, step = -step) {
                        s32 i = selectedItem;
                        while (i >= currentPageStartIndex && i <= currentPageEndIndex && (currentMenu->items[i].action_type == SPACE || currentMenu->items[i].action_type == INFO || currentMenu->items[i].unselectable == 1))
                            i += step;
                        if (i >= currentPageStartIndex && i <= currentPageEndIndex) {
                            selectedItem = i;
                            break;
                        }
                    }
                }
            }
        }
        currentMenu->initialCursorPos = selectedItem;
        pagePrev = currentPage;
        currentPage = selectedItem / MENU_MAX_SHOW;
        Draw_Lock();
        if (currentPage != pagePrev) {
            Draw_ClearFramebuffer();
        }
        menuDraw(currentMenu, selectedItem);
        Draw_Unlock();
    } while (onMenuLoop());

    currentMenu = NULL;//put it after b key button check(if)?
    //save here?
    menuOpen = false;
}