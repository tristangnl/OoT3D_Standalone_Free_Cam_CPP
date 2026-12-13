#include "cpp.h"
#include "menu/menu.h"
#include "menu/rs_zrzl.h"
#include "common.h"
#include "lib/printf.h"
#include "draw.h"
Menu Rs_zrzlMenu;

static void ToggleCirclePadPro(void);
static void ToggleAutoDetection(void);
static char* GetCPPStatusInfos(u32* color);
static void CalibrateCPP(void);

static void ToggleCStick(void);


void initializeRs_zrzlMenu(bool isNew3ds){
    if (isNew3ds) {

        Menu tmpMenu = {
            .title = "C-Stick & ZR/ZL",
            .nbItems               = 1,
            .initialCursorPos      = 0,
            {
                { "Use C-Stick", RADIO, .toggle = {1, ToggleCStick} }, //save this
            }

        };
        Rs_zrzlMenu = tmpMenu;
    }
    else {
        Menu tmpMenu = {
            .title = "Circle Pad Pro & ZR/ZL",
            .nbItems                      = 4,
            .initialCursorPos             = 0,
            {
                { "Use Circle Pad Pro", RADIO, .toggle = {0, ToggleCirclePadPro} },//do not save this in extdata should always be at 0 at startup(it actvates automatically at startup)
                { "", INFO, .getDynamicInfo = GetCPPStatusInfos },
                { "Auto-detect CPP at startup", RADIO, .toggle = {0, ToggleAutoDetection} }, //save only this instead
                {},//{ "Calibrate CPP", METHOD, .method = CalibrateCPP },
            }
        };
        Rs_zrzlMenu = tmpMenu;
    }
}

void ToggleCirclePadPro(void) {
    Rs_zrzlMenu.items[USE_CPP].toggle.on = !Rs_zrzlMenu.items[USE_CPP].toggle.on;
    if(!Rs_zrzlMenu.items[USE_CPP].toggle.on) cppExit();
    else cppInit();
}

void ToggleCStick(void) {
    Rs_zrzlMenu.items[USE_CSTICK].toggle.on = !Rs_zrzlMenu.items[USE_CSTICK].toggle.on;
    //reset camera here ?
}

char* GetCPPStatusInfos(u32* color){
    static char buffer[13];
    if(Rs_zrzlMenu.items[USE_CPP].toggle.on){
        if (cppGetConnected()){
            snprintf(buffer, sizeof(buffer), "Connected   ");
            *color = COLOR_GREEN;
        } else{
            snprintf(buffer, sizeof(buffer), "Detecting...");
            *color = COLOR_RED;
        }
    }
    else{
        memset(buffer, ' ', sizeof(buffer) - 1);
        buffer[sizeof(buffer) - 1] = '\0';
    }
    return buffer;
}

void ToggleAutoDetection(void) {
    Rs_zrzlMenu.items[AUTO_DETECTION_CPP].toggle.on = !Rs_zrzlMenu.items[AUTO_DETECTION_CPP].toggle.on;
    if (gSaveContext.entranceIndex == 0x0629 && gSaveContext.cutsceneIndex == 0xFFF3 && gSaveContext.gameMode != 2) {
        if(Rs_zrzlMenu.items[AUTO_DETECTION_CPP].toggle.on && !Rs_zrzlMenu.items[USE_CPP].toggle.on) ToggleCirclePadPro();
    }
}

void CalibrateCPP(void){
    // if (Rs_zrzlMenu.items[USE_CPP].toggle.on) cppExit();
    // extraPadConf conf;
    // extraPadInit(&conf);
    // extraPadLaunch(&conf);
    // if (Rs_zrzlMenu.items[USE_CPP].toggle.on) cppInit();
    return;
}
