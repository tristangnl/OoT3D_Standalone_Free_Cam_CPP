#pragma once
#include "menu/menu.h"

extern Menu DpadMenu;

enum DpadMenuItemsEnum {
    DPAD_MODE = 0,
    DPAD_SENSITIVITY_X = 2,
    DPAD_SENSITIVITY_Y = 3,
    DPAD_INVERT_AXIS = 4,
};

enum DpadModeEnum {
    DPAD_MODE_DEFAULT,
    DPAD_MODE_FREE_CAMERA,
    DPAD_MODE_SHORTCUTS
};

enum DpadInvertAxisEnum {
    DPAD_INVERT_DEFAULT,
    DPAD_INVERT_X,
    DPAD_INVERT_Y,
    DPAD_INVERT_XY
};