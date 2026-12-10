#include "3ds/srv.h"
#include "3ds/services/apt.h"
#include "3ds/extdata.h"
#include "3ds/services/irrst.h"
#include "cpp.h"
#include "menu/menu.h"
#include "menu/menus.h"
#include "menu/rs_zrzl.h"
#include "common.h"
#include "draw.h"
#include "input.h"
#include "camera.h"
#include "input_remap.h"

bool new3dsFlag;//extern variable -> see common.h
bool menuOpen = false;//extern variable -> see menu.h
static bool isAsleep = false;

static void titleScreenDisplay(void) {
    //todo: avoid low resolution
    Draw_DrawCenteredStringBottom(3, COLOR_WHITE, "OoT3D enhancements Menu");
    // Draw_FlushFramebufferTop();
    //titles should go bottom screen and the combo below the title
    // char menuComboString[COMMAND_COMBO_STRING_SIZE];
    // Commands_ComboToString(menuComboString, COMMAND_OPEN_MENU);
    // Draw_DrawCenteredStringBottom(0, COLOR_WHITE, menuComboString);
    Draw_FlushFramebuffer();
}

static void Free_Camera_Init(void) {
    static u8 initialized = 0;
    if (!initialized) {
        srvInit();
        APT_CheckNew3DS(&new3dsFlag);
        initializeDynamicMenus(new3dsFlag);
        if (new3dsFlag) irrstInit();
        else if(Rs_zrzlMenu.items[AUTO_DETECTION_CPP].toggle.on){
            Rs_zrzlMenu.items[USE_CPP].toggle.method();
        }
        Draw_SetupFramebuffer();
        // extDataInit(); what to do since there is already srvInit()?
        // Settings_LoadExtSaveData();
        initialized = 1;
    }
}

void before_GlobalContext_Update(GlobalContext* globalCtx) {
    static bool cppDetectionAlertShown = false;
    bool onTitleScreen = gSaveContext.entranceIndex == 0x0629 && gSaveContext.cutsceneIndex == 0xFFF3 && gSaveContext.gameMode != 2;
    static bool wasOnTitleScreen = false;
    static bool cppDisabledByAutoDetect = false;

    Free_Camera_Init();

    if (onTitleScreen) {
        titleScreenDisplay();

        if (!new3dsFlag) {
            if (!wasOnTitleScreen) {
                cppDetectionAlertShown = false;
                if (cppDisabledByAutoDetect) {
                    cppDisabledByAutoDetect = false;
                    if (!Rs_zrzlMenu.items[USE_CPP].toggle.on) Rs_zrzlMenu.items[USE_CPP].toggle.method();
                }
            }  
            if(Rs_zrzlMenu.items[AUTO_DETECTION_CPP].toggle.on && Rs_zrzlMenu.items[USE_CPP].toggle.on){
                if(!cppGetConnected()){
                    cppDetectionAlertShown = false;
                    setAlert("Detecting CPP...", 1);
                }
                else if(!cppDetectionAlertShown){
                    setAlert("CPP Detected!", 60);
                    cppDetectionAlertShown = true;
                }
            }
            else cppDetectionAlertShown = false;
        }
    } else if (wasOnTitleScreen && !new3dsFlag) {
        if (Rs_zrzlMenu.items[AUTO_DETECTION_CPP].toggle.on && Rs_zrzlMenu.items[USE_CPP].toggle.on && !cppGetConnected()) {
            Rs_zrzlMenu.items[USE_CPP].toggle.method();
            setAlert("CPP not detected", 60);
            cppDisabledByAutoDetect = true;
        }
        cppDetectionAlertShown = false;
    }
    wasOnTitleScreen = onTitleScreen;

    drawAlert();

    if (menuOpen) {
        menuShow(&gz3DMenu);

        Draw_Lock();
        Draw_ClearFramebuffer();
        Draw_FlushFramebuffer();
        Draw_Unlock();
        rInputCtx.cur.val = 0;
    }

    Input_Update();

    //temp
    if(rInputCtx.pressed.sel){
        menuOpen = true;
    }

    // Inject shortcuts before OoT3D samples the current input.
    InputRemap_Update(globalCtx);

    if (isAsleep) {
        isAsleep = false;
    }
}

void after_GlobalContext_Update(GlobalContext* globalCtx) {
    displayHUD();
}

void Gfx_SleepQueryCallback(void) {
    menuOpen = false;
    isAsleep = true;
}