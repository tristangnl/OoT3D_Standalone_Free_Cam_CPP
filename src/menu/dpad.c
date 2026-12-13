#include "menu/menu.h"
#include "menu/dpad.h"

static void SetDpadMode(void);

static const char* DpadMode[] = {
    "Default",
    "Free Camera",
    "Shortcuts"
};

static const char* DpadInvert[] = {
    "Default",
    "X",
    "Y",
    "X + Y"
};

Menu DpadMenu = {
    .title = "D-pad",
    .nbItems          = 5,
    .initialCursorPos = 0,
    {
        { "D-pad Mode", CYCLE, .cycle = {DpadMode, 3, 0, SetDpadMode} },
        {},
        { "Sensitivity X", GAUGE, .gauge = {12, 6}, 1 },
        { "Sensitivity Y", GAUGE, .gauge = {12, 6}, 1 },
        { "Invert Axis", CYCLE, .cycle = {DpadInvert, 4, 0, SetDpadMode}, 1 },
    },
};

void SetDpadMode(void){
    switch(DpadMenu.items[DPAD_MODE].cycle.current){
        case DPAD_MODE_FREE_CAMERA:
            DpadMenu.items[DPAD_SENSITIVITY_X].unselectable = 0;
            DpadMenu.items[DPAD_SENSITIVITY_Y].unselectable = 0;
            DpadMenu.items[DPAD_INVERT_AXIS].unselectable = 0;
            break;
        case DPAD_MODE_DEFAULT:
            DpadMenu.items[DPAD_SENSITIVITY_X].unselectable = 1;
            DpadMenu.items[DPAD_SENSITIVITY_Y].unselectable = 1;
            DpadMenu.items[DPAD_INVERT_AXIS].unselectable = 1;
            break;
        case DPAD_MODE_SHORTCUTS:
            DpadMenu.items[DPAD_SENSITIVITY_X].unselectable = 1;
            DpadMenu.items[DPAD_SENSITIVITY_Y].unselectable = 1;
            DpadMenu.items[DPAD_INVERT_AXIS].unselectable = 1;
            break;
    }
}
