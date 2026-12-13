#include "menu/menu.h"
#include "3ds/types.h"

static void SetDpadMode(u8 index);

static const char* DpadOptions[] = {
    "Default",
    "Free Camera",
    "Shortcuts"
};

Menu DpadMenu = {
    .title = "D-pad",
    .nbItems          = 5,
    .initialCursorPos = 0,
    {
        { "D-pad Mode", CYCLE, .cycle = {DpadOptions, 3, 0, SetDpadMode} },
    },
};

void SetDpadMode(u8 index){
    return;
}
