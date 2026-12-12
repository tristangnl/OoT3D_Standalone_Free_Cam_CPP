#pragma once
#include "menu/menu.h"

extern Menu Rs_zrzlMenu;

void initializeRs_zrzlMenu(bool isNew3ds);

//just to know the order in the menu
enum Rs_zrzlMenuItemsEnum {
    USE_CPP = 0,
    USE_CSTICK = 0,
    CPPSTATUSINFO = 1,
    AUTO_DETECTION_CPP = 2,
    CALIBRATE_CPP = 3,
    CSTICK_AIMING = 4,
    CPP_AIMING = 4,
};
//improvement: initiate only RIGHTCPAD_AIMING instead of CPP_AIMING and CSTICK_AIMING depending on the 3dsModel?
