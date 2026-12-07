#pragma once

extern Menu Rs_zrzlMenu;

void initializeRs_zrzlMenu(bool isNew3ds);

//just to know the order in the menu
enum Rs_zrzlMenuItemsEnum {
    USE_CPP = 0,
    USE_CSTICK = 0,
    CPPSTATUSINFO = 1,
    AUTO_DETECTION_CPP = 2,
};