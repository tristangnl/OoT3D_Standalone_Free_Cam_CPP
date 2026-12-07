#include "controls.h"
#include "common.h"
#include "hid.h"

ControlAction Controls_Resolve(uint32_t held, uint32_t pressed) {
    const uint32_t configChord = BUTTON_L1 | BUTTON_R1;

    if ((held & configChord) == configChord) {
        if (pressed & BUTTON_UP) {
            return CONTROL_ACTION_CAMERA_SENSITIVITY_UP;
        }
        if (pressed & BUTTON_DOWN) {
            return CONTROL_ACTION_CAMERA_SENSITIVITY_DOWN;
        }
        if (pressed & BUTTON_LEFT) {
            return CONTROL_ACTION_CAMERA_INVERT_PREVIOUS;
        }
        if (pressed & BUTTON_RIGHT) {
            return CONTROL_ACTION_CAMERA_INVERT_NEXT;
        }
    }
    return CONTROL_ACTION_NONE;
}
