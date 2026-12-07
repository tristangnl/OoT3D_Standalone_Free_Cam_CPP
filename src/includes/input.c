#include "input.h"

#include "z3D/z3D.h"
#include "hid.h"
#include "3ds/svc.h"
#include "utils.h"
#include "3ds/types.h"
#include "cpp.h"
#include "common.h"
#include "menu/menus.h"
#include "menu/menu.h"
#include "menu/rs_zrzl.h"

#define HID_PAD (real_hid.pad.pads[real_hid.pad.index].curr.val)
#define SCROLL_BUTTONS (DPAD_ANY | CPAD_ANY)

InputContext rInputCtx;

void Input_Update(void) {
    rInputCtx.cur.val = real_hid.pad.pads[real_hid.pad.index].curr.val;
    //extern variable -> see common.h
    if(new3dsFlag){
        irrstScanInput();
        rInputCtx.cur.val |= irrstKeysHeld();
        if(Rs_zrzlMenu.items[USE_CSTICK].toggle.on){
            irrstCstickRead(&(rInputCtx.exPad));
        }
    }
    else {
        // No need to check whether the CPP is connected, as no input is processed when CPPExit() is active.
        rInputCtx.cur.val |= cppKeysHeld();
        cppCircleRead(&(rInputCtx.exPad));
    }
    rInputCtx.pressed.val  = (rInputCtx.cur.val) & (~rInputCtx.old.val);
    rInputCtx.up.val       = (~rInputCtx.cur.val) & (rInputCtx.old.val);
    rInputCtx.old.val      = rInputCtx.cur.val;
    rInputCtx.touchX       = real_hid.touch.touches[real_hid.touch.index].touch.x;
    rInputCtx.touchY       = real_hid.touch.touches[real_hid.touch.index].touch.y;
    rInputCtx.touchPressed = real_hid.touch.touches[real_hid.touch.index].updated && !rInputCtx.touchHeld;
    rInputCtx.touchHeld    = real_hid.touch.touches[real_hid.touch.index].updated;
}

u32 Input_WaitWithTimeout(u32 msec) {
    static bool cppWasConnected = false;
    static u8 scrollDelay = 1;
    u32 n = 0;
    
    bool inCppMenu = getCurrentMenu() == gz3DMenu.items[RIGHTSTICK_ZRZL].menu;

    Input_Update(); // Record initial state of buttons to detect changes against

    const bool isScrollButtonPressed = (HID_PAD & SCROLL_BUTTONS) != 0;
    bool cppConnected = false;
    bool cppStatusChanged = false;

    if(!new3dsFlag && inCppMenu){
        cppConnected = cppGetConnected();
        cppStatusChanged = cppConnected != cppWasConnected;
        cppWasConnected = cppConnected;
    }
    // We special some buttons as we want to automatically scroll the cursor or
    // allow amount editing at a reasonable pace as long as it's held down.
    if (isScrollButtonPressed && scrollDelay) {
        // Wait 200 ms the first time, as long as the button isn't released
        for (u32 i = 0; HID_PAD && i < 200; i += 10) {
            svcSleepThread(10 * 1000 * 1000LL);
        }
        scrollDelay = 0;
        Input_Update(); // If the scroll button has been released, clear it from the current buttons
    } else if (isScrollButtonPressed) { // || rInputCtx.touchHeld
        // Wait 100 milliseconds while a scroll button or the touch screen is pressed,
        // so that we don't scroll the menu too fast or redraw things too quickly.
        svcSleepThread(100 * 1000 * 1000LL);
    } else {
        // Wait for a new button or the touch screen to be pressed.
        while (rInputCtx.pressed.val == 0 && rInputCtx.touchPressed == 0  && !cppStatusChanged && (msec == 0 || n <= msec)) {
            scrollDelay = 1;
            Input_Update();

            if(!new3dsFlag && inCppMenu){
                cppConnected = cppGetConnected();
                cppStatusChanged = cppConnected != cppWasConnected; // Stop the loop when the Circle Pad Pro is detected or disconnected  (to update the status str in the menu).
                cppWasConnected = cppConnected;
            }
            svcSleepThread(1 * 1000 * 1000LL);
            n++;
        }
    }
    if (cppStatusChanged || (msec != 0 && n >= msec)) return 0;

    return rInputCtx.cur.val;
}

u32 Input_Wait(void) {
    return Input_WaitWithTimeout(0);
}